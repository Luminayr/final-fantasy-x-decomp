#ifndef FFX_TYPES_H
#define FFX_TYPES_H

/* Shared structs/typedefs of the whole image. One definition per type; area-specific record types that no global or
 * prototype refers to stay in the w<N>.h of their area. Names are guesses unless a DEBT(NAME) says otherwise. */

#include "common.h"
#include "ffx/op_timed.h"
#include "ffx/op_runtime.h"
#include "ffx/model_draw_types.h"
#include "ffx/shape_animation.h"
#include "ffx/particle_slot.h"
#include "ffx/sif_command.h"

typedef void (*SifRpcEndFunc)(volatile void *arg);

typedef struct SifClientData {
    struct SifRpcPkt *pkt;      /* 0x00 */
    s32 rpc_id;                 /* 0x04 */
    s32 sema;                   /* 0x08 */
    u32 mode;                   /* 0x0C */
    u32 command;                /* 0x10 */
    void *buff;                 /* 0x14 */
    void *cbuff;                /* 0x18 */
    SifRpcEndFunc end_func;     /* 0x1C */
    volatile void *end_param;   /* 0x20 */
    void *serve;                /* 0x24 */
} SifClientData;

typedef long s64; /* EE: long is 64 bit */
typedef unsigned long u64;

typedef struct Blk64 {
    u64 d[8];
} Blk64;

typedef struct Pt16 {
    u16 x, y;
} Pt16;

typedef struct W3Whole {
    float m[4][4];
} W3Whole;

/* Saved by ATEL. Stopping playback may retain the decoded movie allocation. */
enum AtelMovieState {
    ATEL_MOVIE_IDLE = 0,
    ATEL_MOVIE_LOAD = 1,
    ATEL_MOVIE_READY = 2,
    ATEL_MOVIE_CHANGE_FLAGS = 3,
    ATEL_MOVIE_STOP_KEEP_BUFFERS = 4,
    ATEL_MOVIE_PLAYING = 5,
    ATEL_MOVIE_RELEASE = 6
};

typedef struct AtelMovieRequest {
    s32 id;
    s32 flags;
    s32 state;
} AtelMovieRequest;

typedef struct MovieHeader {
    u32 ipuControl;
    u8 delay;
    u8 pad05[7];
    u16 width, height;
    u8 pad10[0x10];
} MovieHeader;

typedef struct MovieChunk {
    u32 w00;
    s32 bytes;
    u32 frames;
    u32 w0C;
} MovieChunk;

/* Aligned to 64 bytes by the ATEL loader. The first region holds decoded pixels. */
typedef struct MovieWork {
    u8 pixels[0xD0000];
    u8 displayTags[2][0x13850];
    u8 inputTags[0x80];
    s32 source, bytes;
    s32 tbp0, tbp1;
    s32 output16, dither, group, frame;
    u32 flags;
    s32 frameReady, wF7148, wF714C, wF7150;
    s32 width, height;
    s8 ownsBuffers, stop;
    u8 padF715E[2];
    MovieHeader *buffer;
} MovieWork;

/* The EE trampoline loads a0..a3 from the first quadword of a task.
 * Callers fill only the words consumed by the selected entry point. */
union ChrMovieBuf;
typedef void (*SaTaskEntry)();
/* Shared save area for a suspended task and the scheduler that resumes it.
 * The first activation restores the entry point into s0. */
typedef struct SaTaskContext {
    union { SaTaskEntry entry; u_long128 s0; } first;
    u_long128 s1ToS7[7];
    u_long128 resume, stackPointer, framePointer, globalPointer, k1;
    u_long128 fp[32];
} SaTaskContext;

typedef struct SaTask {
    union {
        s32 words[4];
        MovieWork *movie;
        union ChrMovieBuf *characterMovie;
    } args;
    u_long128 arg; /* Second start parameter, separate from the callback argument words. */
    u_long128 priority; /* Index into the 16 run queues. */
    SaTaskContext context;
    u_long128 delay; /* Decremented before each resume. */
    u8 stack[0x1000];
} SaTask;

/* Each priority queue has a head and tail. Nodes hold the task and next link. */
typedef struct SaTaskLink {
    union { SaTask *task; struct SaTaskLink *head; u_long128 raw; } first;
    union { struct SaTaskLink *next, *tail; u_long128 raw; } second;
} SaTaskLink;

typedef struct SaScheduler {
    SaTaskContext context;
    union { SaTask *task; u_long128 raw; } active;
    u_long128 prioritiesLeft, taskCount;
    union { SaTaskLink *ptr; u_long128 raw; } nextQueue, currentLink;
    u8 pad320[0x50];
} SaScheduler;

typedef SaTask *(*SaTaskStart)(void (*entry)(void), int arg, int priority);
typedef void (*SaTaskHook)(void);
struct SaTaskGroup;
typedef union { SaTaskHook fn; s32 address; } SaHookSlot;
typedef union {
    s32 address;
    SaTaskStart start;
    SaTask *(*movie)(void (*)(MovieWork *), int, int);
    SaTask *(*characterMovie)(void (*)(union ChrMovieBuf *), int, int);
    SaTask *(*streamWithGroup)(void (*)(void), int, int, struct SaTaskGroup *);
} SaStartSlot;
typedef struct SaTaskGroup {
    SaHookSlot enter, leave;
    SaStartSlot call;
    union { SaTask *ptr; s32 address; } tasks;
    union { SaScheduler *ptr; s32 address; } scheduler;
    union { SaTaskLink *ptr; s32 address; } queues;
    s32 capacity, count, group, owned;
} SaTaskGroup;

typedef union { SaTaskGroup *group; s32 address; } SaGroupRef;

typedef struct CdModelArgs {
    s32 is_object;
    void *data;
    s32 level, index;
} CdModelArgs;

/* Only the four caller words at 0x0C..0x1B are copied into the queue. */
typedef struct CdReadArgs {
    s32 header[3];
    s32 key, value, kind, index;
    s32 sector;
} CdReadArgs;

/* Completion runs on the queued copy, with the caller words interpreted by each handler. */
struct CdReadRequest;
typedef void (*CdCompletion)(struct CdReadRequest *);
typedef struct CdReadRequest {
    s32 size;
    union { u8 *dst; s32 address; } buffer;
    s32 file_id;
    union {
        s32 words[4];
        struct { s32 id, mode; } battle;
        struct { u8 id; } character;
        struct { s32 key; void *data; s32 kind; } cache;
        struct { s32 id, address; } event;
        CdModelArgs model;
    } user;
    s32 lsn;
    union { CdCompletion callback; s32 address; } completion;
    s32 id;
    s32 file_type;
    s32 stored_size;
    s8 kind, active, cancel, compressed;
    s8 b34;
    u8 pad35[3];
} CdReadRequest;

typedef struct CdDecodeWork {
    CdReadRequest *request;
    s32 *sizes;
    s32 w08, w0C;
} CdDecodeWork;

typedef struct SysVt {
    int (*readFile)(int index, void *dst, CdCompletion callback, const CdReadArgs *args);
    int (*f04)(int);
    int (*f8)(int);
    void (*setMode)(int);
    s16 (*f10)(int);
    int (*f14)(int);
    int mode;
    void (*cancel)(int);
    int groupBase;
    int group;
    u32 *fat;
    s16 *groupOffsets;
    s32 *fileNames;
    s32 w34, fatSector, groupSector, groupBytes, fatBytes;
    s32 w48, w4C, w50;
    union {
        void (*dvd)(void);
        s32 (*pc)(const char *, s32 *);
    } loadFile;
    union {
        void *(*dvd)(void);
        int (*pc)(int);
    } fileName;
    int fd5C;
    union {
        void (*dvd)(void);
        void (*pc)(int);
    } setFileTable;
    void (*resetQueue)(void);
    void (*f68)(void);
    int (*groupSectorOf)(int, int);
    int reading;
    int request_index;
    int (*readSectors)(int, u8 *, int, CdCompletion, const CdReadArgs *);
    void (*f7C)(int);
    int (*f80)(int, int);
    void (*f84)(int);
    int (*f88)(int, int);
    int (*f8C)(int);
    int (*readRange)(int, u8 *, int, int, CdCompletion, const CdReadArgs *);
} SysVt;

/* ======== types from the 0x100000-0x127880 chr/entity accessors (w0) ======== */

/* Accessor-only object layouts, one per source chunk. Only the members touched by
 * the matched accessors are known; everything else is padding.
 * DEBT(NAME): the object is the character/entity struct of src/chr/chr.c (name guessed); member names are offset-derived (b=byte h=half w=word f=float + hex offset). */
typedef struct Chr Chr;

typedef struct ParamTbl ParamTbl;

typedef struct ChrSlot ChrSlot;

typedef struct ChrEnt ChrEnt;

/* Nine links per bone. Remapping adjusts the stored addresses before use.
 * DEBT(NAME): snapshot field names inferred from func_001121C8. */
typedef struct ChrUpdateLink {
    struct ChrUpdateLink *next;
    s8 b04;
    s8 b05;
    u16 h06;
    s8 *value08;
    s8 *previous0C;
    s32 w10;
    s16 h14;
    s16 flags16;
    s16 previous18;
    s16 saved1A;
    s16 h1C;
    s16 h1E;
    u8 pad20[4];
    s8 b24;
    u8 pad25[3];
} ChrUpdateLink;


typedef struct { s64 lo, hi; } V128; /* DEBT(TYPE): 16-byte value copied as two doublewords (vector/quad) */

typedef struct ChrHdr ChrHdr;

typedef struct {
    u8 *copy;
    u8 *source;
    s32 size; /* Bytes including the 0x20-byte header. */
    s32 count;
} ChrClut;

typedef struct { float cur, dst; s32 frames; } FloatTween; /* Linear interpolation advanced by JobSchedule_Ch_CalcMiddle_Batch. */

typedef struct GsPt {
    union {
        struct {
            s16 x;
            s16 y;
            s32 z;
        } v;
        s64 raw;
    } q;
    union {
        s64 d;
        s32 w[2];
    } id;
} Cmd16, GsPt; /* DEBT(NAME): 16-byte command record, guessed */

typedef struct ChrParam ChrParam;

typedef struct {
    u16 h00;
    s16 h02;
    s16 h04;
    s16 h06;
    s16 h08;
    s16 h0A;
    s16 h0C;
    s16 h0E;
    s16 h10;
    s16 h12;
} ChrBoneInit;

typedef struct {
    u16 h00;
    u16 h02;
    u16 h04;
    s16 h06;
    const u16 *records;
} ChrNormEntry;

struct ChrHdr {
    u8 pad00[0x4];
    u16 h04;
    u16 h06;
    u16 h08;
    u16 h0A;
    u8 pad0C[0x4];
    s32 w10;
    ChrNormEntry *p14;
    s32 w18;
    ChrBoneInit *boneInit;
    u8 pad20[4];
    ChrNormEntry *p24;
    u8 pad28[4];
    u16 h2C;
};

typedef struct {
    unsigned long TBP0 : 14;
    unsigned long TBW : 6;
    unsigned long PSM : 6;
    unsigned long TW : 4;
    unsigned long TH : 4;
    unsigned long TCC : 1;
    unsigned long TFX : 2;
    unsigned long CBP : 14;
    unsigned long CPSM : 4;
    unsigned long CSM : 1;
    unsigned long CSA : 5;
    unsigned long CLD : 3;
} ChrTex0Bits;

typedef struct ChrTextureInfo {
    u16 clutIndex;
    u16 imageIndex;
    u16 h4, h6;
    u16 width, height;         /* power-of-two dimensions for texture coordinates */
    u16 imageWidth, imageHeight;
    u8 b10, b11, b12;
    u8 pad13[5];
    union { ChrTex0Bits bits; u32 words[2]; u64 value; } tex0;
} ChrTextureInfo;

struct ChrTextureUpload;

typedef struct ChrTextureImage {
    /* 0x00 */ u16 psm;
    /* 0x02 */ u16 blocks;
    /* 0x04 */ u16 x;
    /* 0x06 */ u16 y;
    /* 0x08 */ u16 w;
    /* 0x0A */ u16 h;
    /* 0x0C */ u32 data;
} ChrTextureImage;

typedef struct ChrPaletteSource {
    s32 count;
    u8 *data;
} ChrPaletteSource;

typedef struct ChrTextureLink {
    u8 imageIndex;
    u8 clutIndex;
    u16 format;
    u16 width, height;
    u16 offsets;
    u8 pad0A[6];
} ChrTextureLink;

typedef struct TexAnimHeader {
    s8 kind;
    u8 channelCount;
    s8 version;
    u8 pad03;
    s32 texturesOffset;
    s32 dataOffset;
} TexAnimHeader;

/* Texture resource after Ch_TexDataMapping relocates its internal pointers. */
typedef struct ChrParamSub {
    s32 mappedBase;
    u16 linkCount;
    u16 pad06;
    u16 paletteCount;
    u16 pad0A;
    u16 imageCount;
    u16 pad0E;
    u16 version;
    u16 pad12;
    ChrTextureLink *links;
    ChrPaletteSource *palettes;
    ChrTextureImage *images;
    union { s32 offset; TexAnimHeader *header; } animation; /* From version 0x1126. */
} ChrParamSub;

typedef struct ChrBoneRemap {
    u16 h00, count;
    u8 pad04[4];
    u16 indices[1];
} ChrBoneRemap;

typedef struct ChrMotionClip {
    s16 frameCount;
    s16 pad02;
    s16 *samples;
} ChrMotionClip;

typedef struct ChrViewerSlot {
    ChrMotionClip clip;
    char *name;
} ChrViewerSlot;

typedef struct MotionTblOld1 MotionTblOld1;
typedef struct MotionTblOld2 MotionTblOld2;

/* One of 40 model blocks. The archive and legacy motion paths share this layout. */
struct ChrParam {
    s32 w0;
    ChrHdr *hdr;
    u8 pad08[0xC];
    ChrParamSub *sub14;
    u32 w18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 b40;
    u8 b41;
    u8 b42;
    u8 b43;
    float f44;
    float f48;
    float f4C;
    float f50;
    s32 w54;
    float f58;
    float f5C;
    u8 b60;
    u8 b61;
    u8 b62;
    u8 b63;
    u8 b64;
    u8 b65;
    u8 pad66[2];
    void *work68;
    ParamTbl *tbl6C;
    union {
        s32 flagsWord; /* Word updates preserve the first three bytes of name. */
        struct {
            u8 flags;
            char name[0x20];
            char section[0x20];
        } text;
    } identity;
    char *tag;
    u8 motionName[0x40];
    s8 bF8;
    u8 padF9[3];
    ChrViewerSlot viewer;
    MotionTblOld1 *p108;
    MotionTblOld2 *p10C;
    s16 h110;
    u8 pad112[2];
    ChrBoneRemap **p114;
    u8 pad118[4];
    void *work11C;
    u8 *effectSource;
    struct Oef2Hdr *residentEffect;
    s32 effectSize;
};

/* Eight-byte alignment allows the EE to copy a vector in two doublewords. */
typedef struct U0Vec { float x, y, z, w; } __attribute__((aligned(8))) U0Vec;

typedef union ChrVector {
    V128 packed;
    U0Vec value;
} ChrVector;

typedef union ChrFlagWord {
    s64 raw;
    struct {
        u32 pad0 : 5;
        u32 b5 : 1;
        u32 pad6 : 1;
        u32 b7 : 1;
        u32 b8 : 1;
        u32 b9 : 1;
        u32 pad10 : 4;
        u32 b14 : 1;
        u32 b15 : 1;
        u32 pad16 : 14;
        u32 b30 : 1;
    } collision;
} ChrFlagWord;

enum {
    CHR_TWEEN_SHADE_R,
    CHR_TWEEN_SHADE_G,
    CHR_TWEEN_SHADE_B,
    CHR_TWEEN_ALPHA,
    CHR_TWEEN_SHADE_SCALE,
    CHR_TWEEN_LINKED_SCALE,
    CHR_TWEEN_EFFECT,
    CHR_TWEEN_COUNT
};

typedef struct ChrBoneS16Vec {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} ChrBoneS16Vec;

typedef struct ChrBoneRaw120 {
    ChrBoneS16Vec rot;
    ChrBoneS16Vec pos;
    ChrBoneS16Vec scl;
} ChrBoneRaw120;

struct ChrSlot {
    const ChrSlot *parent;
    s32 index;
    u8 pad08[8];
    float matrix10[4][4];
    float matrix50[4][4];
    u8 u90[0x30];
    float pos[4];
    s32 wD0, wD4;
    u8 padD8[0x10];
    float fE8;
    u8 padEC[4];
    float rotation[3], fFC;
    float translation[3], f10C;
    float scale[3], f11C;
    ChrBoneRaw120 raw120;
    u8 pad138[8];
};

/* Animation command stream and the interpreter state at Chr +0x718. */
typedef struct ChrVmRec { /* 16 bytes */
    u8 pad00[8];
    s16 *tab;
    void *arg;
} ChrVmRec;

typedef struct ChrVmHdr {
    u16 h0;
    u8 pad02[6];
    s16 *ofs;
    s8 *base;
} ChrVmHdr;

typedef struct ChrVmRes {
    s32 w0;
    u16 h4;
    u16 h6;
    s16 h8;
    u16 hA;
    ChrVmHdr *entries;
    ChrVmRec *recs;
} ChrVmRes;

typedef struct ChrVm {
    ChrVmHdr *hdr;
    ChrVmRes *res;
    s8 *pc;
    s32 frameStart;
    s32 frameEnd;
    s32 frameLength;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
    s32 sequence;
    s32 w24;
    u8 b28;
    u8 pad29;
    s8 b2A;
    s8 b2B;
    s8 b2C;
    u8 pad2D;
    s16 h2E;
    s16 h30;
    s8 b32;
    u8 pad33;
} ChrVm;

/* Event records are followed by extraWords 32-bit payload words. */
typedef struct ChrMotionEvent {
    s8 kind;
    s8 extraWords;
    s16 startFrame, endFrame;
    s16 value;
} ChrMotionEvent;

typedef void (*ChrMotionCallback)(s32 context, s32 value);

struct Chr {
    u16 h00;
    s8 active;
    u8 pad03[0x1];
    s32 w04;
    Chr *drawNext;
    u8 pad0C[0x4];
    ChrVector position;
    ChrVector previousPosition;
    ChrVector lastDrawPosition;
    float mapPosition[4];
    float displacement[4];
    float f60;
    float f64;
    float f68;
    u8 pad6C[0x4];
    float f70;
    float f74;
    float f78;
    u8 pad7C[0x4];
    float normal[4];
    float triangle[3][4]; /* ATEL also reads bytes 0xA8 and 0xAA of the second vertex. */
    float fC0;
    float fC4;
    float fC8;
    u8 padCC[0x44];
    float *orgMatrix; /* Optional 16-float transform supplied by the caller. */
    float f114;
    u8 pad118[8];
    float matrix120[4][4];
    float f160;
    float f164;
    float f168;
    float f16C;
    float f170;
    float f174;
    float f178;
    float f17C;
    float f180;
    float cameraDistance;
    float f188;
    s8 b18C;
    s8 b18D;
    s8 gravityMode;
    s8 b18F;
    s8 b190;
    s8 fieldMode;              /* Ch_SetFieldMode */
    s8 b192;
    s8 b193;
    s8 b194;
    u8 pad195[0x3];
    s32 w198;
    s32 w19C;
    ChrFlagWord flags;
    Chr *p1A8;
    s32 w1AC;
    float v1B0[4];
    float f1C0;
    s32 w1C4;
    ChrEnt * ents;
    ChrHdr * hdr;
    ChrParam * param;
    u8 pad1D4[0xC];
    ChrSlot rootBone;
    ChrSlot * slots;
    void *p324;
    FloatTween tweens[CHR_TWEEN_COUNT];
    u8 pad37C[4];
    float lightColors[4][4];
    float lightDirections[4][4];
    u8 pad400[4];
    s32 w404;
    u8 pad408[0x8];
    u8 b410;
    s8 neckMode;
    u8 pad412[0xA];
    float f41C;
    u8 pad420[0x4];
    float f424;
    float f428;
    float f42C;
    u8 pad430[0xA0];
    union {
        struct {
            float f4D0;
            float f4D4;
        } f;
        Chr *target;
        Cmd16 cmd;
    } neck;
    s8 b4E0;
    u8 pad4E1[0xF];
    float f4F0;
    float collisionRadius;
    float f4F8;
    float f4FC;
    float f500;
    float f504;
    float f508;
    float f50C;
    float f510;
    u8 pad514[8];
    float optHeight;
    float f520;
    float f524;
    float f528;
    float collisionTop;
    ChrVector optPositions[22];
    ChrVector previous6A0;
    ChrVector v6A0;
    ChrVector v6B0;
    ChrVector v6C0;
    ChrVector v6D0;
    s32 w6E0;
    s32 w6E4;
    u8 *work6E8; /* link records followed by CLUT uploads and image uploads */
    ChrTextureInfo *textureLinks;
    struct ChrTextureUpload *clutUploads;
    s16 clutCount;
    s16 clutBlocks;
    struct ChrTextureUpload *imageUploads;
    s16 imageCount;
    s16 imageBlocks;
    s32 textureLinkCount;
    u8 pad704[0x4];
    TexAnimHeader *textureAnim;
    s32 textureAnimSlot;
    ChrClut *cluts;
    s8 clutEnabled;
    u8 pad715[3];
    ChrVm vm;
    s32 w74C;
    s32 w750;
    ChrUpdateLink *p754;
    ChrUpdateLink *p758;
    s16 h75C;
    s16 h75E, h760, h762;
    ChrBoneRemap *boneRemap;
    s32 w768[20];
    u8 pad7B8[0x7E8 - 0x7B8];
    s32 w7E8;
    s32 w7EC;
    s32 w7F0;
    s32 w7F4;
    s8 b7F8;
    s8 b7F9, b7FA;
    u8 pad7FB;
    s16 eventCount, previousEventFrame;
    ChrMotionEvent *events;
    ChrMotionCallback eventCallback;
    s32 eventContext;
    ChrMotionClip *motionClip;
    float f810;
    float f814;
    float f818;
    s16 h81C;
    s16 h81E;
    float f820;
    float f824;
    union {
        u64 flags2;
        struct {
            float f828;
            u8 pad82C[0x2];
            s16 h82E;
        } s;
    } u828;
    s32 surface; /* cached triangle flags, read as u32 to extract RGB555 */
    u8 pad834[0xC];
};

typedef struct { s8 b0; s8 kind; s16 off; } RegEntry; /* DEBT(NAME): guessed 4-byte table record, only .off known */

typedef struct EffectVtx {
    u16 v, n; /* position and normal indices */
    u16 u, t;
} EffectVtx;

typedef struct ChrStripBlock {
    u8 quadwords;
    u8 vertexOffset;
    u8 stripCount;
    u8 vertexCount;
    u8 lengths[0];
} ChrStripBlock;

typedef struct ChrModelPart {
    u8 flags;
    u8 material;
    u8 texture;
    u8 b3;
    u16 count; /* strip blocks or individual vertices */
    u16 h6;
    u8 *data;
} ChrModelPart;

typedef struct ChrSlotData {
    u16 boneIndex;
    u16 h2;
    u16 vertexCount;
    u16 partCount;
    u8 pad08[8];
    ChrModelPart *parts;
    u8 pad14[2];
    u16 h16;
    u16 h18;
} ChrSlotData;

struct ChrEnt { /* size 0x30 */
    ChrSlotData *data;
    Vec4 *normals;
    Vec4 *positions;
    void *work0C;
    u8 pad10[4];
    float f14;
    s8 b18;
    u8 pad19[0x17];
};

typedef struct { s32 w0, w4, w8; } Triple; /* DEBT(NAME) */

typedef struct { u16 key; s16 val; float offset[3]; } ParamEntry;

/* Archive entries start at +0x10. Their payload depends on the slot. */
typedef struct ParamTblEntry {
    union {
        s32 address;
        void *data;
    } payload;
    u32 count;
} ParamTblEntry;

struct ParamTbl {
    s32 base;
    u32 count;
    u8 pad08[8];
    ParamTblEntry entries[0];
};

typedef struct { s8 flag; u8 pad1[7]; s32 ra; s32 arg; } Rec16; /* DEBT(NAME): Ch function-history entry: 7-char tag (flag = first char), caller ra, D_00307F2C */

typedef struct Handle { /* size 0x10 */
    s32 w0;
    s8 b4;
    u8 b5;
    s8 b6;
    s8 b7;
    union {
        s32 w;
        struct {
            unsigned char st : 3;
            unsigned char rest : 5;
        } b;
    } u8;
    void *payload;
} Handle; /* DEBT(NAME): resource handle record, guessed from func_001111xx users */

typedef struct SgPointLight {
    float x, y, z, positionW;
    float color[3], colorW;
    float radius;
    float attenuation;
    s8 enabled;
    s8 light;
    u8 pad2A[6];
} SgPointLight; /* size 0x30 */


/* ======== types from the 0x127880-0x13xxxx field-script opcode handlers (w1) ======== */

/*
 * ATEL dispatch gives each callback the active Actor and its binding's
 * AtelOpState. Invoke and result handlers also receive the operand stack
 * (ScriptCtx). Poll handlers only need the actor and pending state.
 * DEBT(NAME): all type names below (Actor, ActorMovement, AtelMessageWindow, ScriptCtx, ...) are guesses
 * made from field usage only.
 */

/* Movement and rotation use separate slots. Several bindings can share one slot. */
typedef struct AtelPosition {
    float x, y, z;
} AtelPosition;

typedef struct AtelAngles {
    float yaw, pitch, roll;
} AtelAngles;

/* Script variable shared by actor movement and camera spline commands.
   The 16-byte header is followed by count four-component control points. */
typedef struct ScriptSpline {
    s32 count;
    u8 flags;
    u8 pad05[11];
    Vec4 points[0];
} ScriptSpline;

/* Battle playback buffers reserve slot zero for the script header. */
typedef union SplineBuffer {
    ScriptSpline path;
    float slots[33][4];
} SplineBuffer;

enum AtelMoveModeId {
    ATEL_MOVE_IDLE = 0,
    ATEL_MOVE_XZ = 1,
    ATEL_MOVE_XYZ = 2,
    ATEL_MOVE_ACCEL_XZ = 3,
    ATEL_MOVE_ACCEL_XYZ = 4,
    ATEL_MOVE_SPLINE = 5,
    ATEL_MOVE_SPLINE_ALT = 6,
    ATEL_MOVE_LINEAR = 7,
    ATEL_MOVE_ARC = 9
};

/* A movement uses seven mode bits. A rotation uses five. */
enum AtelMoveFlags {
    ATEL_MOVE_MODE = 0x007F,
    ATEL_MOVE_OPTIONS = 0xFF80,
    ATEL_MOVE_SNAP_DIRECTION = 0x0200,
    ATEL_MOVE_CHECK_HEIGHT = 0x0400,
    ATEL_MOVE_SNAP_POSITION = 0x0800,
    ATEL_MOVE_REACHED = 0x1000,
    ATEL_MOVE_TRACK_ACTOR = 0x2000,
    ATEL_MOVE_FACE_TARGET = 0x8000
};

enum AtelRotationFlags {
    ATEL_ROT_MODE = 0x001F,
    ATEL_ROT_CHECK_ROLL = 0x0040,
    ATEL_ROT_CHECK_PITCH = 0x0080,
    ATEL_ROT_ALT_SPEED = 0x0200,
    ATEL_ROT_NEGATIVE = 0x0400,
    ATEL_ROT_POSITIVE = 0x0800,
    ATEL_ROT_SYNC_DIRECTION = 0x1000,
    ATEL_ROT_TRACK_ACTOR = 0x2000,
    ATEL_ROT_KEEP_ACTIVE = 0x4000,
    ATEL_ROT_FACE_TARGET = 0x8000,
    ATEL_ROT_OPTIONS = 0xFFE0
};

/* Interpolation modes divide progress by the duration in frames.
 * Other modes replace it with a per-frame increment during setup. */
typedef struct ActorMovement {
    u16 targetActor;
    u16 flags;
    s16 frameLimit;
    s16 elapsedFrames;
    float progress;
    float durationOrStep;
    float speed;
    ScriptSpline *spline;
    float f18;
    AtelPosition start;
    AtelPosition target;
    float acceleration, arrivalRadius, yawStep, pitchStep;
    float f44, f48;
} ActorMovement; /* size 0x4C */

typedef struct ActorRotation {
    u16 targetActor;
    u16 flags;
    s16 frameLimit;
    s16 elapsedFrames;
    float progress;
    float durationOrStep;
    float speed, alternateSpeed, pitchStep, rollStep;
    AtelAngles target;
    AtelAngles delta;
    AtelAngles saved;
} ActorRotation; /* size 0x44 */

enum {
    ATEL_TRIGGER_ENABLED = 1 << 7,
    ATEL_TRIGGER_DIRTY = 1 << 16
};

/* flag word of an Actor at 0x34 (DEBT(NAME): bit meanings unknown; fields named by bit position).
   Bit-field access is what the compiler output shows: "(x & ~mask) | (v << n)" inserts. */
typedef struct ActorFlags {
    unsigned b0 : 1;
    unsigned b1 : 1;
    unsigned b2 : 3;
    unsigned b5 : 1;
    unsigned b6 : 7;
    unsigned f13 : 2;
    unsigned b15 : 1;
    unsigned triggerDirty : 1;
    unsigned crossingSide : 2;
    unsigned b19 : 3;
    unsigned b22 : 1;
    unsigned b23 : 4;
    unsigned b27 : 1;
    unsigned b28 : 1;
    unsigned savedMotionGroups : 2;
    unsigned b31 : 1;
} ActorFlags;

/* A signal from an actor with bit 28 set queues a cycle on its receiver. */
enum {
    ATEL_ACTIVE_CYCLES = 3 << 23,
    ATEL_QUEUED_CYCLES = 3 << 25,
    ATEL_PROPAGATE_CYCLE = 1 << 28
};

typedef union ActorFlagWord {
    struct {
        unsigned b0 : 1;
        unsigned b1 : 1;
        unsigned b2 : 1;
        unsigned b3 : 1;
        unsigned b4 : 1;
        unsigned b5 : 1;
        unsigned b6 : 1;
        unsigned b7 : 1;
        unsigned b8 : 1;
        unsigned b9 : 1;
        unsigned b10_12 : 3;
        unsigned b13_14 : 2;
        unsigned b15 : 1;
        unsigned b16 : 1;
        unsigned b17_18 : 2;
        unsigned b19 : 1;
        unsigned b20 : 1;
        unsigned b21 : 1;
        unsigned b22 : 1;
        unsigned activeCycles : 2;
        unsigned queuedCycles : 2;
        unsigned b27 : 1;
        unsigned propagateCycle : 1;
        unsigned b29_30 : 2;
        unsigned b31 : 1;
    } bits;

    ActorFlags b;
    s32 w; /* whole word, for updates of bits that have no single member (bit 7 lies inside b6) */
    u32 u; /* whole word, for unsigned reads of sub-fields (bits 10..12 lie inside b6) */
} ActorFlagWord;

typedef union GameFlags {
    struct {
        unsigned b0 : 7;
        unsigned b7 : 1;
        unsigned b8 : 3;
        unsigned b11 : 1;
        unsigned b12 : 1;
        unsigned b13 : 3;
        unsigned b16 : 1;
        unsigned b17 : 1;
        unsigned b18 : 1;
        unsigned b19 : 7;
        unsigned b26 : 1;
        unsigned b27 : 5;
    } b;
    s32 w;
    u32 u;
    u8 byte;
    struct {
        unsigned b0 : 1;
        unsigned b1 : 1;
        unsigned b2 : 1;
        unsigned b3 : 1;
        unsigned b4 : 1;
        unsigned b5 : 1;
        unsigned b6 : 1;
        unsigned b7 : 1;
        unsigned b8 : 1;
        unsigned b9 : 1;
        unsigned b10 : 1;
        unsigned b11 : 1;
        unsigned b12 : 1;
        unsigned b13 : 1;
        unsigned b14 : 1;
        unsigned b15 : 1;
        unsigned b16 : 1;
        unsigned b17 : 1;
        unsigned b18 : 1;
        unsigned b19 : 1;
        unsigned b20 : 1;
        unsigned b21 : 1;
        unsigned b22 : 1;
        unsigned b23 : 1;
        unsigned b24_25 : 2;
        unsigned b26 : 1;
        unsigned b27 : 1;
        unsigned b28 : 1;
        unsigned b29 : 1;
        unsigned b30 : 1;
        unsigned b31 : 1;
    } init;
} GameFlags;

/* The high nibble selects the scalar type. Bits 25..27 select the
 * base address. The low 24 bits are a byte displacement, even for arrays. */
enum AtelVarKind {
    ATEL_VAR_U8, ATEL_VAR_S8, ATEL_VAR_U16, ATEL_VAR_S16,
    ATEL_VAR_U32, ATEL_VAR_S32, ATEL_VAR_FLOAT, ATEL_VAR_BYTE7
};

enum AtelVarBank {
    ATEL_BANK_SAVE, ATEL_BANK_EXTERNAL, ATEL_BANK_OFFSETS,
    ATEL_BANK_LOCAL, ATEL_BANK_EMBEDDED, ATEL_BANK_REGISTERS, ATEL_BANK_SHARED
};

enum {
    ATEL_VAR_KIND_SHIFT = 28,
    ATEL_VAR_BANK_SHIFT = 25,
    ATEL_VAR_BANK_MASK = 7,
    ATEL_VAR_ADDRESS_MASK = 0x0FFFFFFF,
    ATEL_VAR_CLEAR_BANK = 0xF0FFFFFF, /* clear bits 24..27 after stripping the scalar type */
    ATEL_SAVE_VAR_BYTES = 0x1000
};

typedef struct AtelVarDescriptor {
    u32 operand;
    u16 count;     /* Total element count, including all rows. */
    u16 rowStride; /* Bytecode computes column + row * rowStride in elements. */
} AtelVarDescriptor;

/* All offsets are relative to the script blob. The event compiler shares
 * descriptor and constant tables across namespaces, with separate entry
 * and jump tables for each namespace. */
typedef struct ActorHdr {
    u8 type;
    u8 pad01;
    u16 varDescriptorCount;
    u16 intConstantCount;
    u16 floatConstantCount;
    u16 entryPointCount;
    u16 jumpTargetCount;
    u16 h0C, h0E;
    int localBytes;
    int varDescriptorsOffset;
    int intConstantsOffset;
    int floatConstantsOffset;
    int entryPointsOffset;
    int jumpTargetsOffset;
    int offsetTableOffset;
    int localsOffset;
    /* Event bank 4 starts after bytecode, aligned to 64 bytes.
     * Its initial values are stored in the script, including array data. */
    int embeddedDataOffset;
} ActorHdr;

enum {
    ATEL_SOUND_SLOTS = 16,
    ATEL_SOUND_SEGMENT = 1,
    ATEL_SOUND_ACTOR = 2,
    ATEL_SOUND_LISTEN_AT_ACTOR = 4,
    ATEL_SOUND_DISTANCE_XZ = 0x8000
};

/* Shared by ATEL sound slots, event resources and footstep playback. */
typedef struct Snd3dParam {
    u16 flags;
    u8 farVolume, nearVolume;
    float panScale;
    float volumeNear, volumeFar;
    float panNear, panFar;
} Snd3dParam;

typedef struct Snd3dWork {
    s32 sep;
    Snd3dParam *param;
    union {
        u16 actorId;
        struct {
            float start[3];
            float end[3];
        } pos;
    } source;
    u8 pan, volume;
    u8 pad22[2];
} Snd3dWork;

typedef struct AtelSoundRecord {
    Snd3dParam params;
    Snd3dWork work;
} AtelSoundRecord;

typedef struct AtelSoundTable {
    s32 count;
    AtelSoundRecord records[1];
} AtelSoundTable;

/* File headers consumed by the EE sound transfer routines. */
typedef struct SqsMusicHeader {
    u32 magic; /* "BGM " */
    u32 w04, w08, w0C;
    s32 size;
} SqsMusicHeader;

typedef struct SqsSeBlockHeader {
    char magic[8]; /* "SeBlock " */
    u32 w08;
    s32 size;
} SqsSeBlockHeader;

typedef struct SqsStreamStatus {
    int playbackIndex;
    int writeHalf;
    int blockIndex;
    int playbackAtWrite;
    int firstWord;
    int iopStatus;
    int missedHalf; /* Also addressed directly at D_0069C8E8. */
} SqsStreamStatus;

typedef struct AtelSepHeader {
    s32 sizes[8]; /* Top two bits of the first size encode format flags. */
} AtelSepHeader;

typedef struct AtelTextEntry {
    u16 offset;
    u16 options;
    u16 secondaryOffset;
    u16 h06;
} AtelTextEntry;

typedef struct AtelDebugEntry {
    void *buffer;
    char *source;
    int size;
} AtelDebugEntry;

typedef struct AtelDbgWork {
    int count;
    AtelDebugEntry entries[8];
} AtelDbgWork;

typedef struct AtelEventHeader {
    char magic[4];
    int scriptOffset;
    int textOffset;
    int sepOffset;
    int transferOffset;
    int alternateTextOffset;
} AtelEventHeader;

/* Battle exit supplies the packed key to func_00146A68. */
typedef struct AtelBattleEndSignal {
    s32 battleKey;
    u16 receiver;
    u16 entry;
    u32 w08, w0C; /* Both zero in the PAL event tables. */
} AtelBattleEndSignal;

typedef struct AtelBattleEndTable {
    u32 count;
    AtelBattleEndSignal signals[1];
} AtelBattleEndTable;

typedef struct ScrBlobQ {
    u32 codeBytes;
    int cameraOffset;
    int cameraEnd;
    int initOffset;
    int byteSize;
    u16 lineCount;
    u16 backgroundCount;
    u16 h18;
    u16 h1A;
    u16 eventLineCount;
    u16 h1E;
    int sharedVarsOffset;
    int battleEndSignalsOffset;
    union {
        float value;
        s32 dictionaryOffset;
    } data28;
    int expansionOffset;
    int codeOffset;
    u16 namespaceCount;
    u16 actorCount;
    int actorOffsets[1];
} ScrBlobQ;

/* Each system event selects a level and an entry in the receiver's script.
 * A script can replace the default entry table in its own variable bank. */
enum { ATEL_SYSTEM_EVENT_COUNT = 8 };

typedef struct AtelSystemEntries {
    u16 entry[ATEL_SYSTEM_EVENT_COUNT];
} AtelSystemEntries;

enum AtelSystemRequestMode {
    ATEL_REQUIRE_FREE_LEVEL,
    ATEL_REQUIRE_FREE_ENTRY,
    ATEL_QUEUE_SIGNAL
};

typedef struct AtelSignalRequest {
    int sender;
    int receiver;
    int kind;
    int level;
    int entry;
} AtelSignalRequest;

/* Multi-bin controllers take the script location from the request. */
typedef struct AtelScriptSignal {
    AtelSignalRequest request;
    int controller;
    int bin;
    int index;
} AtelScriptSignal;

typedef struct AtelBasicInitInfo {
    int initialize;
    int id;
    int controller;
    int bin;
    int index;
    ActorHdr *hdr;
    ScrBlobQ *blob;
    int w1C;
} AtelBasicInitInfo;

typedef struct AtelInteractionRange {
    float facingAngle;
    float radius;
} AtelInteractionRange;

typedef struct ActorState {
    float x, y, z;
    float speed;
    float px, py, pz;
    float halfHeight; /* Nonpositive disables vertical bounds. */
    float moveYaw;
    float movePitch;
    u16 targetActor;
    u8 pad2A[2];
    float interactionHalfHeight; /* Negative disables the height check. */
    /* The same three floats describe a character or a trigger shape. */
    union {
        struct { float pitch, yaw, roll; } rotation;
        AtelPosition lineEnd;
        struct { float halfWidth, yaw, halfDepth; } box;
    } pose;
    AtelInteractionRange interaction;
    float f44;
    float contactRadius;
    float f4C;
} ActorState;

/* Atel operand stack. Values and type tags use the same stack index. */
enum {
    ATEL_STACK_INTEGER = 1,
    ATEL_STACK_FLOAT = 2,
    ATEL_STACK_SLOTS = 20,
    /* The push handlers reject a depth of 19. */
    ATEL_STACK_LIMIT = ATEL_STACK_SLOTS - 1
};

typedef union AtelStackValue {
    int integer;
    float real;
} AtelStackValue;

typedef struct ScriptCtx {
    int argc;
    AtelStackValue values[ATEL_STACK_SLOTS];
    u8 tag[ATEL_STACK_SLOTS];
} ScriptCtx;

/* Each binding keeps one 16-byte slot across invoke, poll and result.
 * Signal waits reuse it while the external operation is inactive. */
typedef struct AtelMessageState {
    s32 window;
    s16 selection;
    u16 count;
    s32 saved[2];
} AtelMessageState;

typedef union AtelOpState {
    struct { s32 v0, v1; } args;
    struct { u16 entry, actor, level; } signal;
    AtelMessageState message;
    struct { s32 screen; } battleMessage;
    struct { s32 screen; } screenShake;
    struct {
        union { s32 value; u16 id; } effect;
        s32 wait;
    } particle;
    struct { s32 character, phase; } characterLoad;
    struct { s32 flags; u8 *path; } movie;
    struct {
        s32 window, wait;
        u16 inventoryFull, phase;
        s32 equipment;
    } reward;
    struct {
        s32 window, wait;
        s32 character;
        u16 command, phase;
    } learn;
    struct {
        s32 phase;
        s32 dictionary;
        u16 slot;
        u8 port, mode;
        s8 result;
        u8 firstAttempt, retries, found;
    } card;
    struct { s32 phase, group, delay; } sound;
} AtelOpState;

enum AtelPollFlags {
    ATEL_POLL_DONE = 1,
    ATEL_POLL_CLEAR_FLAG_3 = 2,
    ATEL_POLL_CONTINUE = 4
};

typedef struct ActorBind {
    /* Four entries are reserved. Opcode 0x33 rejects a call at depth 3. */
    u32 returnOffsets[4];
    u16 callActors[4];
    char *pc;
    u8 b1C;
    s8 callDepth;
    u8 externalState;
    u8 waitKind;
    int intRegs[2];
    float floatReg;
    AtelOpState pending;
    u16 index;
    u16 bin;
    u16 controller;
    u8 pad42[2];
    ActorMovement *movement;
    ActorRotation *rotation;
} ActorBind;

typedef struct AtelSignalLink {
    struct AtelSignalLink *next;
    struct AtelSignalLink *prev;
} AtelSignalLink;

typedef struct AtelSignal {
    struct AtelSignal *next;
    struct AtelSignal *prev;
    u16 entry;
    u16 sender;
    union {
        u32 raw;
        struct { u16 receiver, flags; } half;
        struct { u8 pad[3], kind; } bytes;
        struct {
            unsigned receiver : 16;
            unsigned level : 4;
            unsigned state : 3;
            unsigned fresh : 1;
            unsigned kind : 8;
        } bits;
    } meta;
    u16 index;
    u16 bin;
    u16 controller;
} AtelSignal;

/* Free nodes use the same first two words as a queued signal. */
typedef union AtelSignalNode { AtelSignalLink link; AtelSignal signal; } AtelSignalNode;

enum {
    ATEL_CROSSING_TARGETS = 8,
    ATEL_SIGNAL_NODES = 16,
    ATEL_COMPACT_SIGNAL_NODES = 8,
    ATEL_CROSSING_UNUSED = 0xFFFF,
    ATEL_CROSSING_NONPOSITIVE = 0,
    ATEL_CROSSING_POSITIVE = 1,
    ATEL_CROSSING_UNSET = 3
};

/* A crossing updates the side before dispatching the target's script entry. */
typedef struct AtelCrossingTarget {
    u16 actorId;
    u16 signalEntry;
    u8 side;
    u8 pad5[3];
} AtelCrossingTarget;

typedef struct AtelExtraSignalPool {
    AtelCrossingTarget targets[ATEL_CROSSING_TARGETS];
    AtelSignalNode nodes[ATEL_SIGNAL_NODES];
} AtelExtraSignalPool;

enum { ATEL_ACTOR_SLOTS = 9, ATEL_COMPACT_SLOTS = 2 };

/* Types 5 and 6 have two bindings and reuse the rest of the work area. */
typedef union ActorWork {
    ActorBind bindings[ATEL_ACTOR_SLOTS];
    struct {
        ActorBind bindings[ATEL_COMPACT_SLOTS];
        AtelSignalNode signalNodes[ATEL_COMPACT_SIGNAL_NODES];
        ActorState position;
        u8 pad2D4[0x2E4 - 0x2D4];
        AtelExtraSignalPool *extraPool;
    } compact;
} ActorWork;

typedef struct ActorClipFlags { unsigned enabled : 1; unsigned mode : 1; unsigned rest : 30; } ActorClipFlags;

typedef union ActorAttachment {
    Chr *character;
    int value;
} ActorAttachment;

/* The menu uses the two attachment slots for weapon and armor. Script
 * accessors also address the character and binding arrays as four words. */
typedef struct ActorAttachments {
    union {
        ActorAttachment entries[4];
        struct {
            Chr *characters[2];
            int elementIds[2];
        } parts;
    } bindings;
    u16 modelIds[2];
    ActorClipFlags clipFlags[2];
} ActorAttachments;

enum { ATEL_INT_REGS = 4, ATEL_FLOAT_REGS = 10, ATEL_ACTOR_ARGS = 4 };

/* Type 1 actors clear these together. The script writes the four indexed
 * words in one opcode and accesses the last word independently. */
typedef struct ActorScriptValues {
    s32 args[ATEL_ACTOR_ARGS];
    s32 scalar;
} ActorScriptValues;

enum {
    ATEL_PARTICLE_SLOTS = 4,
    ATEL_PARTICLE_HAS_POSITION = 0x8000
};

/* The binding survives battle so AtelRecoverFPFromBattle can reattach the effect. */
typedef struct AtelParticleBinding {
    u16 idAndFlags;
    u16 target; /* Character attachment index or map/effect target ID. */
    AtelPosition position;
} AtelParticleBinding;

/* Binding 3 also stores an ID, but its target type is unknown. */
enum {
    ATEL_BIND_NONE = 0,
    ATEL_BIND_CHARACTER = 1,
    ATEL_BIND_CAMERA = 2,
    ATEL_BIND_GROUP = 4,
    ATEL_BIND_DOBJ = 5
};

/* Event actor link flags exchanged during battle entry and recovery. */
enum {
    ATEL_RELEASE_CHARACTER = 0x01,
    ATEL_RELEASE_MOTION_GROUPS = 0x02,
    ATEL_LINK_RELOAD_CHARACTER = 0x04,
    ATEL_RELEASE_ATTACHMENT_0 = 0x10,
    ATEL_RELEASE_ATTACHMENT_1 = 0x20,
    ATEL_LINK_RESTORE_HIDE = 0x40
};

/* System motion groups 0 and 2 have separate reload steps. */
enum {
    ATEL_SAVED_MGRP_0 = 1,
    ATEL_SAVED_MGRP_2 = 2
};

#define ATEL_PC_NONE 0xFFFFFFFFU

typedef struct Actor {
    /* 0x000 */ ActorHdr *hdr;
    /* 0x004 */ ScrBlobQ *blob;
    /* 0x008 */ int w8;
    /* 0x00C */ union {
        void *debugBuffers[8];
        struct {
            u8 pad0C[0xC];
            u16 h18;
        } fields;
    } data;
    /* 0x02C */ u16 signalEntry;
    /* 0x02E */ u16 id;
    /* 0x030 */ u16 h30;
    /* 0x032 */ u8 slotIdx;
    /* 0x033 */ u8 eventLinkFlags;
    /* 0x034 */ ActorFlagWord flags34;
    /* 0x038 */ union {
        s32 raw;
        struct {
            unsigned b0 : 1;
            unsigned b1 : 1;
            unsigned b2 : 1;
            unsigned b3 : 1;
            unsigned b4 : 1;
            unsigned b5 : 1;
            unsigned b6 : 1;
            unsigned b7 : 1;
            unsigned b8 : 1;
            unsigned b9 : 1;
            unsigned b10 : 1;
            unsigned b11 : 1;
            unsigned b12 : 1;
            unsigned pad : 19;
        } bits;
    } flags38;
    /* 0x03C */ int cameraHandle;
    /* 0x040 */ u32 boundPcId;
    /* 0x044 */ AtelSystemEntries *systemEntries;
    /* 0x048 */ int intRegs[ATEL_INT_REGS];
    /* 0x058 */ float floatRegs[ATEL_FLOAT_REGS];
    /* 0x080 */ struct {
        AtelSignal *first;
        AtelSignal *prev;
    } signals;
    /* 0x088 */ AtelSignalLink freeSignals;
    /* 0x090 */ AtelSignal *activeSignal;
    /* 0x094 */ float frameScale;
    /* 0x098 */ float frameAccumulator;
    /* 0x09C */ Chr *character;
    /* 0x0A0 */ s32 savedHideEvent; /* hide-event state saved by AtelEventRemoveForBattle */
    /* 0x0A4 */ Chr *savedCharacter;
    /* 0x0A8 */ u16 bindingId;
    /* 0x0AA */ u8 bindingType;
    /* 0x0AB */ u8 systemEventMask;
    /* 0x0AC */ union {
        u32 raw;
        struct { u16 lo, hi; } half;
        struct { s8 savedFieldMode; u8 bAD, bAE, soundId; } bytes;
        struct {
            unsigned pad0 : 16;
            unsigned controller : 4;
            unsigned bin : 4;
            unsigned pad24 : 8;
        } origin;
    } config;
    /* 0x0B0 */ s8 savedGravityMode;
    /* 0x0B1 */ u8 padB1[7];
    /* 0x0B8 */ char *localVars;
    /* 0x0BC */ u32 guideMapFlagsOverride;
    /* 0x0C0 */ u8 battleCharacterId;
    /* 0x0C1 */ u8 padC1[3];
    /* 0x0C4 */ ScriptCtx stack;
    /* 0x12C */ ActorWork work;
    /* 0x3D8 */ AtelSignalNode signalNodes[ATEL_SIGNAL_NODES];
    /* 0x558 */ ActorState st558; /* position work of the other actor types */
    /* 0x5A8 */ u8 pad5A8[0x5B8 - 0x5A8];
    /* 0x5B8 */ ActorMovement movements[ATEL_ACTOR_SLOTS];
    /* 0x864 */ ActorRotation rotations[ATEL_ACTOR_SLOTS];
    /* 0xAC8 */ u8 padAC8[0xAE0 - 0xAC8];
    /* 0xAE0 */ ActorScriptValues scriptValues;
    /* 0xAF4 */ ActorAttachments attachments;
    /* 0xB10 */ s32 recoveryFlags;
    /* 0xB14 */ u16 attachmentMask;
    /* 0xB16 */ u16 movementDelayFrames;
    /* 0xB18 */ AtelParticleBinding particles[ATEL_PARTICLE_SLOTS];
} Actor;

typedef char *(*AtelVarResolver)(Actor *actor, u32 offset);

/* Each opcode group is indexed by the low twelve bits of the operation ID. */
typedef void (*AtelInvoke)(Actor *, AtelOpState *, ScriptCtx *);
typedef int (*AtelPoll)(Actor *, AtelOpState *);
typedef float (*AtelFloatResult)(Actor *, AtelOpState *, ScriptCtx *);
typedef int (*AtelIntResult)(Actor *, AtelOpState *, ScriptCtx *);

typedef struct AtelOperation {
    AtelInvoke invoke;
    AtelPoll poll;
    AtelFloatResult floatResult;
    AtelIntResult intResult;
} AtelOperation;

/* Script-side window settings. The low nibble of options counts input
 * digits and the high byte counts choices (AtelSetUpMesWin). */
typedef struct AtelMessageWindow {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ char *message;
    /* 0x0C */ char *alternateMessage;
    /* 0x10 */ union { u32 w; u8 c[4]; } col;
    /* 0x14 */ u16 status;
    /* 0x16 */ u16 options;
    /* 0x18 */ int messageType;
    /* 0x1C */ u8 alignment;
    /* 0x1D */ u8 flags;
    /* 0x1E */ s8 initialChoice;
    /* 0x1F */ s8 cancelChoice;
    /* 0x20 */ s8 mode;
    /* 0x21 */ s8 requiredChoices;
    /* 0x22 */ u8 initialDigit;
    /* 0x23 */ u8 cancelDigit;
    /* 0x24 */ int initialValue;
    /* 0x28 */ int extraTypeFlags;
} AtelMessageWindow;

typedef struct CamInfo {
    s16 mapIndex;
    u8 pad2[4];
    s16 h06;
    float f08;
    float f0C;
    float f10;
    float f14;
    u8 pad18[8];
} CamInfo;

typedef struct Pair32 {
    s32 w0, w4;
} Pair32;

typedef void (*AtelExecHook)(Actor *, ActorBind *);
/* Opcode 0x40 replaces the saved byte until the breakpoint is cleared. */
typedef struct AtelBreakpoint {
    int key;
    int subkey;
    char *address;
    u8 padC[2];
    u8 savedOpcode;
    u8 resume;
} AtelBreakpoint;
typedef union OpShapeTex0 {
    s64 value;
    u32 words[2];
} OpShapeTex0;

typedef struct OpShapePacket {
    u16 flags;
    s16 count;
    s32 attrOffset;
    u8 pad08[8];
    OpShapeTex0 tex0;
    u8 pad18[8];
    s16 vertices[0];
} OpShapePacket;

/* Frame offsets count bytes from the start of the animation. */
static inline OpShapePacket *shapePacketAt(void *animation, s32 offset)
{
    return (OpShapePacket *)((u8 *)animation + offset);
}

/* Flag 0x20 selects the explicit ordering-table index instead of packet depth. */
typedef struct __attribute__((aligned(8))) ShapeParams {
    s16 p0, p1;
    s16 otIndex;
    s16 depthBias;
} ShapeParams;

/* Shared by ATEL, animated effects and particle trails. */
typedef struct ShapeDrawParams {
    u16 field00;
    u16 flags;
    union { u32 word; u8 channel[4]; } color;
    ShapeParams params;
    void *matrix;
    void *packet;
    u8 field18;
    u8 pad19[3];
    void *secondMatrix;
} ShapeDrawParams;

/* Standalone callers reserve a trailing quadword. Particle players embed
   just the 0x20-byte parameter block. */
typedef struct ShapeDrawWork {
    ShapeDrawParams draw;
    u8 pad20[16];
} ShapeDrawWork;

typedef struct RcefAnimation {
    u32 flags;
    ShapeAnimation *animation;
    u8 pad08[8];
    ShapeDrawParams draw;
    u8 pad30[16];
    s16 elapsed;
    s16 frame;
    s16 step;
    u8 pad46[2];
    void *matrix;
    float *color;
    float transformed[16];
} RcefAnimation;

/* Byte offsets are relative to the bank. Zero denotes an absent effect.
   Each effect starts with two channel lengths followed by packed keys. */
typedef struct AtelRumbleBank {
    s32 offsets[64];
} AtelRumbleBank;

typedef struct AtelRumbleEffect {
    u16 lengths[2];
} AtelRumbleEffect;

typedef struct AtelRumbleKey {
    u8 strength;
    u8 duration;
} AtelRumbleKey;

struct EvGameState;
typedef void (*AtelCtrlHook)(struct EvGameState *);

/* Samples of the controlled actor used for movement and encounter distance. */
typedef struct AtelActorMotion {
    float current[4];
    float previous[4];
} AtelActorMotion;

typedef struct EvGameState {
    GameFlags flags;
    u16 h4, h6;
    u8 b08, pad09;
    u16 controlledActorId, actorCount, savedActorId;
    u16 namespaceCount, h12, lineCount, backgroundCount, eventLineCount, controllerId;
    u8 *actorWork;
    Actor *(*getActor)(int id);
    int actorWorkSize;
    void (*onOpcode)(int id, u32 op);
    union AtelSaveVars *saveVars;
    char *externalVars;
    AtelTextEntry *messages;
    AtelTextEntry *alternateMessages;
    u8 pad3C[8];
    AtelRumbleBank *rumbleBank;
    ScrBlobQ *script;
    AtelCtrlHook onEvent;
    AtelCtrlHook onInit;
    AtelVarResolver resolveLocal;
    AtelExecHook beforeExec;
    AtelExecHook afterExec;
    int (*allowSignal)(void);
    AtelBreakpoint breakpoints[4];
    struct {
        unsigned b0 : 8;
        unsigned b1 : 8;
        u8 pad[6];
    } subA4[32];
    Pair32 pairs1A4[8];
    u8 interactionActive, pad1E5, interactionEvent, lastLoveParamId;
    u16 interactionActorId;
    u8 b1EA, pad1EB;
    /* Lines and boxes rank by squared radius, characters by squared distance. */
    float interactionScore;
    float interactionRadiusBonus;
    u32 activeFrames;
    ScrBlobQ **scripts;
    s32 *scriptFlags;
    int w200;
    AtelSepHeader *sepHeader;
    float f208;
    int w20C;
    union {
        s32 w;
        struct {
            unsigned b0 : 1;
            unsigned b1 : 1;
            unsigned b2 : 1;
            unsigned b3 : 1;
            unsigned b4 : 1;
            unsigned b5 : 1;
            unsigned b6 : 1;
            unsigned pad : 25;
        } b;
    } f210;
    s32 w214;
    AtelActorMotion motion;
} EvGameState;
extern EvGameState *D_0058E3D8;

/* Each queue reserves its last slot for a null callback. */
enum {
    ATEL_QUEUE_COUNT = 2,
    ATEL_QUEUE_CAPACITY = 15,
    ATEL_QUEUE_SLOTS = ATEL_QUEUE_CAPACITY + 1,
    ATEL_CALLBACK_NAME_BYTES = 8
};

/* Queue callbacks update their state in place and return nonzero when done. */
typedef int (*AtelQueueCallback)(int *state);
typedef struct AtelCallbackEntry {
    AtelQueueCallback fn;
    int state;
    char name[ATEL_CALLBACK_NAME_BYTES];
} AtelCallbackEntry;

typedef struct AtelCallbackQueue {
    AtelCallbackEntry entries[ATEL_QUEUE_SLOTS];
} AtelCallbackQueue;

/* An operand holds a variable ID until the VM resolves it in place. */
typedef union AtelVarRef {
    int id;
    void *address;
    float *real;
    int *integer;
    char *text;
    char **strings;
} AtelVarRef;

typedef struct T6_LtPt { s16 x; s16 y; s16 z; } T6_LtPt;

/* Transform callbacks copy XY as a pair and leave W untouched. */
typedef struct ScriptTranslation {
    s64 xy;
    float z, w;
} ScriptTranslation;

typedef union ScriptPosition {
    Vec4 vector;
    ScriptTranslation paired;
} ScriptPosition;

/* Property slots start at offset 0xA0 from the script object. */
struct ScriptWork {
    struct ScriptWork *next;
    struct ScriptWork *user;    /* script that spawned this object */
    struct T6_PrCls *cls;
    s32 frameTime;              /* advances by 0x1000 per unpaused frame */
    Vec4 m10[3];                /* basis vectors of the local transform */
    ScriptPosition position;    /* 0x40: translation of the local transform */
    float m50[4][4];
    T6_LtPt *pts;               /* 0x90: optional point table override */
    void *normals;              /* 0x94: optional normal table override */
    u8 pad98[8];
    char data[0];               /* variable-length work area */
};

/* ======== types from the 0x14xxxx-0x17xxxx (w2) ======== */

/* Character record, 0x1D8 bytes per entry, D_0030E0C0 points at the array.
 * DEBT(NAME): member names are placeholders (<type letter><hex offset>); only the
 * offsets/widths that the accessors in c_16CB98..c_16EBA8 use are known. The u16 table
 * h_B2[] holds text ids (it is passed to the string lookup func_0016F368). */
typedef struct ChrRec1D8 {
    u8  pad_00[0x14];
    s32 w14;
    u8  pad_18[8];
    u8  b20[0x28];      /* 0x20..0x47 */
    u8  pad_48[6];
    u16 h4E;
    u8  pad_50[0x30];
    u16 h80[3];         /* 0x80..0x85 */
    u8  pad_86[2];
    u8  b88[4];         /* 0x88..0x8B */
    u16 h8C[4];         /* 0x8C..0x93 */
    u8  pad_94[4];
    u16 h98[4];         /* 0x98..0x9F */
    u8  pad_A0[4];
    u16 hA4[2];         /* 0xA4..0xA7 */
    u8  bA8[2];         /* 0xA8..0xA9 */
    u16 hAA;
    u8  pad_AC;
    u8  bAD;
    u8  pad_AE[3];
    u8  bB1;
    u16 hB2[0x70];      /* 0xB2..0x191 */
    u8  pad_192[2];
    s32 w194;
    u8  pad_198[0x40];
} ChrRec1D8;


/* ======== types from the 0x19Bxxx-0x1A2xxx voice/pool/task code (w3) ======== */

/* Voice/pool/task code, owner reached through g_pMainWork (area 0x19Bxxx-0x19Dxxx).
   DEBT(NAME): every W3* type name and every member name in this section is a guess from field usage only. */
typedef struct W3Pair { /* memory buffer (8 bytes), allocated by rcdtChunkNew */
    u8 *ptr;
    int size;
} W3Pair;

/* Text/binary stream reader (tokenizer); 0x8C bytes, allocated by func_0019D648. DEBT(NAME): guess. */
typedef struct W3Reader {
    W3Pair *buf;
    u8 *cur;
    int mode;   /* 0: binary, 1: text */
    s8 delim[0x80]; /* nonzero for separator characters */
} W3Reader;

/* Opaque objects living on the stack of func_0019D3C8; only their sizes are known */

typedef struct W3Obj20 { float v[8]; } W3Obj20; /* two (x, y, z, 1) vectors, see func_0018F310 */

typedef struct W3ObjBig { u8 pad[0x240]; } W3ObjBig;

typedef struct W3Item {
    u32 id;
    void (*dtor)(struct W3Item *o);
    void (*update)(struct W3Item *o);
    void (*draw)(struct W3Item *o);
} W3Item;

/* GS transfers can be queued as scene objects. */
typedef struct W3Img {
    W3Item item;
    u32 flags;           /* 0x10, bit0: owns buf */
    u8 pad14[4];
    unsigned long long bitbltbuf;
    unsigned long long trxpos;
    unsigned long long trxreg;
    int frameCount;
    int stride;          /* 0x34 */
    u8 *buf;             /* 0x38 */
    int pendingFrame;
} W3Img;

/* GS TEX0 register (sceGsTex0 layout) */
typedef struct V2Tex0 {
    u64 tbp0 : 14; u64 tbw : 6; u64 psm : 6; u64 tw : 4; u64 th : 4; u64 tcc : 1; u64 tfx : 2;
    u64 cbp : 14; u64 cpsm : 4; u64 csm : 1; u64 csa : 5; u64 cld : 3;
} V2Tex0;

/* OMD offsets are relative to the model header. Each primitive group
   has a 16-byte header followed by pc records of the selected type. */
enum {
    OMD_G3 = 0, OMD_G3L, OMD_GT3, OMD_GT3L,
    OMD_G4, OMD_G4L, OMD_GT4, OMD_GT4L
};

typedef struct OmdPrimH {
    s8 flag;
    s8 ptype;
    s16 pc;
    u8 tno, timposx;
    u8 res[2];
    union {
        u32 words[2];
        u16 halves[4];
    } tex0;
} OmdPrimH;

/* A G3 record can leave the next header only word aligned. The textured
   groups used for animation and bump mapping carry a doubleword TEX0. */
typedef union OmdTexturedGroup {
    OmdPrimH header;
    struct {
        u32 prefix[2];
        union { V2Tex0 reg; u64 packed; } tex0;
    } texture;
} OmdTexturedGroup;

typedef struct OmdH {
    s32 flag;
    s32 pa;
    s32 va, na;                 /* position and normal offsets from the packet base */
    s16 pc, vc, nc;
    union {
        struct { u8 alpha, alphafix; } bytes;
        u16 drawId;
    } blend;
    s16 res[2];
    s32 vna;                    /* packed vertex-to-normal index offset when flag bit 3 is set */
    OmdPrimH prim[1];
} OmdH;

typedef struct OmdG3 { u32 col[3]; u16 v[3]; u16 pad; } OmdG3;
typedef struct OmdGT3 {
    float normal[3]; /* bump mapping reuses the color words for a face normal */
    u16 v[3];
    u16 pad;
    u16 st[3][2];
} OmdGT3;
typedef struct OmdG4 { u32 col[4]; u16 v[4]; } OmdG4;
typedef struct OmdGT4 { u32 col[4]; u16 v[4]; u32 uv[4]; } OmdGT4;

/* Lit OMD records append four normal indices. Triangles use only three. */
typedef struct { OmdG3 face; u16 n[3], pad; } OmdG3L;
typedef struct {
    u8 col[12];
    u16 vi[3];
    u16 pad12;
    u16 uv[6];
    u16 ni[3];
    u16 pad26;
} OmdGT3L;
typedef struct { OmdG4 face; u16 n[4]; } OmdG4L;
typedef struct {
    u32 color[4];
    s16 vertex[4];
    struct { s16 u, v; } uv[4];
    s16 normal[4];
} OmdGT4L;

static inline u16 omdDrawId(const OmdH *model)
{
    return model->blend.drawId;
}

static inline OmdPrimH *omdPrimitives(OmdH *model)
{
    return (OmdPrimH *)((u8 *)model + model->pa);
}

static inline OmdTexturedGroup *omdTextureGroup(OmdH *model)
{
    return (OmdTexturedGroup *)((u8 *)model + model->pa);
}

static inline T6_LtPt *omdVertices(OmdH *model)
{
    return (T6_LtPt *)((u8 *)model + model->va);
}

/* Shared by resource types 0x20003 and 0x20006. */
typedef struct W3ImgPair {
    u32 id;
    void (*dtor)(struct W3ImgPair *);
    void (*update)(struct W3ImgPair *);
    void (*draw)(struct W3ImgPair *);
    s16 width, height;
    int w14;
    union {
        u64 raw;
        V2Tex0 fields;
    } tex0;
    W3Img image;
    W3Img palette;
} W3ImgPair;

/* The last transfer frame holds the animated 256-entry palette. */
typedef struct RcPaletteAnimation {
    u32 flags;
    u16 ticks;
    s16 colorOffset;
    s16 sourceFrame;
    u8 mode, delay;
    W3Img *img;
} RcPaletteAnimation;

typedef struct W3Obj { /* returned by func_0019D0C0; 0xE8+ bytes */
    int w00;
    u8 pad04[0x3C];
    float position[4];
    float angles[4];
    float f60;
    float f64;
    u8 pad68[0x7B];
    u8 flagsE3;
    u8 enableE4;
} W3Obj;

typedef struct R2AnimFrame {
    u8 cell;
    u8 time;
    u16 h2;
} R2AnimFrame;

typedef struct R2Anim {
    u32 flags;      /* bit0: stopped, bit1: backwards, 0xF00: end mode (0 loop, 0x100 hold) */
    s16 time;       /* 4: ticks spent in the current frame */
    s16 cur;        /* 6: current frame */
    s32 n;          /* 8: frame count */
    R2AnimFrame *frames; /* C */
    W3Img *img;     /* 10 */
    s32 speed;      /* 14: 0x100 = one tick per update */
    s32 frac;       /* 18 */
    u8 pad1C[4];
} R2Anim; /* 0x20 */

typedef struct W3Voice {
    u32 flags;
    int i04;
    int i08;
    int i0C;
    int i10;
    float f14;
    u8 pad18[0xC];
    int i24;
    int i28;
    int i2C;
    int i30;
    u16 tbp0;
    u16 cbp;
    u64 d38;
    u8 rgba[3];
    u8 b43;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    float f70;
    int i74;
    int i78;
    int i7C;
    int i80;
    u8 pad84[0xC];
    R2Anim sub90;
    RcPaletteAnimation palette;
} W3Voice; /* 0xC0 */

/* object kept in W3Pool.objs: a small vtable-like head. DEBT(NAME): guess */
typedef struct W3Pool {
    u32 flags;
    int count;
    W3Voice *voices;
    int nobj;        /* 0x0C */
    W3Item **objs;   /* 0x10 */
    void *buf14;     /* released by rcbgSceneFini */
    s16 numItems;  /* 0x18 */
    s16 curItem;   /* 0x1A */
    void *items[16]; /* 0x1C..0x5C, indexed by numItems */
    int i5C;       /* 0x5C */
    int i60;       /* 0x60 */
    int i64;       /* 0x64, read by rcbgSceneLoad */
    u8 pad68[8];
    u8 blk70[0x10]; /* 0x70..0x9F: three 16-byte blocks read by rcbgSceneLoad */
    u8 blk80[0x10];
    u8 blk90[0x10];
    u8 padA0[0x10];
    int iB0;       /* 0xB0 */
    float fB4;
    float fB8;
    float fBC;
    float fC0;
    float fC4;
    int iC8;
    float fCC;
    int iD0;
    int iD4;
    int iD8;
    int iDC;
    int iE0;
    int iE4;
    float fE8;
    int iEC;
    float fF0;
    int iF4;
    int iF8;
    float fFC;
    int i100;
    int i104;
    float f108;
    int i10C;
    u32 w110;
    void *pktCur;  /* 0x114 */
    u8 pad118[8];  /* the object is 0x120 bytes (rcbgSceneInit) */
} W3Pool;

typedef struct W3Core {
    int npool;
    W3Pool *pools;
    W3Pool *pool;
    void *buf0C; /* 64 KiB buffer allocated by rcbgPreInit */
    int w10;
} W3Core;

typedef struct W3Owner {
    W3Core *core;
    struct W3Sub *sub; /* helper object most wrappers forward to */
    int w08;
    int w0C; /* DEBT(NAME): lazily created object, see func_001947E0 */
    W3Pair *buf10; /* DEBT(NAME): buffers released by rcbgFini */
    W3Pair *buf14;
    W3Pair *buf18;
} W3Owner; /* 0x1C bytes, allocated by func_00194530 */

/* Cooperative task (script-thread like) with a small stack of handler functions. DEBT(NAME): guess. */
struct W3Task;

typedef void (*W3TaskFn)();

typedef struct W3Frame {
    int count;   /* e.g. remaining wait ticks */
    int arg1;
    int arg2;
    int arg3;
} W3Frame;

typedef struct W3Task {
    u32 flags;               /* 1: alive, 2: re-run, 4: finished */
    struct W3Task *prev;
    struct W3Task *next;
    W3TaskFn fn[8];          /* 0x0C: handler stack */
    W3Frame frame[8];        /* 0x2C: per-handler data */
    int sp;                  /* 0xAC */
    W3TaskFn fnExit;         /* 0xB0 */
    W3TaskFn fnCleanup;      /* 0xB4 */
    int prio;                /* 0xB8 */
} W3Task; /* 0xBC */

typedef struct W3Sched {
    W3Task head;
    W3Task tail;             /* sentinel, prio 0xFFFF */
    int i178;
} W3Sched;


/* ======== types from the 0x1A8850-0x1D0D48 battle/party/system code (w4) ======== */

/* Worker 4 header: 0x1A8850-0x1D0D48. This range looks like the battle character / party / system
   config code: 31 BtlChr records (stride 0xC50, array pointer D_00662574, id validated by
   MsBtlChrNumCheck), 18 party slots (stride 0x94) and a big system block at D_003172F0.
   No source file name string for this range was found in the ELF (neighbours: "BtlResident",
   "INIT BATTLE"). All struct and member names below are guesses unless noted (DEBT(NAME)). */

/* The battle loops test pairs of state bytes with a single word load. */
typedef union BattleParticipation {
    struct {
        s8 active;
        s8 savedActive;
        u8 scriptFlag295;
        s8 fA8B;
    } bytes;
    u32 packed;
} BattleParticipation;

typedef union BattleCondition {
    struct {
        s8 death;
        s8 escaped;
        s8 stone;
        s8 fA8F;
    } bytes;
    u32 packed;
} BattleCondition;

#define BATTLE_ACTIVE_OR_SCRIPT_MASK 0x00FF00FFu
#define BATTLE_DEATH_OR_STONE_MASK 0x00FF00FFu

/* Battle/party character record, stride 0xC50, array at D_00662574 (see MsGetMon).
   Only members touched by decompiled code are named. */
typedef struct BattlePositionRef {
    s8 formation, kind, index;
} BattlePositionRef;

enum {
    BTL_POS_PARTY = 3, BTL_POS_SUMMON, BTL_POS_MONSTER,
    BTL_POS_ESCAPE_DELTA = 3
};

/* Only the first record supplies the format and formation count.
 * Every vector offset is relative to the beginning of the table. */
typedef struct BattleFormation {
    s8 compact, formationCount;
    s8 result9, result10;
    s8 partyCount, summonCount, monsterCount;
    u8 pad07[2];
    s8 scalarCount;
    u8 pad0A[6];
    s32 partyOffset;
    s32 partyEscapeOffset;
    s32 summonOffset;
    s32 summonEscapeOffset;
} BattleFormation;

typedef struct BattleFormationFull {
    BattleFormation header;
    s32 monsterOffset;
    s32 monsterEscapeOffset;
    u8 pad28[4];
    s32 scalarOffset;
    float origin[4];
    float vector9[4], vector10[4];
} BattleFormationFull;


/* ======== types from the 0x1D1DF8-0x1F9938 battle actor helpers and event-script opcodes (w5) ======== */

/* Up to four actions are queued together. MsGetCommand resolves either ID. */
typedef struct BattleAction {
    u16 commandIds[2];
    u8 pad4[4];
    s32 targets;
    s32 result;
} BattleAction;

typedef struct BattleCommand {
    u8 id;
    u8 sub;
    u8 actionIndex;
    u8 actionCount;
    u8 f4;
    u8 reflectStep;
    u8 f6;
    u8 f7;
    BattleAction actions[4];
} BattleCommand;

/* D_00317690 is also the tail of the input and command queues in GameState. */
typedef struct BattleCommandQueue {
    BattleCommand entries[62];
    s8 inputCount;
    s8 count;
    u8 ctbTicks;
    u8 ctbInterval;
} BattleCommandQueue;


/* ======== types from the 0x1A8850-0x1D0D48 battle/party/system code (w4) ======== */

/* Battle/party character record, stride 0xC50, array at D_00662574 (see MsGetMon), returned by MsGetChr(id).
   DEBT(NAME): merged from the w4 "BtlChr" and the w5 "Chr" (same record: both come from MsGetChr) -- member names
   are f<hex offset>; only members touched by decompiled code are named. Signedness of fB3/fE0/f1C5/f1C8 differs between
   the two views (see the DEBT(TYPE) notes). */
/* Each map byte selects a four-byte record after the even-padded map.
 * A record points to a counted list of signal entries relative to the header. */
typedef struct MsAtelRequestTable {
    u8 actorCount;
    u8 count;
    u8 map[1];
} MsAtelRequestTable;

typedef struct MsAtelTarget {
    u8 actor;
    u8 b1;
    s16 listOffset;
} MsAtelTarget;

typedef struct MsAtelEntryList {
    u16 count;
    u16 entries[1];
} MsAtelEntryList;

enum BattleTimedStatus {
    BTL_SLEEP, BTL_SILENCE, BTL_DARKNESS, BTL_SHELL, BTL_PROTECT, BTL_REFLECT,
    BTL_NUL_ELEMENT_08, BTL_NUL_ELEMENT_01, BTL_NUL_ELEMENT_04, BTL_NUL_ELEMENT_02,
    BTL_REGEN, BTL_HASTE, BTL_SLOW, BTL_TIMED_COUNT
};

enum BattleStatusEffectFlags {
    BTL_TICK_ROUND = 1,
    BTL_UPDATE_ROUND_EFFECT = 2,
    BTL_TICK_TURN = 4,
    BTL_UPDATE_TURN_EFFECT = 8,
    BTL_SKIP_EFFECT = 0x10,
    BTL_STATUS_GROUP_20 = 0x20,
    BTL_STATUS_GROUP_40 = 0x40,
    BTL_STATUS_GROUP_80 = 0x80
};

/* Rate indices 0..11 select status bits. Indices 12..24 have turn counters. */
typedef struct BattleStatusRates {
    u8 rate[25];
    u8 turns[BTL_TIMED_COUNT];
} BattleStatusRates;

typedef struct BattleStatusMask {
    u16 flags;
    u16 timed;
    u16 flags2;
} BattleStatusMask;

/* Shared by the customization and aeon growth tables (group 0x2F). */
typedef struct BattleUpgrade {
    u8 targetMask;
    u8 pad1;
    u16 resultId;
    u16 materialId;
    u8 amount; /* material cost for abilities, stat increment for growth */
    u8 isStat;
} BattleUpgrade;

typedef struct BattleTextOffset {
    u16 offset;
    u16 metadata;
} BattleTextOffset;

typedef union BattleTextPair {
    BattleTextOffset parts[2];
    u32 packed[2];
} BattleTextPair;

typedef struct BattleText {
    BattleTextPair name;
    BattleTextPair help;
} BattleText;

/* Auto-ability record read through GameState.autoAbilityTable (group 0x0D, file 9). */
typedef struct BattleAutoAbility {
    BattleTextPair name;
    BattleTextPair help;
    u8 flags;
    u8 attackElements;
    u8 elements[4];
    BattleStatusRates attackStatus;
    u8 statusResist[25];
    u8 statPercent;
    u16 statMask;
    BattleStatusMask autoStatus;
    u16 attackStatusFlags;
    u16 resistFlags;
    u16 abilityFlags[3];
    u8 icon;
    u8 group;
    u8 rank;
    u8 variant;
} BattleAutoAbility;

/* One hit. MsMergeDamage sums HP, MP and CTB changes across a slot. */
typedef struct BtlDamageEntry {
    s8 b0;
    s8 b1;
    u8 b2;
    u8 mode;
    u8 b4;
    u8 pad5;
    u8 b6;
    u8 statusTurns[BTL_TIMED_COUNT];
    u16 statusFlags;
    u16 statusFlags2;
    u16 hitFlags;
    u16 originalHitFlags;
    s32 baseDamage;
    s32 value[3];
} BtlDamageEntry;

typedef struct BtlDamageSlot {
    u8 first;
    u8 count;
    u8 id; /* 0xFF when free */
    u8 sub;
    u8 flags;
    u8 processingFlags;
    u8 b6;
    u8 itemPending;
    s16 stolenQuantity;
    u16 stolenItem;
    u8 gilPending;
    u8 padD[3];
    s32 stolenGil;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 lastTarget;
    BtlDamageEntry ent[16];
} BtlDamageSlot;

/* Each battle character owns a command window and two equipment lists. */
typedef struct BtlPlyWin {
    u16 commands[20];
    u16 left[8];
    u16 f38[8];
    u16 f48[24];
    u16 f78[24];
    u16 fA8[32];
    u16 fE8[32];
    u16 f128[24];
    u16 weapons[200];
    u16 armor[200];
} BtlPlyWin;

typedef struct BattleDropTable {
    u16 itemIds[4];
    u8 quantities[4];
} BattleDropTable;

typedef struct BtlItemSlot {
    u16 gil;
    u16 ap[2];
    u16 learnCommand;
    u8 dropRates[2];
    u8 stealRate;
    u8 equipmentRate;
    BattleDropTable drops[2]; /* normal, overkill */
    u16 stealItems[2];
    u8 stealQuantities[2];
    u16 bribeItem;
    u8 bribeQuantity;
    u8 slotRollBase;
    u8 equipmentB8;
    u8 equipmentBA;
    u8 equipmentB9;
    u8 abilityRollBase;
    u16 equipmentAbilities[7][2][8]; /* owner, weapon/armor, ability */
    u8 b112;
    u8 gilStealBase;
    u8 pad114[4];
} BtlItemSlot;

/* 532 group 11 overlays contain three sections with the script at +0x10.
 * Overlay 09252 has a non-null pointer but a different payload layout. */
typedef struct BattleEffectScript {
    u32 sectionCount;
    s32 scriptOffset;
    s32 requestTableOffset;
} BattleEffectScript;

/* Slots at +8, +0x14 and +0x18 include integer-returning and bare return stubs.
 * The resident code does not establish a common call signature. */
typedef union BattleEffectEntry {
    int (*withResult)(void);
    void (*withoutResult)(void);
} BattleEffectEntry;

/* Shared by the resident effect dispatcher and character and event overlays.
 * The script pointer separates two runs of callback vectors. */
typedef struct BattleEffectOverlay {
    int (*start)(int effectId);
    int (*release)(int); /* DEBT(TYPE): event cleanup needs the int return convention, but ignores the result. */
    BattleEffectEntry callback08;
    void (*process0)(int);
    void (*process1)(int);
    BattleEffectEntry callbacks14[2];
    BattleEffectScript *script;
    BattleEffectEntry callbacks20[8]; /* optional vectors at 0x20 through 0x3c */
} BattleEffectOverlay;

typedef struct MonsterTextEntry {
    u16 offset;
    u16 metadata;
} MonsterTextEntry;

typedef struct MonsterData {
    MonsterTextEntry name;
    MonsterTextEntry info[2];
    MonsterTextEntry detail[2];
    s32 hp;
    s32 mp;
    s32 overkill;
    u8 stats[8];
    u16 flags;
    u8 b2A;
    u8 elements[4];
    u8 statusResist[25];
    u16 h48;
    u16 h4A;
    u16 h4C;
    u16 h4E;
    u16 commands[16];
    u16 h70;
    u8 pad72[2];
    u16 h74;
    u8 b76;
    u8 b77;
    u16 captureId;
    u8 pad7A[6];
    u8 text[1];
} MonsterData;

/* The same character slot owns a monster bundle or a sound bank. */
typedef struct BattleSoundBank {
    s32 sectionCount;
    s32 soundOffset;
    s32 extraOffset;
} BattleSoundBank;

typedef struct BattleMonsterFile {
    s32 sectionCount;
    s32 scriptOffset;
    s32 requestsOffset;
    s32 dataOffset;
    s32 offset10;
    s32 itemsOffset;
    s32 soundOffset;
    s32 alternateDataOffset;
} BattleMonsterFile;

/* The block cleared by MsSetRamChr at BtlChr + 0x200. */
typedef struct BattleChrParams {
    u8 name[0x28];
    u8 displayName[0x28];
    u8 flags250;
    u8 partyFlags;
    u8 equipmentIds[2]; /* weapon, armor */
    s32 maxHp;
    s32 maxMp;
    s32 baseMaxHp, baseMaxMp, overkillThreshold;
    u8 strength;
    u8 defense;
    u8 magic;
    u8 magicDefense;
    u8 agility;
    u8 luck;
    u8 evasion, accuracy;
    u8 statBonuses[8];
    u16 flags278;
    u8 f27A;
    u8 f27B;
    u8 overdrive;
    u8 maxOverdrive;
    u8 savedOverdrive;
    u8 f27F;
    u8 f280;
    u8 f281;
    u8 f282;
    u8 f283;
    u8 f284;
    u8 f285;
    u8 f286;
    u8 f287;
    u8 doomCount;
    u8 doomDuration;
    u8 f28A;
    u8 f28B;
    s32 f28C;
    s32 currentHp;
    s32 currentMp;
    u8 f298;
    u8 f299;
    u8 f29A;
    u8 f29B;
    u8 f29C;
    u8 f29D;
    BattleStatusRates attackStatus;
    u16 attackStatusFlags;
    u16 statusFlags;
    u8 statusTurns[BTL_TIMED_COUNT];
    u8 pad2D5[0x1];
    u16 statusFlags2;
    u16 savedStatusFlags;
    u8 savedStatusTurns[BTL_TIMED_COUNT];
    u8 pad2E7[0x1];
    u16 savedStatusFlags2;
    BattleStatusMask autoStatus;
    BattleStatusMask baseAutoStatus;
    BattleStatusMask extraAutoStatus;
    u8 f2FC;
    u8 f2FD;
    u8 f2FE;
    u8 f2FF;
    u8 f300;
    u8 statusResist[25];
    u16 f31A;
    u8 f31C;
    u8 f31D;
    u8 statLevels[6];
    u16 knownCommands[22];
    u16 commandUseFlags[22];
    u16 abilityFlags[3];
    u8 pad382[4];
    u16 f386;
    u16 f388;
    u8 dieAfterAction;
    u8 extraCommandCount;
    u8 f38C;
    u8 f38D;
    u8 f38E;
    u8 f38F;
    u8 doublecast;
    u8 f391;
    u8 f392;
    u8 f393;
    u8 f394;
    u8 pad395;
    u16 captureId;
    u8 f398;
    u8 f399;
    u8 f39A;
    u8 f39B;
    u8 f39C;
    u8 f39D;
    u8 f39E;
    u8 actionsTaken;
    u8 f3A0;
    u8 f3A1;
    u8 pad3A2[2];
    s32 f3A4, f3A8, f3AC;
    s32 creditedModeMask;
    s32 f3B4;
    s32 f3B8;
    s32 f3BC;
    u8 f3C0;
    u8 f3C1;
    u8 deathMode;
    u8 pad3C3;
    s32 bribeGil;
    s32 bribeThreshold;
    float apMultiplier;
    u8 pad3D0[2];
    s16 gilStealRate;
    u8 f3D4;
    u8 f3D5;
    u8 f3D6;
    u8 mixResolved;
    u8 f3D8;
    u8 f3D9;
    u16 extraCommands[4];
    u8 extraCommandPositions[4];
    s8 f3E6[2];
    s8 f3E8[2];
    u8 pad3EA[0x2];
} BattleChrParams;

/* Phases 0 and 1 supply the two motion and camera requests for an action. */
typedef struct BattleActionPresentation {
    u8 motion[2];
    u8 pad02[2];
    u16 camera[2];
    u16 cameraArg[2];
} BattleActionPresentation;

typedef struct BattleScreenPoint {
    s32 x;
    s32 y;
} BattleScreenPoint;

typedef struct BtlChr {
    Chr *chr; /* 3D model character (Ch_GetWaitMotion/func_00110B78 take it) */
    s32 f04;
    s32 f08;
    u8 f0C;
    u8 fD;
    u16 fE;
    s8 f10;
    s8 f11;
    s8 f12;
    u8 specialWeaponId;
    u8 f14;
    s8 f15;
    s8 f16[4];
    s8 f1A;
    u8 f1B;
    s8 f1C;
    s8 weaponVisible;
    s8 f1E; /* bind effect pending (MsBtlChrRegist) */
    u8 f1F;
    s8 f20;
    s8 f21;
    s8 f22;
    u8 f23;
    s8 f24;
    s8 f25;         /* selected entry of f26 (func_001B6310) */
    s8 f26[3];
    s8 f29;
    s8 f2A[3];
    s8 f2D;         /* all f2E set (msSetChrBodyHit) */
    s8 f2E[4];
    s8 f32;
    s8 f33;
    s8 f34;
    s8 f35;
    u8 f36;
    s8 f37;
    s8 f38;
    s8 f39;
    s8 f3A;
    u8 f3B;
    union {
        u16 flags;
        struct { u8 base; s8 temporary; } bytes;
    } normalCalc;
    u8 f3E;
    u8 pad3F[0x1];
    float f40;
    float f44;
    union {
        void *buffer;
        BattleMonsterFile *monsterFile;
        BattleSoundBank *soundBank;
    } file;
    struct Oef2Hdr *effectResource;
    float f50[3]; /* battle position copied by func_001E0410 */
    s32 f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    float positionOverride[4];
    float f80[4];
    float moveTargetPos[4];
    float directionTarget[4];
    u8 fB0;
    u8 fB1;
    u8 fB2;
    s8 fB3;
    u8 fB4;
    u8 fB5;
    u8 fB6;
    u8 fB7;
    u8 fB8;
    u8 fB9;
    u8 fBA;
    u8 fBB;
    u16 fBC;
    u8 padBE[0x2];
    u16 fC0;
    s16 fC2;
    u8 fC4;
    u8 fC5;
    u8 scaleMultiplier;
    s8 fC7;
    u8 fC8;
    u8 fC9;
    u8 fCA;
    u8 fCB;
    u8 moveCount;
    u8 savedMoveCount;
    u8 moveCount2;
    u8 fCF;
    u8 padD0[0x1];
    u8 fD1;
    u8 fD2;
    u8 fD3;
    u8 fD4;
    u8 fD5;
    u8 moveTargetId;
    u8 fD7;
    u8 fD8;
    s8 moveArc;
    u8 fDA;
    u8 fDB;
    u8 fDC;
    u8 fDD;
    u8 fDE;
    u8 fDF;
    s8 fE0;
    u8 padE1[0x1];
    s8 fE2;
    u8 fE3;
    u8 fE4;
    u8 fE5;
    u8 fE6;
    u8 fE7;
    u8 fE8;
    u8 fE9;
    u8 fEA;
    u8 fEB;
    u8 fEC;
    u8 directionCached;
    u8 directionFramesLeft;
    u8 directionRampFrames;
    u8 directionHoldFrames;
    u8 directionTargetId;
    s8 fF2;
    s8 fF3;
    s8 fF4;
    u8 fF5;
    s8 fF6;
    u8 fF7;
    u8 fF8;
    u8 fF9;
    s8 victoryMotionStarted;
    s8 fFB;
    u8 fFC;
    s8 fFD; /* display flags read by MsBtlChrRegist */
    u8 fFE;
    u8 fFF;
    u8 f100;
    u8 f101;
    u8 f102;
    u8 pad103[3];
    u8 f106;
    s8 hitReactionFlags;
    s8 f108;
    u8 f109;
    s8 f10A;
    s8 f10B;
    s8 f10C;
    s8 f10D;
    s8 f10E;
    u8 f10F;
    u8 f110;
    u8 f111;
    u16 f112;
    u16 accelFrames;          /* also the spline index in spline mode */
    u16 cruiseFrames;
    u16 brakeFrames;
    u16 f11A;
    float initialSpeed;
    float moveSpeed;
    float maxSpeed;
    float moveAccel;
    float f12C;
    float moveYaw;
    float yawSpeed;
    float yawAccel;
    float movePitch;
    float pitchSpeed;
    float pitchAccel;
    float targetOffset;
    float f14C;
    float f150[3];
    float f15C;
    float distanceMoved;
    float moveDistance;
    float verticalAccel;
    u32 flags;
    u16 f170, f172;
    u8 f174;
    u8 f175;
    u8 f176[2];
    s8 f178;
    u8 f179, f17A;
    u8 f17B; /* motion bin index (MsSetMotBinAddress) */
    float f17C;
    float f180;
    float f184;
    float f188;
    float f18C;
    float f190;
    float f194;
    float f198;
    float f19C;
    u8 pad1A0[0x4];
    float f1A4;
    float f1A8;
    float f1AC;
    float f1B0;
    float fixedDirection;
    void *f1B8;
    BattlePositionRef battlePosition;
    s8 f1BF;
    BattlePositionRef returnPosition;
    u8 pad1C3[0x1];
    u8 f1C4;
    s8 f1C5;
    s8 f1C6;
    u8 pad1C7[0x1];
    s8 f1C8;
    BattlePositionRef savedPosition;
    s8 f1CC;
    s8 f1CD;
    u8 f1CE;
    u8 f1CF;
    s8 f1D0;
    s8 f1D1;
    s8 f1D2;
    u8 pad1D3;
    float f1D4[8];
    float f1F4;
    float f1F8;
    float f1FC;
    BattleChrParams params;
    BattleCommand f3EC;
    BtlDamageSlot damage[2];
    u8 f9E4;
    u8 f9E5;
    u8 f9E6;
    u8 pad9E7[0x1];
    s32 f9E8;
    float f9EC;
    float f9F0;
    s32 f9F4, f9F8, f9FC;
    u8 fA00[0x20]; /* DEBT(NAME): id list filled by MsGetTargetListWakka */
    u8 linkedTargets[0x20];
    u8 hitTargets[0x40]; /* one target ID per hit, including repeats */
    s32 fA80;
    s32 fA84;
    BattleParticipation participation;
    BattleCondition condition;
    s8 captureOnDeath;
    s8 captureResult;
    s8 fA92;
    s8 fA93;
    s8 fA94;
    s8 fA95;
    s8 fA96;
    s8 fA97;
    s8 fA98;
    s8 fA99;
    s8 fA9A;
    s8 fA9B;
    u8 padA9C[0x1];
    s8 fA9D;
    u16 fA9E;
    u8 padAA0[0x4];
    u8 fAA4;
    u8 fAA5;
    u8 fAA6;
    u8 fAA7;
    u8 fAA8;
    u8 fAA9;
    s8 fAAA;
    u8 fAAB;
    u8 fAAC;
    s8 fAAD;
    s8 deathSourceId;
    u8 fAAF;
    s8 fAB0;
    s8 fAB1;
    u8 fAB2;
    s8 fAB3;
    u8 fAB4;
    s8 scriptBin;
    s8 scriptActorCount;
    s8 inputActionRequested; /* suppress duplicate requests while the input cue waits */
    s8 fAB8;
    s8 fAB9;
    u8 padABA;
    s8 effectState;
    s8 specialWeaponMotionPending;
    s8 readPending;
    s8 fABE;
    s8 fABF;
    BattleActionPresentation presentation;
    u8 fACC;
    s8 fACD;
    u8 fACE;
    u8 fACF;
    u8 fAD0;
    u8 fAD1;
    u8 fAD2;
    u8 fAD3;
    u8 deferEffectCamera;
    s8 fAD5;
    s8 fAD6;
    u8 fAD7;
    u8 padAD8[0x1];
    s8 fAD9;
    s16 fADA;
    u16 magicEffectSerial;
    u16 sharedEffectSerial;
    u16 statusEffectSerial;
    u16 fAE2;
    u16 fAE4;
    u16 reflectEffectSerial;
    u8 padAE8[0x2];
    u16 fAEA;
    s32 fAEC; /* effect level (Ch_EffectSetEffectLevel) */
    s32 statusEffects[24];
    s32 fB50[4];
    int prayerEffectId;
    s32 reflectEffectKey;
    int afterimageId;
    s32 sepIds[32];
    u8 soundReady;
    u8 pendingSoundTransfers; /* pending sound transfers of this character (MsSEPtransProcess) */
    u8 soundTransferCount;
    u8 padBEF[5];
    BattleScreenPoint projectedCursor;
    BattleScreenPoint cursor;
    BattleScreenPoint numberPos;
    BattleScreenPoint clampedNumberPos;
    BattleScreenPoint groundPosition;
    u16 currentCommandId;
    u8 fC1E;
    u8 overkillAchieved;
    s32 overkillRemaining;
    u8 fC24;
    u8 fC25;
    s16 fC26;
    float selectionScore;
    float countdownPhase;
    float deathPositionY;
    u8 infoIndex, detailIndex;
    u16 fC36;
    ScrBlobQ *battleScript;
    MsAtelRequestTable *requests;
    MonsterData *monsterData[2];
    BtlItemSlot *items;
    BattleEffectOverlay *effectOverlay;
} BtlChr;

/* Party slot record, stride 0x94, array inside SaveData (+0x55CC == D_0031EA9C); also returned by MsGetSavePlayerPtr(id).
   DEBT(NAME): member names are offsets until the meaning is known. v1C..v58 came from the (w7) "GameSettings" view of
   the same record: MsGetSavePlayerPtr is defined in C as returning a PartySlot, so the two are the same object. */
typedef struct PartySlot {
    u16 nameOffset;
    u16 nameMetadata;
    s32 f04;
    s32 f08;
    u8 f0C[8];
    s32 f14;
    s32 f18;
    s32 v1C;
    s32 v20;
    s32 v24;
    s32 v28;
    u8 flags2C;
    u8 f2D;
    u8 f2E;
    u8 stats[8];
    u8 b37;
    u8 b38;
    u8 b39;
    u8 b3A;
    u8 f3B;
    u8 b3C;
    u8 b3D;
    u16 commandBits[6]; /* 0x3000..0x305F */
    u16 abilityFlags[3];
    s32 v50;
    s32 v54;
    s32 v58;
    u8 pad5C[4];
    u16 modeUsesRemaining[20];
    s32 learnedModeMask;
    u8 pad8C[0x94 - 0x8C];
} PartySlot;

/* The ATEL event state is the start of the save body at D_003194D0.
 * A memory card file prefixes this body with a separate 64-byte summary. */
typedef char SaveCharacterName[0x14];

/* The script reset clears this entire bank, including the halfword
 * read by func_0014AC00 at SaveData + 0xBEC. */
typedef union AtelSaveVars {
    u8 bytes[ATEL_SAVE_VAR_BYTES];
    struct {
        u8 pad00[0xA00];
        u16 hA00;
    } fields;
} AtelSaveVars;

/* ATEL copies the requested status to the active status on battle exit.
 * Clearing the low byte preserves the independent playback and fade flags. */
typedef s32 AtelBattleEndStatus;

enum {
    ATEL_END_MODE_MASK = 0xFF,
    ATEL_END_NO_FANFARE = 0x100,
    ATEL_END_NO_GAME_OVER = 0x200,
    ATEL_END_NO_WINDOW_FADE = 0x10000,
    ATEL_END_DEFAULT = ATEL_END_NO_WINDOW_FADE | 1
};

typedef struct AtelEventLocation {
    u16 eventId, previousEventId;
    u16 map, previousMap;
    u16 mapParam, previousMapParam;
    u8 entry, previousEntry;
    u16 area;
} AtelEventLocation;

/* The snapshot stores each entry in a halfword. Restore reads only the low byte. */
typedef struct AtelEventSnapshot {
    u16 eventId, previousEventId;
    u16 map, previousMap;
    u16 mapParam, previousMapParam;
    u16 entry;
    union { u16 word; u8 byte; } previousEntry;
} AtelEventSnapshot;

typedef struct AtelPartySnapshot {
    u8 valid;
    u8 members[3];
    s32 joinedMask;
} AtelPartySnapshot;

/* Shared by the save inventory, battle drops and menu equipment lists. */
typedef struct SaveEquipment {
    u16 nameId;
    u8 occupied;
    u8 flags;
    u8 owner;
    u8 kind;
    u8 equippedBy;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 slots;
    u16 fC;
    u16 abilities[4];
} SaveEquipment;

/* New-game defaults from PAL group 13, files 3, 31 and 4 respectively. */
typedef struct SaveMenu {
    union {
        s32 flags;
        u32 mask;
        u8 bytes[4];
    } options;
    u32 alBhedFlags;
    s32 battleCount;
    u8 pad0C[0x10];
} SaveMenu;

typedef struct SaveCommandPanel {
    u16 characterBits[6];
    u16 sharedBits[10];
} SaveCommandPanel;

typedef struct SaveParty {
    s32 gil;
    s32 seedOffset;
    u8 pad08[8];
    u8 active[3];
    u8 reserve[17];
    u16 sharedCommandBits[16]; /* IDs starting at 0x3060 */
    u16 startingItems[8];
    u8 startingCounts[8];
    s32 yojimboCompatibility;
    u8 pad60[4];
    s32 tidusOverdriveUses;
    u8 pad68[0x1C];
} SaveParty;

/* Group 13, table 8. Luck copies the summoner's value without scaling. */
typedef struct AeonGrowthRate {
    u8 divisor;
    u8 summonerTenths;
} AeonGrowthRate;

typedef struct BattlePlayerData {
    BattleText text;
    u8 flags;
    u8 apCubic;
    u8 apQuadratic;
    u8 apLinear;
    s32 apAfterLevel100;
    u8 hpMultiplier;
    u8 summonerHpPercent;
    u8 mpMultiplierTenths;
    u8 summonerMpPercent;
    AeonGrowthRate growth[7];
    u8 b2A;
    u8 b2B;
} BattlePlayerData;

/* Table 14 contains ten aeons per 30-battle rank. */
typedef struct AeonStatMinimum {
    u16 hp;
    u16 mp;
    u8 strength, defense, magic, magicDefense;
    u8 accuracy, evasion, agility;
    u8 pad0B;
} AeonStatMinimum;

typedef struct SaveCommandUse {
    u16 bits[22];
} SaveCommandUse;

/* The script table at D_0036E230 contains 139 eight-byte records. */
enum { CAPTURE_GROUP_ENTRY_COUNT = 139 };
typedef struct MonsterCaptureEntry {
    u16 monsterId;
    u16 group0; /* ATEL mode 0, values 1000..1015 */
    u16 group1; /* ATEL mode 1, values 2..14 and 100..102 */
    u16 reserved;
} MonsterCaptureEntry;

/* Bitsets use the low four ID bits as the bit index in a halfword. */
typedef struct SaveBattleHistory {
    u16 itemsGained[16]; /* D_0031D69C */
    u16 itemsSpent[16]; /* D_0031D6BC */
    u8 monsterCaptures[512]; /* DEBT(TYPE): ATEL can pass unchecked 12-bit indices. */
    u16 monstersMet[32]; /* D_0031D8DC */
    u16 monstersDefeated[32]; /* D_0031D91C */
    u16 keyItems[8];
} SaveBattleHistory;

typedef struct SaveData {
    /* 0x00 */ AtelEventLocation location;
    /* 0x10 */ union {
        u32 flags;
        u8 bytes[4];
        struct {
            unsigned lo : 25;
            unsigned b25 : 1;
            unsigned b26 : 1;
            unsigned hi : 5;
        } b;
    } control10;
    /* 0x14 */ s32 w14;
    /* 0x18 */ s32 scriptFlags[2];
    /* 0x20 */ AtelPartySnapshot partyBackup;
    /* 0x28 */ u8 effectMode;
    /* 0x29 */ u8 x29;
    /* 0x2A */ u8 restoreEvent;
    /* 0x2B */ u8 x2B;
    /* 0x2C */ s32 loveParams[8];
    /* 0x4C */ u32 loveEventBits[20];
    /* 0x9C */ u8 pad9C[0x10];
    /* 0xAC */ u8 orderAC[8];
    /* 0xB4 */ struct { u16 x, y; } itemMap;
    /* 0xB8 */ struct { u16 entry, eventId; } resume;
    /* 0xBC */ s32 playSeconds;
    /* 0xC0 */ AtelEventSnapshot snapshot;
    /* 0xD0 */ u8 xD0;
    /* 0xD1 */ u8 alternatePortrait;
    /* 0xD2 */ u8 xD2;
    /* 0xD3 */ u8 xD3;
    /* 0xD4 */ u16 areaOverride;
    /* 0xD6 */ u8 hasAreaOverride;
    /* 0xD7 */ u8 xD7;
    /* 0xD8 */ AtelMovieRequest movie;
    /* 0xE4 */ AtelBattleEndStatus battleEnd;
    /* 0xE8 */ u16 dispatchAllBattleEndSignals;
    /* 0xEA */ u16 xEA;
    /* 0xEC */ char textEC[32];
    /* 0x10C */ s32 words10C[0x38];
    /* 0x1EC */ AtelSaveVars eventVars;
    u8 pad11EC[0x3D0C - 0x11EC];
    SaveMenu menu;
    SaveCommandPanel commandPanel;
    SaveParty party;
    u8 pad3DCC[0x3ECC - 0x3DCC];
    u16 itemIds[256];
    u8 itemCounts[256];
    SaveBattleHistory history;
    SaveEquipment equipment[200]; /* 0x449C, also addressed as D_0031D96C */
    PartySlot slot[18]; /* D_0031EA9C..D_0031F504 */
    SaveCommandUse commandUse[18]; /* D_0031F504..D_0031F81C */
    SaveCharacterName names[18];
    u32 checksum;
} SaveData;

typedef struct SaveSummary {
    u32 sequence;
    u8 slot;
    u8 party[7];
    u8 pad0C[4];
    s32 seconds;
    s32 w14;
    u16 area;
    u16 checksum;
    u8 b1C;
    u8 version;
    u8 alternatePortrait;
    u8 language;
    char name[0x20];
} SaveSummary;

typedef struct SaveFile {
    SaveSummary summary;
    SaveData body;
} SaveFile;

typedef struct McTblGetDir {    /* 0x40-byte directory entry */
    u8 create[8];               /* 0x00 */
    u8 modify[8];               /* 0x08 */
    u32 size;                   /* 0x10 */
    u16 attr;                   /* 0x14 */
    u16 reserve1;               /* 0x16 */
    u32 reserve2;               /* 0x18 */
    u32 pda_apl_no;             /* 0x1C */
    char name[32];                /* 0x20 */
} McTblGetDir;


/* Table of {u16 start, u16 end, u32 pad[2]} ranges after an 8 byte header, stride 0xC. */
/* Binary tables read by MsGetExcelData. Offsets are relative to the file.
 * Each range has fixed-width records followed by its string pool. */
typedef struct ExcelRange {
    u16 firstId;
    u16 lastId;
    u16 stride;
    u16 recordBytes;
    u32 dataOffset;
} ExcelRange;

typedef struct ExcelTable {
    s16 rangeCount;
    u8 pad02[6];
    ExcelRange ranges[0];
} ExcelTable;

typedef union ExcelTextBase {
    s32 address;
    u8 *bytes;
} ExcelTextBase;

/* one movement limit of a camera area (0x20 bytes) */
typedef struct R2Limit {
    u32 type;   /* 0, 2: line (soft / hard), 1: floor, 3: ceiling, 4, 5: ground query */
    float d;
    float len;
    float k;
    float nx;
    float nz;
    float x;    /* also lower bound for types 1 and 3 */
    float z;    /* also upper bound for types 1 and 3 */
} R2Limit;

typedef union V2Vec4 { u_long128 q; float f[4]; Vec4 vec; } V2Vec4;

/* 0x130-byte area block, four of them in each MsCameraTrack at 0xC0 */
typedef struct MsCameraArea {
    s8 b00;
    s8 b01;
    u8 b02;
    u8 b03;
    u8 nlim;
    u8 b05;
    s8 b06;
    s8 b07;     /* bit flags */
    ScriptSpline *obj;
    u16 actorIds[2]; /* 0xFFFF means no actor */
    s16 targetIds[2];
    s32 targetBits[2];
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 pad_1F;
    float f20;
    float f24;
    u8 pad_28[8];
    float v30[4];
    float v40[4];
    float v50[4];
    float f60, f64;
    float f68, f6C;
    V2Vec4 v70;
    float v80[4];
    R2Limit lim[5];
} MsCameraArea;

/* 0x10-byte timed transition (func_001A9550 / func_001A96A8) */
typedef struct R2Fade {
    s16 mode;
    u8 pad2[2];
    s16 h4;
    s16 t0, t1, t2;
    s16 total;
    s16 time;
} R2Fade;

typedef struct {
    u8 mode;
    u8 rnd;
    u16 amp;
    s16 timer;
    s16 total;
    float prev;
    float fC;
    float pos;
    float vel;
    float acc;
    float f1C;
    u8 steps;
    u8 decay;
    s16 h22;
} MsShakeParam;

typedef struct MsCameraTrack { /* 0x620 bytes per camera endpoint */
    s8 endpoint;
    s8 b1;
    s8 b2;
    s8 b3;
    s8 b4, b5;
    u8 pad6[2];
    float f8;
    float fC;
    float v10[4];
    float v20[4];
    float v30[3];
    u8 pad3C[4];
    float v40[4];
    float v50[4];
    float v60[3];
    float f6C;
    float v70[4];
    float v80[3];
    float *origin;
    float v90[3];
    u8 pad9C[4];
    float shakePhase[3];
    u8 padAC[4];
    float shakeStep[3];
    u8 padBC[4];
    MsCameraArea area[4];
    R2Fade fade[3];
    MsShakeParam e5B0[3];
    u8 pad61C[0x620 - 0x61C];
} MsCameraTrack;

/* Each status effect table ends with an all-zero record. */
typedef struct BattleStatusEffect {
    u8 effectId; /* 0xFF skips slot assignment */
    u8 alternateId;
    u8 slot;
    u8 flags;
} BattleStatusEffect;

typedef struct SummonEffect {
    u16 magicEffect;
    u8 lowerMusic;
    u8 pad03;
} SummonEffect;

typedef struct SummonEffects {
    SummonEffect first;
    SummonEffect repeat;
    SummonEffect dismiss;
    SummonEffect death;
} SummonEffects;

/* The summon lookup uses the timed-status symbol plus actorId * 16.
 * IDs 8..17 begin at 0x31FAD0, after both terminated status tables. */
typedef struct BattleEffectTables {
    BattleStatusEffect timed[BTL_TIMED_COUNT + 1];
    BattleStatusEffect permanent[16 + 1]; /* also exported as D_0031FA88 */
    u8 pad7C[4];
    SummonEffects summons[10];
} BattleEffectTables;

typedef struct BattleDamagePercent {
    u8 physicalBoost;
    u8 magicBoost;
    u8 physicalReduction;
    u8 magicReduction;
} BattleDamagePercent;

/* MsGetEffID packs the low 12 bits of the serial into the high halfword. */
typedef struct BattleEffectKey {
    u8 actorId;
    u8 kind;
    u16 serial;
} BattleEffectKey;

typedef union BattleEffectWord {
    BattleEffectKey key;
    u32 value;
} BattleEffectWord;

/* PAL group 13, table 11. Row zero corresponds to agility 1. */
typedef struct BattleCtbEntry {
    u8 baseCount;
    u8 initialVariance;
} BattleCtbEntry;

/* Tables 25 and 26. The kind selects gil, item, equipment or key item. */
typedef struct FieldReward {
    u8 kind;
    u8 quantity;
    u16 id;
} FieldReward;

typedef struct FieldEquipment {
    u8 flags;
    u8 owner;
    u8 kind;
    u8 pad03;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 slots;
    u16 abilities[4];
} FieldEquipment;

/* Table 27 stores one pair of names for each of the seven weapon owners. */
typedef struct WeaponNameEntry {
    BattleTextOffset primary[7];
    BattleTextOffset alternate[7];
    u16 nameId[7];
    u16 pad46;
} WeaponNameEntry;

/* Table 32 is indexed by the larger item ID, then the smaller one. */
typedef struct MixCommandRow {
    u16 commandIds[112];
} MixCommandRow;

typedef struct MsAtelRegistry {
    s32 count;
    void *actorWork;
    s32 actorBytes;
    void *localWork;
    s32 localBytes;
    ScrBlobQ *scripts[8];
    s32 scriptFlags[8];
} MsAtelRegistry;


typedef struct MsCameraSlot {
    int id;
    s8 disabled;
    s8 b5;
    s8 priorityOffset;
    u8 pad7;
} MsCameraSlot;

typedef struct MsCameraState {
    V2Vec4 up;
    float v10[4];
    float v20[4];
    MsCameraTrack rec[2]; /* 0x30; area[j].b07 of rec[1] was e650[j].fC7 */
    MsCameraSlot slot[4];
    u8 padC90;
    s8 bC91;
    s8 fC92;
    s8 bC93;
    s8 bC94;
    u8 padC95[3];
    float fC98;
    float fC9C;
    float fCA0;
    float screenDepth;
    float fCA8;
    float fCAC;
    int wCB0;
    int wCB4;
    int wCB8[2];
    struct MsCameraSlotParams { float f0, f4, screenDepth; u8 padC[4]; int w10; int w14[2]; float f1C, f20; u8 pad24[0xC]; } slotParams[4];
    R2Fade fadeD80[2];
} MsCameraState;


typedef struct Sub1C { u8 pad0[0x1C]; u32 f1C; } Sub1C;


typedef struct MsScreen {
    float f00, f04, f08, f0C;
    float f10, f14, f18, f1C;
    float f20, f24, f28;
    u8 pad2C[4];
    float shakeOffset[2];
    float f38, f3C;
    float current[2][4];
    float offset[2][4];
    float base[2][4];
    float target[2][4];
    u8 fC0, fC1;
    u8 fC2[2];
    s32 wC4;
    u8 padC8[8];
    s32 fD0, fD4, fD8;
    R2Fade fade[2][4];
    float shakePhase[2];
    float shakeStep[2];
    MsShakeParam shake[2];
    u8 pad1B4[0x1C0 - 0x1B4];
} MsScreen; /* 0x1C0 bytes, three entries before ms_screen_now */



/* ======== types from the 0x1D1DF8-0x1F9938 battle actor helpers and event-script opcodes (w5) ======== */

/* Chunks c_1D1DF8..c_1F9938 (0x1D1DF8-0x1F9938): battle/field actor helpers (BtlChr accessors)
   and the event-script opcode handlers (they fetch their argument via AtelPopStackInteger). */

typedef struct GsEnt8 { /* 8-byte entry: id/sub pair */
    u8 id;
    u8 sub;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5[3];
} GsEnt8;

typedef struct MsSceneHeader {
    int w0;
    int scriptOffset;
    int requestOffset;
    int flagsOffset;
    int dataOffset;
    int messageOffset;
    int transferOffset;
    int alternateMessageOffset;
} MsSceneHeader;

typedef struct BattleSceneConfig {
    s8 flags;
    s8 b1;
    s8 soundBank;
    s8 mode;
    u8 pad4[8];
    u16 monsterIds[8];
} BattleSceneConfig;

typedef struct BattleSceneBank { /* 32-byte record, copied as a whole by func_001AF990 */
    s8 actorCount;
    u8 pad1;
    u16 bufferSize;
    void *handle;
    ScrBlobQ *script;
    u8 *data;
    MsAtelRequestTable *requests;
    BattleTextOffset *messages;
    u8 *transferData;
    BattleSceneConfig *scene;
} BattleSceneBank;

typedef struct GsTbl { s32 w0; s32 off4; s32 off8; } GsTbl;

typedef struct BattleFieldEntry {
    s16 id;
    s16 encounterOffset;
    s16 memberBase;
    u8 name[8];
} BattleFieldEntry;

enum {
    BTL_MSG_COMMAND = 1,
    BTL_MSG_PREEMPTIVE = 2,
    BTL_MSG_AMBUSH = 3,
    BTL_MSG_STOLEN_ITEM = 4,
    BTL_MSG_CAPTURE = 5,
    BTL_MSG_LEARN_COMMAND = 6,
    BTL_MSG_LEARN_MODE = 7,
    BTL_MSG_STOLEN_GIL = 8,
    BTL_MESSAGE_CAPACITY = 4
};

typedef struct BattleMessage {
    u8 op;
    u8 skipBelow;
    u8 duration;
    u8 pad3;
    s32 arg0;
    s32 arg1;
} BattleMessage;

typedef struct BattleMessageQueue {
    s32 drawResult;
    BattleMessage entries[BTL_MESSAGE_CAPACITY];
    u8 count;
    u8 head;
    s8 remaining;
    s8 skipBelow; /* Accept a new button press when remaining drops below this value. */
} BattleMessageQueue;

typedef struct CtbListEntry {
    s8 id; /* -1 for an empty slot */
    u8 pad1;
    u16 value;
} CtbListEntry;

/* Each field stores variable-length groups back to back with no alignment. */
typedef struct BattleEncounterMember {
    u8 sceneId;
    u8 weights; /* default in the low nibble, current in the high nibble */
} BattleEncounterMember;

typedef struct BattleEncounterGroup {
    u8 memberCount;
    u8 idLow, idHigh;
    u8 rate;
    u8 totalWeight;
    BattleEncounterMember members[0];
} BattleEncounterGroup;

typedef struct BattleEncounterTable {
    u8 pad0;
    u8 groupCount;
    BattleEncounterGroup groups[0]; /* Only the first group has a fixed offset. */
} BattleEncounterTable;

/* Queue insertion rejects duplicates and stops at 31 character IDs. */
enum { BATTLE_STONE_CAPACITY = 31, BATTLE_STONE_CONCURRENT = 3 };

typedef union BattleEffectState {
    struct {
        s8 actorId;
        u8 effectId;
        s8 stoneEnabled;
        s8 stoneCount;
        s8 stoneActive;
        s8 stoneMoves;
        u8 randomTargetCount;
        s8 f213F;
    } bytes;
    u64 packed;
} BattleEffectState;

/* Command dispatch waits for both queued stone effects and stone motions. */
#define BATTLE_STONE_BUSY_MASK ((0xFFULL << 24) | (0xFFULL << 40))

typedef union BattleEndState {
    struct {
        u8 fadeFrames;
        u8 result;
        u8 fanfare;
        u8 waitForEffects;
        u8 gameOver;
        u8 checkPartyPosition;
        s8 partyMoving;
        u8 f2127;
    } bytes;
    u64 packed;
} BattleEndState;

/* Either end music path requires an extra transition. */
#define BATTLE_END_MUSIC_MASK ((0xFFULL << 16) | (0xFFULL << 32))

/* The summon window reports ten entries but fills 31 slots, overlapping
 * the start of the character list. Only one window is built at a time. */
typedef struct BattleSelectionLists {
    union {
        u16 summons[31];
        struct { u16 pad[10]; u16 characters[31]; } party;
    } shared;
    u16 active[31];
    u16 selectable[31];
    u16 inactive[31];
    u16 command;
    u16 monsters[8];
} BattleSelectionLists;

/* MsGetSaveWeaponList filters the equipment table. MsSetItemWindow
 * splits battle items between the Item and Use commands (windows 6 and 17). */
typedef struct BattleInventoryLists {
    u16 equipment[200];
    u16 items[112];
    u16 useItems[112];
} BattleInventoryLists;

/* Game/system work area at D_003172F0 (0x2148 bytes).
   DEBT(NAME): was "SysCfg" (w4) and "GameState" (w5) for the same global; merged. Member names are offset
   placeholders. Many small globals between 0x3172F0 and 0x319438 (D_00317304, D_0031731C, ...) alias members of it. */
typedef struct GameState {
    u8 pad0[0x10];
    s8 battlePhase;
    u8 pad11[0x1];
    s8 f12;
    s8 battleResult;
    s8 f14;
    s8 f15;
    s8 f16;
    u8 f17;
    s8 f18;
    u8 f19;
    u8 pad1A[2];
    s32 f1C;
    s32 f20;
    u8 pad24[0x1];
    s8 f25;
    u8 pad26;
    s8 f27;
    s8 f28;
    s8 f29;
    s8 f2A;
    s8 forceCtbOne;
    u8 f2C;
    u8 f2D;
    s8 f2E;
    u8 pad2F;
    s8 f30;
    u8 pad31;
    s8 forceEffectZero;
    s8 f33;
    u8 pad34[0x35 - 0x34];
    s8 f35;
    s8 f36, f37, f38, f39;
    s8 forceHit;
    s8 f3B; /* debug print switch (func_001ED990) */
    s8 f3C;
    u8 pad3D;
    s8 forceDamage1, forceDamage10000, forceDamage100000;
    s8 forceRareDrop, multiplyAP100, multiplyGil100;
    s8 f44;
    u8 pad45[3];
    s8 f48;
    u8 f49;
    s8 f4A;
    u8 pad4B;
    s8 f4C;
    s8 forcePartyHpOne, forceMonsterHpOne;
    s8 f4F;
    s8 loadExtraEquipment;
    u8 pad51;
    s8 f52;
    u8 f53;
    s8 f54;
    s8 debugEffectScript;
    u8 pad56;
    s8 f57;
    s8 f58;
    u8 f59;
    u8 f5A;
    s8 f5B;
    void *p5C; /* memory handles of the resident tables loaded by func_001AF648 */
    void *p60;
    void *p64;
    ExcelTable *playerTable;
    void *p6C;
    void *p70;
    ExcelTable *autoAbilityTable;
    ExcelTable *aeonMinimumTable;
    void *p7C;
    void *p80;
    void *p84;
    void *p88;
    struct Oef2Hdr *battleEffect;
    ExcelTable *p90;
    ExcelTable *p94;
    u16 h98;
    u16 h9A;
    u8 pad9C[0x2];
    u16 h9E;
    u16 hA0;
    u16 hA2; /* sizes of the resident tables (MsBattleInit) */
    u16 hA4;
    u16 hA6;
    u16 hA8;
    u16 hAA;
    u8 padAC[0x2];
    u16 hAE;
    u16 hB0;
    u8 padB2[0xB4 - 0xB2];
    BattleSceneBank sceneBanks[2]; /* 0xB4..0xF3, bank indices checked in func_001B1C70 */
    GsTbl *pF4;
    BattleFieldEntry *pF8;
    u8 *encounterData;
    s16 h100;
    s16 h102;
    u8 f104;
    s8 f105;
    u8 encounterRate;
    u8 f107;
    float encounterRemainder;
    float encounterDistance;
    float f110;
    float f114;
    float f118;
    float f11C;
    BattleFieldEntry *currentField;
    BattleEncounterTable *encounterTable;
    BattleEncounterGroup *currentEncounter;
    BattleEncounterMember *currentMember;
    CtbListEntry turnOrder[32]; /* 0x130, returned by MsGetCTBlist */
    GsEnt8 ent8[62];
    BattleCommandQueue commandQueue;
    float f1514;
    float f1518;
    s8 f151C, f151D;
    u8 selectedFormation; /* one-based */
    u8 pad151F;
    BattleCommand previewCommand;
    BattleCommand mimicCommand;
    u8 pad15B0[0x10];
    s32 commandGil;
    s32 mimicGil;
    struct SysEnt { void *handle; s32 w4; u8 pad8[2]; u8 fA; u8 padB; } ent[32]; /* DEBT(TYPE): count guessed */
    u8 pad1748[8];
    u8 f1750;
    u8 f1751;
    u8 f1752;
    u8 f1753;
    s32 f1754;
    u8 f1758;
    u8 f1759;
    u8 f175A;
    u8 pendingOverdriveUnlocks;
    s32 w175C[128];
    s32 f195C[8];
    s32 f197C;
    s32 f1980;
    s16 f1984;
    s16 h1986;
    s8 f1988; /* scene indices set by MsBattleLabelExe */
    s8 f1989;
    char encounterName[0x1998 - 0x198A];
    BattleSelectionLists selection;
    u8 pad1AB6[0x1C56 - 0x1AB6];
    BattleInventoryLists inventory;
    u8 pad1FA6[0x1FC5 - 0x1FA6];
    u8 activeParty[7];
    u8 savedParty[7];
    u8 reserves[17];
    u8 savedReserves[17];
    u8 pad1FF5[3];
    s32 f1FF8;
    s32 f1FFC;
    s32 f2000;
    s32 f2004;
    s32 effectTitle;
    s32 f200C;
    s32 f2010;
    u32 w2014;
    s32 f2018;
    s32 f201C;
    s32 f2020;
    s32 pendingSystemMessage;
    s32 f2028;
    s32 f202C;
    s32 f2030;
    u32 padButtons;
    u32 previousPadButtons;
    s32 stoneStartedMask;
    BattleMessageQueue messages;
    u16 h2078;
    u16 limitCommand;
    u16 endMusic;
    u16 gameOverEffect;
    s32 stoneQueue[BATTLE_STONE_CAPACITY];
    s8 f20FC;
    s8 f20FD;
    s8 f20FE;
    s8 f20FF;
    s8 f2100;
    s8 f2101;
    s8 f2102;
    s8 f2103;
    s8 f2104;
    s8 f2105;
    s8 f2106;
    s8 f2107;
    s8 f2108;
    s8 f2109;
    s8 f210A;
    s8 f210B; /* set by func_001B0528 when monsters were registered */
    s8 firstAttackMode; /* passed to MsSetFirstCTB */
    s8 f210D;
    s8 f210E;
    u8 f210F;
    u8 f2110;
    u8 f2111;
    s8 f2112, f2113;
    s8 f2114;
    u8 f2115;
    s8 hasPreviewCommand;
    s8 f2117;
    s8 f2118;
    s8 f2119;
    s8 f211A;
    u8 defeatedMonsters;
    u8 phaseDelay, endDelay;
    u8 musicFadeFrames;
    s8 gameOverPhase;
    BattleEndState ending;
    s8 savedKeepFps;
    u8 pad2129;
    s8 f212A;
    s8 f212B;
    s8 f212C;
    s8 f212D;
    s8 f212E;
    s8 f212F;
    s8 f2130;
    s8 f2131;
    s8 f2132;
    s8 f2133;
    s8 musicLowered;
    s8 suppressInputCue;
    s8 f2136;
    s8 effectFadeStep;
    BattleEffectState effects;
    s8 f2140;
    s8 f2141, f2142;
    s8 f2143;
    s8 f2144;
    u8 doublecastActions;
    u8 pendingCameraRequest;
    u8 f2147;
} GameState;

typedef struct BattleRewards {
    s8 present[18];
    s8 flags12[18];
    s8 participated[18];
    u8 pad36[2];
    s32 currentAP[18];
    s32 nextAP[18];
    s32 valueC8;
    s32 gil;
    s8 itemCount;
    s8 hasKeyItem;
    s8 equipmentCount;
    u8 padD3;
    u16 itemIds[8];
    u8 quantities[8];
    u16 keyItemId;
    u16 equipmentIds[8]; /* Category 7 for battle, 11 for field messages. */
    SaveEquipment equipment[8];
    u8 pad1AE[2];
} BattleRewards;

typedef struct W5OffTbl { u16 count; u16 off[1]; } W5OffTbl;

/* Sphere Grid bonuses accumulated from activated nodes. */
typedef struct SphereGridBonuses {
    s32 hpUnits; /* 50 HP each */
    s32 mpUnits; /* 5 MP each */
    u8 stats[8];
    u16 commandBits[6];
} SphereGridBonuses;


typedef struct W5Msg { u8 pad0[4]; s16 h4; s16 h6; } W5Msg;

/* ======== types from the 0x1F9xxx-0x2237B0 GS packet builders, text and UI (w6) ======== */

/* One GIF A+D entry: GS register data followed by the register address. */
typedef struct {
    u64 data;
    u64 reg;
} GsAdPacket;

typedef struct {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} SgGifTag;

typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} SgFrameBits;

typedef struct {
    unsigned long ZBP : 9;
    unsigned long pad09 : 15;
    unsigned long PSM : 4;
    unsigned long pad28 : 4;
    unsigned long ZMSK : 1;
    unsigned long pad33 : 31;
} SgZbufBits;

typedef struct {
    unsigned long OFX : 16;
    unsigned long pad16 : 16;
    unsigned long OFY : 16;
    unsigned long pad48 : 16;
} SgXyoffsetBits;

typedef struct {
    unsigned long SCAX0 : 11;
    unsigned long pad11 : 5;
    unsigned long SCAX1 : 11;
    unsigned long pad27 : 5;
    unsigned long SCAY0 : 11;
    unsigned long pad43 : 5;
    unsigned long SCAY1 : 11;
    unsigned long pad59 : 5;
} SgScissorBits;

typedef struct GsVideoMode {
    s16 interlace;
    s16 omode;
    s16 ffmode;
    s16 version;
    s32 vimode;
    s32 vblank_id;
} GsVideoMode;

typedef union GsGParam {
    GsVideoMode fields;
    u64 packed[2];
} GsGParam;

typedef struct SgSmode2 {
    u8 bytes[8];
} SgSmode2;

/* DISPFB and FRAME share the nine-bit base address, but not the width field. */
typedef struct SgDispEnv {
    u64 pmode;
    union { u64 value; SgSmode2 raw; } smode2;
    union {
        u64 value;
        u32 words[2];
        struct {
            u64 FBP : 9;
            u64 FBW : 6;
            u64 PSM : 5;
            u64 pad : 44;
        } bits;
    } dispfb;
    u64 display;
    u64 bgcolor;
} SgDispEnv;

/* Eight GIF A+D writes initialized by func_002D9EA8 or func_002DB460. */
typedef struct SgDrawBits {
    SgFrameBits frame;
    u64 frameReg;
    SgZbufBits zbuf;
    u64 zbufReg;
    SgXyoffsetBits xyoffset;
    u64 xyoffsetReg;
    SgScissorBits scissor;
    u64 scissorReg;
    GsAdPacket prmodecont;
    GsAdPacket colclamp;
    GsAdPacket dthe;
    GsAdPacket test;
} SgDrawBits;

typedef struct SgDrawPackets {
    GsAdPacket frame;
    GsAdPacket zbuf;
    GsAdPacket xyoffset;
    GsAdPacket scissor;
    GsAdPacket prmodecont;
    GsAdPacket colclamp;
    GsAdPacket dthe;
    GsAdPacket test;
} SgDrawPackets;

typedef union SgDrawEnv {
    SgDrawBits bits;
    SgDrawPackets ad;
} SgDrawEnv;

/* The game uses both GS contexts. OP and Sphere Grid copy context 1 only. */
typedef struct SgDBuffDc {
    SgDispEnv disp[2];
    struct {
        SgGifTag tag;
        SgDrawEnv draw[2];
        u64 clear[12];
    } page[2];
} SgDBuffDc;

/* Position of the first drawing context relative to the start of the buffer. */
#define SG_DRAW_OFFSET(i) (offsetof(SgDBuffDc, page[0].draw) + (i) * sizeof(((SgDBuffDc *)0)->page[0]))

typedef struct SgDBuff {
    SgDispEnv disp[2];
    struct {
        SgGifTag tag;
        SgDrawEnv draw;
        u64 clear[12];
    } page[2];
} SgDBuff;

/* Four-word GS/GIF-style quad (vertex coordinates etc.). */
typedef struct {
    s32 w[4];
} Quad32;

typedef struct UiRgba {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UiRgba;

struct MenuSlot;
typedef s32 (*WindowHandler)(struct MenuSlot *window);

/* D_00323710 has eleven window styles followed by two empty rows. */
typedef struct WindowCallbacks {
    WindowHandler init;
    WindowHandler opening;
    WindowHandler onOpen;
    WindowHandler closing;
    WindowHandler onClose;
    WindowHandler draw;
} WindowCallbacks;

/* TOSetExeWindowArea selects one of two banks of eight windows.
 * Rectangles store left, top, right and bottom in screen coordinates. */
typedef struct MenuSlot {
    s16 active;
    s16 id;
    s16 style;
    s16 progress; /* 0..4096 for the horizontal reveal */
    s16 state;
    u8 pad0A[2];
    s16 timer;
    s16 duration;
    s16 width;
    u8 pad12[2];
    s16 height;
    s16 start[4];
    s16 target[4];
    s16 stepX;
    s16 stepY;
    u8 pad2A[4];
    s16 cur[4];
    UiRgba color;
    u8 pad3A[6];
    WindowHandler init;
    WindowHandler opening;
    WindowHandler onOpen;
    WindowHandler closing;
    WindowHandler onClose;
    WindowHandler update;
    WindowHandler draw;
} MenuSlot;

/* Each shape consists of a count and consecutive texture regions.
 * The three banks contain 85, 110 and 25 shapes respectively. */
typedef struct MenuShapePart {
    u8 u, v;
    s8 dx, dy;
    u16 w, h;
    u16 flipX, flipY;
} MenuShapePart;

typedef struct MenuShape {
    u32 count;
    MenuShapePart parts[0];
} MenuShape;

/* Byte offsets relative to the beginning of this bank. */
typedef struct MenuShapeBank {
    u32 count;
    u32 offset[0];
} MenuShapeBank;

/* Handles in a menu bank are byte offsets from the start of the bank. */
typedef struct MenuSceneBank {
    s32 parameterBuckets[16];
    s32 sceneBuckets[16];
    s32 commandTable;
    u8 pad84[0xC];
    s32 layers[16];
} MenuSceneBank;

typedef struct MenuScene {
    u32 nameOffset;
    u32 groupAndFlags; /* Low 30 bits locate the track group, bit 31 enables playback, bit 30 marks it unfinished. */
    s16 x;
    s16 y;
} MenuScene;

typedef struct MenuParameter {
    u32 nameAndCount; /* Low 24 bits locate the name, high byte counts the values. */
    u32 values[0];
} MenuParameter;

#define MENU_SCENE(base, off) ((MenuScene *)((u8 *)(base) + (off)))

typedef struct U3Rect {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} U3Rect;
typedef struct V4Rgba4 {
    u8 c[4];
} V4Rgba4;

/* Font packet state also saved in the current and previous page slots. */
typedef struct TextItem {
    V4Rgba4 col;
    U3Rect box;
    u8 pad0C[6];
    u8 f12;
    u8 f13;
} TextItem;

/* CTB window rows move horizontally and vertically in four-frame steps. */
typedef struct CtbWindowEntry {
    s8 active, id;
    u8 pad2[2];
    s32 displayedCtb, targetCtb;
    s8 targetRow, previousRow;
    u8 flags;
    s8 frame;
    s16 x, y;
    int (*step)(struct CtbWindowEntry *entry);
} CtbWindowEntry;

typedef struct CtbSlideSteps {
    s8 dx[4];
} CtbSlideSteps;


/* ======== types from the 0x2237B0-0x24CC70 UI/menu state handlers (w7) ======== */

/* Area 0x2237B0-0x24CC70: UI/menu state-handler callbacks (Task/FlagRec objects), pad-flag toggles,
   party-slot accessors (PartySlot) and GS packet helpers. No source-file name string found. */

/* Vertical bounds used by the animated menu scissor. */
typedef struct MenuClipBounds {
    u8 pad00[0x14];
    s32 y;
    u8 pad18[4];
    s32 height;
} MenuClipBounds;

struct Task;
typedef int (*MenuSelectionCheck)(struct Task *window, int index, int action);
typedef void (*MenuWindowCallback)(struct Task *window);
typedef int (*MenuWindowCloseCheck)(struct Task *window);

typedef struct MenuChoice {
    u8 *label;
    u8 *help;
    s32 width;
} MenuChoice;

typedef union MenuChoiceWord {
    u8 *text;
    s32 width;
} MenuChoiceWord;

enum {
    MENU_CHOICE_STRIDE = sizeof(MenuChoice) / sizeof(MenuChoiceWord),
    MENU_CHOICE_HELP = offsetof(MenuChoice, help) / sizeof(MenuChoiceWord),
    MENU_CHOICE_WIDTH = offsetof(MenuChoice, width) / sizeof(MenuChoiceWord)
};

/* Window-specific storage is cleared as sixteen words on allocation. */
typedef union MenuWindowData {
    struct { s32 words[16]; } raw;
    struct {
        s32 mode;
        s32 color;
        struct Task *background;
        struct Task *panel;
    } status;
    struct {
        s32 player;
        s32 active;
    } learn;
    struct {
        s32 kind;
        s32 sub;
        s32 page;
        s32 mode;
        s32 width;
    } page;
    struct {
        s32 positions[15]; /* columns followed by the scroll row for each selection */
        s32 count;
    } grid;
    struct {
        u8 *first;
        u8 *second;
        s32 offsetY;
        s32 reserved[11];
        s32 waitForInput;
        s32 style;
    } prompt;
    struct {
        union {
            MenuChoice records[4];
            MenuChoiceWord words[4 * MENU_CHOICE_STRIDE];
        } choices;
        s32 reserved[2];
        s32 cursorOffset;
        s32 hidePlate;
    } list;
    struct {
        struct Task *source;
        s32 item;
        s32 price;
        s32 owned;
        s32 gil;
        s32 inventoryIndex;
    } shop;
    struct {
        s32 color[3];
        s32 alpha;
        s32 alphaStep;
    } map;
} MenuWindowData;

/* Event/task (UI element) record handled by the 0x22xxxx-0x24xxxx state-handler callbacks.
   DEBT(TYPE): only the members touched so far are known; names are offsets until meaning is clear. */
typedef struct Task {
    /* 0x00 */ s32 x00;
    /* 0x04 */ s32 x04;
    /* 0x08 */ MenuWindowCallback onRegister;
    /* 0x0C */ MenuWindowCallback update;
    /* 0x10 */ MenuWindowCallback draw;
    /* 0x14 */ MenuWindowCloseCheck canClose;
    /* 0x18 */ MenuWindowCallback close;
    /* 0x1C */ union {
        s32 step; /* controller state for a full menu */
        MenuSelectionCheck check; /* selection filter for a list window */
    } control;
    /* 0x20 */ s32 x20;
    /* 0x24 */ u8 *message;
    /* 0x28 */ s32 state;
    /* 0x2C */ s16 results[2];
    /* 0x30 */ s16 itemCount;
    /* 0x32 */ s16 firstRow;
    /* 0x34 */ s16 targetRow;
    /* 0x36 */ u8 group;
    /* 0x37 */ u8 playSound;
    /* 0x38 */ s16 transitionStep;
    /* 0x3A */ u16 extent; /* visible rows or total label width for horizontal choices */
    /* 0x3C */ u16 choiceSpacing;
    /* 0x3E */ u8 layer;
    /* 0x3F */ u8 owner;
    /* 0x40 */ u8 active;
    /* 0x41 */ u8 closeRequested;
    /* 0x42 */ u8 requiredSelections;
    /* 0x43 */ u8 b43;
    /* 0x44 */ u8 b44;
    /* 0x45 */ s8 selectionStep; /* negative on cancellation */
    /* 0x46 */ s16 transition;
    /* 0x48 */ s16 selection;
    /* 0x4A */ s16 x;
    /* 0x4C */ s16 y;
    /* 0x4E */ s16 width;
    /* 0x50 */ s16 x50;
    /* 0x52 */ s16 openRatio;
    /* 0x54 */ s16 openStep;
    /* 0x56 */ u16 statMask;
    /* 0x58 */ MenuWindowData data;
} Task;

#define MENU_PAGE(window) (&(window)->data.page)
#define MENU_GRID(window) (&(window)->data.grid)
#define MENU_SHOP(window) (&(window)->data.shop)
#define MENU_MAP(window) (&(window)->data.map)
#define MENU_RAW(window) (&(window)->data.raw)

/* DEBT(TYPE): record whose word at 0x08 is a flag (func_00235230/func_002351F8); probably the same family as Task */
/* Eleven configuration records at 0x325D60, spaced 0x30 bytes apart. */
typedef struct MenuConfigItem {
    s32 x00;
    s32 count;
    s32 selection;
    s32 enabled;
    void (*initialize)(struct MenuConfigItem *);
    void (*apply)(struct MenuConfigItem *);
    u16 title;
    u16 pad1A;
    struct {
        u16 msg;
        u16 pad;
    } options[2];
    u8 unknown24[0xC];
} MenuConfigItem;

typedef struct FlagRec {
    s16 rect[4]; /* x, y, width, height */
    s32 x08; /* plate color 1 */
    s32 x0C; /* plate color 2 */
    s32 x10;
    s32 x14;
} FlagRec;

/* 4-byte table entry (DEBT(NAME): name guessed) */
typedef struct SysEntry { u16 h0; u8 b2; u8 b3; } SysEntry;

/* The live and saved timer records each span 0x38 bytes. */
typedef struct SgTimer {
    s32 counters[14];
} SgTimer;


typedef struct MenuCommandEntry {
    u8 group;  /* character or Sphere Grid category, 0xFF terminates the table */
    u8 subgroup;
    u16 id;
} MenuCommandEntry;

/* PAL group 13, tables 19 and 20. Player commands and items extend this record. */
typedef struct BattleActionData {
    /* 0x00 */ BattleTextPair name;
    /* 0x08 */ BattleTextPair help;
    /* 0x10 */ u16 magicEffect[2];
    /* 0x14 */ u8 icon;
    /* 0x15 */ u8 motionType;
    /* 0x16 */ u8 menuFlags;
    /* 0x17 */ u8 submenu;
    /* 0x18 */ u8 commandGroup;
    /* 0x19 */ u8 commandOwner;
    /* 0x1A */ u16 targeting;
    /* 0x1C */ u32 flags;
    /* 0x20 */ u16 flags20;
    /* 0x22 */ u8 menuTargetFlags;
    /* 0x23 */ u8 damageFlags;
    /* 0x24 */ u8 b24;
    /* 0x25 */ u8 mpCost;
    /* 0x26 */ u8 overdriveCost;
    /* 0x27 */ u8 b27;
    /* 0x28 */ u8 damageFormula;
    /* 0x29 */ u8 accuracy;
    /* 0x2A */ u8 power;
    /* 0x2B */ u8 b2B;
    /* 0x2C */ u8 b2C;
    /* 0x2D */ u8 b2D;
    /* 0x2E */ BattleStatusRates status;
    /* 0x54 */ u16 statusMask;
    /* 0x56 */ u16 statMask;
    /* 0x58 */ u8 b58;
    /* 0x59 */ u8 statIncrement;
    /* 0x5A */ u8 b5A;
    /* 0x5B */ u8 pad5B;
} BattleActionData;

typedef struct PlayerCommandData {
    BattleActionData action;
    u8 commandOrder;
    u8 pad5D[3];
} PlayerCommandData;

typedef struct BattleItemData {
    BattleActionData action;
    u8 pad5C;
    u8 sphereIndex;
    u8 pad5E[2];
} BattleItemData;

typedef struct KeyItemData {
    BattleTextPair name;
    BattleTextPair help;
    u8 category;
    u8 pad11;
    u8 icon;
    u8 menuOrder;
} KeyItemData;


/* ======== types from the 0x24DCD0-0x276C38 (w8) ======== */

/* The sentinel holds the count and frame in place of the callback context. */
typedef void (*ListCallback)(void *context, int index, int frame);
typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    ListCallback callback;
    union {
        void *context;
        struct {
            u16 count;
            u16 frame;
        } head;
    } u;
} ListNode;

/* Macro type 0 stores text. Numeric types carry a value or lookup key. */
typedef union {
    s32 number;
    void *text;
} MenuMacroValue __attribute__((transparent_union));

/* A row draws either a localized label or a battle command. */
typedef union {
    int commandId;
    u8 *text;
} AbmRowLabel __attribute__((transparent_union));

/* Slot 8 uses the low halfword of arg for the item ID. */
typedef struct AbmMenuEntry {
    AbmRowLabel label;
    u8 disabled;
    u8 pad5[3];
    union {
        u32 word;
        u16 itemId;
    } arg;
} AbmMenuEntry;

struct AbmMenuWindow;
typedef void (*AbmMenuDrawFn)(struct AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int x, int y);
typedef void (*AbmMenuHelpFn)(struct AbmMenuWindow *menu, AbmMenuEntry *entry, int index);
typedef void (*AbmMenuReqFn)(struct AbmMenuWindow *menu, AbmMenuEntry *entry, int index, int confirmed);

typedef struct AbmMenuRect {
    s16 x, y;
    s16 width, height;
} AbmMenuRect;

enum {
    ABM_MENU_COUNT = 12,
    ABM_MENU_CAPACITY = 64
};

enum {
    ABM_SCROLL_IDLE,
    ABM_SCROLL_ROW_UP,
    ABM_SCROLL_ROW_DOWN,
    ABM_SCROLL_PAGE_UP,
    ABM_SCROLL_PAGE_DOWN
};

enum {
    ABM_MENU_ALLOW_CANCEL = 2,
    ABM_MENU_CANCEL_SELECT_SECOND = 4,
    ABM_MENU_SILENT_CONFIRM = 8
};

typedef struct AbmMenuWindow {
    AbmMenuRect start;
    AbmMenuRect bounds;
    u16 startColumns;
    u16 startRows;
    u16 columns;
    u16 rows;
    s16 selection;
    s16 topRow;
    s16 previousTopRow;
    s16 entryCount;
    u16 inset;
    u8 itemsPerRow;
    u8 visible;
    u8 inputFlags;
    u8 showCursor;
    u8 scrollMode;
    u8 scrollProgress;
    u8 showScrollbar;
    u8 collapseFrame;
    AbmMenuRect target;
    u8 resizeFrame;
    u8 pad33;
    void (*update)(struct AbmMenuWindow *menu);
    AbmMenuDrawFn drawEntry;
    AbmMenuHelpFn drawHelp;
    AbmMenuEntry entries[ABM_MENU_CAPACITY];
} AbmMenuWindow;

/* The input request follows the twelve windows in the same allocation. */
typedef struct AbmMenuState {
    AbmMenuWindow windows[ABM_MENU_COUNT];
    s16 activeSlot;
    s16 pad2702;
    AbmMenuReqFn onChoice;
} AbmMenuState;

/* DEBT(NAME): guess, object with a state word at 0x28 and a flag byte at 0x45 (pointed to by D_0069BE40.. globals) */
typedef struct StateObj {
    u8 pad0[0x28];
    int state;
    u8 pad2C[0x45 - 0x2C];
    u8 flag;
} StateObj;

/* DEBT(NAME): guess, big global work area (lpamng), only the touched members are described */
enum {
    ABM_MAX_LINKS = 5,
    ABM_LINK_VISITING = 1,
    ABM_LINK_BLOCKED = 2,
    ABM_LINK_REACHABLE = 4,
    ABM_LINK_PENDING = 8,
    ABM_COST_PER_LEVEL = 4
};

typedef struct AbmMarker {
    s16 x;
    s16 y;
    s16 z;
    u16 sizeIndex;
    u8 pad08[8];
} AbmMarker;

/* Strip builders copy each pair into the XY lanes of a separate VU vector. */
typedef union AbmLinkSample {
    struct {
        float x, y;
        float rightX, rightY;
        float leftX, leftY;
    } point;
    u64 pairs[3];
} AbmLinkSample;

typedef struct WorkEnt2 {
    u16 nodeA;
    u16 nodeB;
    u16 centerNode;           /* 0xFFFF for a straight link */
    u16 pad06;
    u16 cellA;
    u16 cellB;
    u8 traversedMask;         /* one bit per character, persisted in SaveAbmMap */
    u8 sampleCount;
    u8 linkFlags;
    u8 f0F;
    AbmLinkSample *samples;
} WorkEnt2;

typedef struct WorkEnt {
    s16 x;
    s16 y;
    s16 z;
    u16 parameterId;
    u8 pad08[2];
    u16 cell;
    WorkEnt2 *links[ABM_MAX_LINKS];
    u8 pad20;
    u8 flags;
    u8 selectionFlags;
    u8 pad23;
    u16 quarterCost;          /* 0xFFFF until reached by the movement search */
    u16 reversedIndex;
} WorkEnt;

/* Sphere Grid node and sphere records, groups 7 and 13, tables 17 and 18. */
typedef struct AbmNodeParam {
    BattleTextPair name;
    BattleTextPair help;
    u16 flags;
    u16 commandId;
    u8 amount;
    u8 unk15;
    u8 icon;
    u8 unk17;
} AbmNodeParam;

typedef struct AbmSphereParam {
    BattleTextPair name;
    u16 pad08;
    u16 nodeMask;
    u8 range;
    u8 special;
    u8 unk0E[2];
} AbmSphereParam;

typedef struct AbmSphereRequest {
    AbmSphereParam *tbl;
    int ch;
    int bit;
    int result;
    u8 mask;
} AbmSphereRequest;

typedef struct AbmGridPoint {
    float x;
    float y;
    int w8;
    float wC;
    float v10[4];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 *name;
    s16 nameWidth;
    s16 nameHeight;
    s16 halfLabelHeight;
    s16 labelHeight;
    s16 labelPadding;
    s16 h3A;
    float radius;
    float f40;
    u16 nodeIndex;                 /* grid node index */
    s16 labelOffsetX16;
    s16 labelOffsetY16;
    s16 textOffsetX;
    s16 textOffsetY;
    u8 placement;                  /* marker placement attempt, low two bits select a side */
    u8 b4F;
} AbmGridPoint;

typedef struct AbmOffset {
    s16 x, y;
} AbmOffset;

typedef struct AbmNodeIcon {
    OpShapePacket *active;
    OpShapePacket *inactive;
    OpShapePacket *highlight;
    s16 width;
    s16 height;
    float scale;
    AbmOffset offsets[7];
} AbmNodeIcon;

enum {
    ABM_GRID_COLS = 20,
    ABM_GRID_ROWS = 17,
    ABM_GRID_STRIDE = ABM_GRID_COLS + 1
};

typedef struct AbmGridVtx {
    int x, y, z;
    float q;
} AbmGridVtx;

/* Message shown temporarily in place of the selected row's help text. */
typedef struct AbmNotice {
    u8 *text;
    u8 *firstText;
    u8 *secondText;
    s32 amount;
    s16 kind;
    s16 framesLeft;
} AbmNotice;

typedef struct AbmViewTransition {
    float start;
    float target;
} AbmViewTransition;

typedef struct AbmPad {
    u16 held;
    u16 pressed;
    u16 previous;
    u16 repeat;
    u16 slowRepeat;
    u8 heldFrames[16];
    u8 repeatPhase[16];
} AbmPad;

typedef struct AbmCallbacks {
    void (*update)(void);
    void (*draw)(void);
} AbmCallbacks;

typedef struct GlobalWork {
    s16 markerCount;          /* entries starting at offset 8, drawn by func_0025C350 */
    s16 count;
    s16 count2;
    s16 backgroundIndex;
    AbmMarker markers[128];
    WorkEnt ents[1024];       /* 0x0808 */
    WorkEnt2 ents2[1024];     /* 0xA808 */
    s16 ptsF808[8][2];
    AbmNodeIcon icons[130];
    u8 pad11088[8];
    AbmGridPoint points[8];         /* seven character positions and the cursor at 0x112C0 */
    float position[4];        /* 0x11310 */
    float previousPosition[4];
    s32 rotation[4];
    float scale[4];
    union {
        u8 matrix[0x40];
        struct {
            u8 pad[0x30];
            float translation[4];
        } parts;
    } transform;
    u8 m11390[0x40];
    u8 m113D0[0x40];
    u8 m11410[0x40];
    u8 m11450[0x40];
    u8 m11490[0x40];
    Vec4 lightPositions[4];
    Vec4 lightColors[4];
    float lightRadius;
    float pulseSine;
    AbmCallbacks active;      /* 0x11558 */
    AbmCallbacks resume;      /* 0x11560 */
    u8 f11568;
    u8 f11569;
    u8 f1156A;                /* display update busy flag (func_002659F8) */
    u8 f1156B;
    u8 currentPlayer;
    u8 previousPlayer;
    u8 portraitSlideMode;
    u8 portraitSlideStep;
    u8 windowSide;           /* selected from the camera bounds in eiAbmCalc */
    u8 windowSlideStep;
    u8 windowSliding;
    u8 f11573;
    u8 f11574;
    u8 pulseLevel;
    u8 pulseScale;
    u8 labelLayoutDirty;
    u8 f11578;
    u8 joinedMask;
    u8 f1157A;
    u8 tiltPreset;
    u8 zoomPreset;
    u8 f1157D;
    s16 tiltFrames;
    s16 zoomFrames;
    u8 pad11582[2];
    AbmViewTransition tilt;
    AbmViewTransition zoom;
    float f11594;
    float f11598;
    float f1159C;
    float f115A0;
    float f115A4;
    WorkEnt2 *animatingLink;
    float gridMinX;
    float gridMinY;
    float gridMaxX;
    float gridMaxY;
    float limitMinX;
    float limitMinY;
    float limitMaxX;
    float limitMaxY;
    s32 moveCost;
    float moveProgress;
    float moveStep;
    float startRadius;
    float targetRadius;
    u16 moveOrigin;
    u16 moveNode;
    u16 moveTarget;
    u16 arcCenter;
    u8 movingPlayer;
    u8 pad115E9[0x115F0 - 0x115E9];
    float moveStart[4];
    /* The installed update callback determines which transition is active. */
    union {
        struct { u8 phase, frame; } move;
        struct { u16 parameterId, nodeIndex; u8 frame; } panel;
    } transition;             /* 0x11600 */
    u8 pad11606[2];
    AbmNotice notice;
    AbmLinkSample *nextSample;
    AbmPad input;             /* 0x11620 */
    u8 pad1164A[2];
    s32 frameCounter;
    s32 pulseFrame;
    s32 fadeFrame;
    u8 pad11658[8];
    AbmGridVtx gridVertices[(ABM_GRID_ROWS + 1) * ABM_GRID_STRIDE];
    u8 visibleCells[ABM_GRID_ROWS * ABM_GRID_COLS];
} GlobalWork;

/* DEBT(NAME): guess, system interface table returned by func_00241FC0 */
typedef struct SysIf {
    u8 pad[8];
    void (*fn)(void (*cb)(void), int a, int b);
} SysIf;

/* Each class definition ends in n property descriptors. Each live object
 * stores its current event pointers at the byte offset specified by eventTableOffset. */
typedef struct T6_PrCls T6_PrCls;
typedef struct T6_PrDef T6_PrDef;
typedef struct T6_PrEnt T6_PrEnt;
/* Event stride includes this timestamp and a property-specific payload. */
typedef struct PropertyEvent {
    s32 frameTime;
    u8 payload[0];
} PropertyEvent;
typedef void (*PropertyFrameCb)(ScriptWork *object, PropertyEvent *event, T6_PrEnt *property);
typedef void (*PropertyObjectCb)(ScriptWork *object, T6_PrEnt *property);

typedef struct PppMngFull T6_ColMgr;
typedef void (*PropertyManagerCb)(T6_ColMgr *manager);

typedef struct T6_PrOps {
    u8 pad0[4];
    void (*runClass)(T6_PrCls *cls, T6_PrDef *def, T6_PrEnt *property, int index);
    PropertyFrameCb onFrame;
    PropertyFrameCb afterFrame;
    PropertyManagerCb onStart;
    PropertyManagerCb beforeStep;
    PropertyManagerCb afterStep;
    PropertyObjectCb onCreate;
    PropertyObjectCb onLoop;
    PropertyObjectCb onDelete;
} T6_PrOps;

struct T6_PrEnt {
    T6_PrOps *ops;
    u16 eventSize;
    u8 pad6[2];
    PropertyEvent *initialEvent;
    s32 *slot;                 /* byte offsets into ScriptWork.data */
};

struct T6_PrDef {
    T6_PrDef *next;
    u8 pad4[8];
    s32 skipAfterFrame : 1;
    s32 startTime;
    s32 endTime;
    s32 loopStart;
    s32 loopEnd;
    s32 eventTableOffset;
    s16 prio;
    s16 n;
    T6_PrEnt ent[1];
};

/* Objects of a class are contiguous in the manager list. */
struct T6_PrCls {
    T6_PrDef *def;
    ScriptWork *first;
    s32 spawnTime;
    u16 count;
    u8 callbackIndex;
    u8 padF;
};

typedef struct FpPdtEntry {
    ParticlePose pose;
    s32 initialStatus;
    u32 partIndex;
    float bounds[3];
    u16 effectId;
    u16 secondaryId;
    u8 pad48[2];
    u8 kind;
    u8 rotationOrder;
    u8 pad4C[4];
} FpPdtEntry;

/* PDT fixups replace indices and byte offsets in place. The final node
 * is a sentinel and never enters the live definition chain. */
typedef struct PppPdt {
    s32 duration;
    u8 flags;
    u8 pad5[3];
    u32 callbackOffset;
    u32 classOffset;
    T6_PrDef first;
} PppPdt;

/* Shared by the heap and the effect definition. Shape is the last
 * pointer in each 0x20-byte resource, fixed up by the particle loader. */
typedef struct T6_LtRes {
    s32 pointCount;
    u8 pad4[8];
    s32 tex0Lo;
    s32 tex0Hi;
    T6_LtPt *pts;
    void *data18;
    OmdH *shape;
} T6_LtRes;

typedef struct FpPdtTbl {
    HeapCfg header;
    FpPdtEntry ents[1];
} FpPdtTbl;

enum {
    FP_ATTACH_CHARACTER = 1,
    FP_ATTACH_MAP = 2,
    FP_ATTACH_LOCAL = 4,
    FP_ATTACH_DISPLAY = 8,
    FP_ATTACH_MASK = 0xF,
    FP_HIDDEN = 0x10,
    FP_NORMALIZE_BASIS = 0x20,
    FP_EXTRACT_SCALE = 0x40,
    FP_USE_MATRIX = 0x100
};

typedef struct ParticleAttachment {
    u32 flags;
    union {
        Chr *character;
        int objectId;
        int raw; /* Null check and debug output for either target kind. */
    } target;
    int boneIndex;
    u32 padC;
    float mtx[4][4];
} ParticleAttachment;

/* ======== types from the 0x278000-0x2A0718 event-script VM support (w9) ======== */

/* Fixed-size node pool with an intrusive free list; nodes follow a 0x10 byte header. */
typedef struct KeThBP KeThBP;
typedef struct KeThVtx KeThVtx;

typedef struct Pool {
    u8 count;                   /* number of nodes */
    u8 size;                    /* node size selector, see func_00282060 */
    u16 stride;                 /* bytes per node */
    KeThBP *free;               /* head of the free list */
    int pad[2];
} Pool;

/* Index free-list: next[i] chains unused slot indices, 0xFFFF ends the chain. */
typedef struct IdPool {
    u16 *next;
    u16 count;
    u16 head;
} IdPool;

typedef struct Pair {
    void *ptr;
    u8 flag;
} Pair;

typedef union OppAnimColor {
    int word;
    u16 half[2];
    u8 channel[4];
    s8 delta[4];
} OppAnimColor;

/* Script thread (actor) record used by the 0x29xxxx/0x2Axxxx opcode handlers. */
enum {
    OPUS_TASK_COUNT = 4,
    OPUS_EXEC_LIST_COUNT = 3,
    OPUS_VISIBILITY_COUNT = 32,
    OPUS_ALT_MATRIX = 0x80,
    OPUS_PARTICLE_DRAW = 3,
    OPUS_ANIM_LIST_DRAW = 9,
    OPUS_POOL_DRAW = 0x80
};

/* The high address bit selects the second interpreter pass. */
typedef union OpusTaskPCs {
    u16 *pc[OPUS_TASK_COUNT];
    int tagged[OPUS_TASK_COUNT];
    u_long128 packed;
} OpusTaskPCs;

/* Commands attach one work buffer to a slot. Draw selector 3 releases
 * its particle slot through the pool callback instead of the script heap. */
typedef union OpusSlotWork {
    void *ptr;
    u8 *bytes;
    struct PppMngFull *particle;
    struct OpuSplBuf *spline;
    struct OpPointFifo *fifo;
    struct OppAnimList *animations;
    struct OpWeaponTrail *trail;
    struct OpPaletteSnapshot *palette;
    struct SavedLight *lights;
    struct EncGrid *grid;
    struct EncWork *surface;
    struct EncModels *models;
    struct OpuMimicWork *mimic;
} OpusSlotWork;

typedef struct OpusSlotFlags {
    u16 events;                 /* set, clear and test by mask in script commands */
    u8 mode;                    /* vector update and particle packet selection */
    u8 drawOffMask;             /* tested against owu_chr_drawoff_back */
} OpusSlotFlags;

enum {
    OPUS_GLOBAL_PACKET = 1,
    OPUS_SKIP_INTEGRATION = 2,
    OPUS_SKIP_POSITION_UPDATE = 4
};

/* Commands address individual floats and packed words. Slot inheritance
 * copies all four lanes, including each draw mode's scalar parameter. */
typedef struct OpusParameterVector {
    float xyz[3];
    float w;
} __attribute__((aligned(16))) OpusParameterVector;

/* The update selector determines how the two command halfwords are read. */
typedef union OpusMotionOperands {
    s16 id[2]; /* slot serials resolved by opus_no_get */
    struct {
        s8 angleOffset;
        s8 radiusOffset;
        s8 heightOffset;
        s8 pad;
    } circle;
    struct {
        s16 source;
        s8 factorOffset;
        s8 pad;
    } spline;
} OpusMotionOperands;

/* Each slot is allocated and cleared in 0x100-byte units. */
typedef struct ScriptSub {
    OpusTaskPCs tasks;
    u8 waitTicks[OPUS_TASK_COUNT];
    u16 effectIndex;            /* index into owu_eff_status */
    u8 pad16[2];
    u8 characterId;
    u8 matrixFlags;             /* rotation order and OPUS_ALT_MATRIX */
    u16 serial;
    u16 parentIndex;
    u8 resourceIndex;           /* selects OpusPool.resources and scopes slot serials */
    u8 pad1F[1];
    u16 *returnPc[OPUS_TASK_COUNT]; /* one saved return address per task */
    OpusParameterVector params[2]; /* 0x30 and 0x40, advanced by velocity on each tick */
    OpusParameterVector velocity[2];
    OpusParameterVector acceleration[2]; /* opu_s_div ramps selected velocities to zero */
    float pos[4];
    OpusMotionOperands motion;
    float interpolationStartX; /* selector 11 keeps Y and Z in params[1] */
    union {
        u16 *p;
        u16 operands[2];
        s16 *drawArgs;
        s8 drawModes[2];        /* the two w lanes control scale, alpha or UV offsets */
        struct OppAnimList *animations;
        struct MdcBreakWork *breakWork;
        u32 trailColor;
        int afterimageId;
        int w;
        s16 h;
        s8 b;
        u8 ub[4];               /* two 3-bit fields stored by func_002A4AA0 */
    } a8;                       /* 0xA8: scratch word, accessed at several widths */
    u16 *pAC;                   /* jump target saved by opu_et_ovl */
    OpusSlotFlags flags;
    union {
        u8 loopcnt[6];
        struct {
            u8 padB4[4];
            s16 id;
        } local;
    } control;
    u8 updateSelector;          /* index into jtbl_00373518 */
    u8 drawSelector;            /* OPUS_POOL_DRAW selects the pool callback table */
    OpusSlotWork work;
    union {
        float localMatrix[4][4];
        struct {
            u8 padC0[2];
            s16 alphaMode;
            u8 padC4[4];
            u32 color;
            u8 padCC[4];
            u16 count;
            u16 firstBone;
            u16 secondBone;
        } shadow;
        struct {
            u16 flags;
            union {
                u16 drawId;
                struct {
                    u8 low, high;
                } alpha;
            } mode;
            union {
                s32 word;
                s16 half[2];
            } params;
            OppAnimColor color;
            u8 padCC[4];
            ModelTextureOffsets textureOffsets;
            u8 padD4[0xC];
            union {
                int *resource;
                struct {
                    ShapeAnimation *animation;
                    ShapeFrame *current;
                    OpShapePacket *packet;
                    u16 index;
                    u16 delay;
                    u16 tick;
                    s16 scale;
                    s16 rotation;
                } anim;
                struct {
                    OpShapePacket **packets;
                    u32 phase;
                    u16 count;
                } yodare;
            } playback;
            u8 padF8[8];
        } draw;
        struct {
            u16 flags;
            u8 padC2[6];
            u8 color[4];
            u8 padCC[4];
            HeapCfg *config;
            u8 partIndex;
            u8 padD5[7];
            float scale;
        } particle;
    } data;
} ScriptSub;

struct OpusPool;
struct ScriptThread;
typedef void OpusDraw(struct ScriptThread *, struct OpusPool *);
typedef OpusDraw *OpusDrawHandler;
typedef u16 *OpusCommand(struct ScriptThread *, u16 *);
typedef OpusCommand *OpusCommandHandler;
/* DEBT(TYPE): Dispatch as void to match the callers. Most motion callbacks
 * return the unchanged PC, but the spline callback has no result. */
typedef void (*OpusUpdateHandler)(struct ScriptThread *, u16 *);

extern OpusCommandHandler D_00373118[];
extern OpusUpdateHandler jtbl_00373518[];
extern OpusDrawHandler D_003736C0[];

typedef struct OpusPoolCallbacks {
    void (*prepareParticle)(ScriptSub *);
    int (*startParticle)(ScriptSub *);
    int (*runParticle)(ScriptSub *);
    void (*f4C)(int);
    int (*releaseParticles)(int);
    void (*releaseSub)(ScriptSub *);
    u8 pad58[4];
    int (*f5C)(int);
    void (*initMemory)(struct OpusPool *);
} OpusPoolCallbacks;

/* Only runParticle has a consumed result among the particle operations.
 * The initializer, start and bulk release use the int dispatch ABI
 * but leave the return register unspecified. */
typedef struct OpusCallbacks {
    BattleEffectOverlay effect;
    OpusPoolCallbacks pool;
    u8 pad64[0x10];
    OpTimedHandler timed;
    OpusDrawHandler *draw;         /* slot draw selector has bit 7 set */
    OpusCommandHandler *commands;  /* opcode has bit 8 set */
} OpusCallbacks;

extern OpusCallbacks D_003737A0;

/* Three execution lists and one draw list share the same 0x100-byte slots. */
typedef struct IdList {
    u16 kind;
    s16 serial;
    u32 flags;
    u16 *entryPc;
    u8 *memory;
    s16 *lists[OPUS_EXEC_LIST_COUNT];
    s16 *draw_list;
    ScriptSub *subs;
    struct OpusPool *owner;
    void *workBuffer;          /* 0x28: model conversion and draw scratch space */
    void *buffer2C;            /* initialized alongside workBuffer */
    u8 pad30[4];
    u16 count;
    u16 max_used;
} IdList;

typedef union OpusResource {
    struct Oef2Hdr *effect;
    struct OppAnmBlk *animation;
} OpusResource;

typedef struct OpusPool {
    IdList slots;
    u16 cur_used;
    u8 genkoCounter;            /* op_et_battle_genko_counter_get, capped at 250 */
    s8 breakSlots;              /* one bit per active MDC break buffer */
    u8 pad3C[4];
    float initialVector[4];
    OpusCallbacks *callbacks;
    u8 *packetCursor;
    u8 *packetBase;             /* NULL selects the shared packet buffer at D_003F3940 */
    int camera;
    OpusResource resources[16];
    u8 *buffer;
    int bufferSize;
    void *heap;
    int heapSize;
    int packetSize;
} OpusPool;

/* opu_init clears a full header before the four variable-length ID lists.
 * The copy in ScriptThread contains only the live OpusPool fields. */
typedef union OpusPoolHeader {
    OpusPool pool;
    u_long128 clear[16];
} OpusPoolHeader;

enum { OPUS_RESIDENT_CAPACITY = 512 };

typedef s16 OpusResidentList[OPUS_RESIDENT_CAPACITY];

typedef struct OpusResidentStorage {
    OpusPoolHeader header;
    OpusResidentList execution[OPUS_EXEC_LIST_COUNT];
    OpusResidentList draw;
    ScriptSub subs[OPUS_RESIDENT_CAPACITY];
} OpusResidentStorage;

extern OpusResidentStorage D_00764A30;

/* Commands share the first three vectors. The visibility command clears
 * the first two quadwords and marks one byte for each targeted actor. */
typedef union OpusCommandResult {
    Vec4 vectors[3];
    float values[3][4];
    u32 bits[4];
    s32 words[4];
    ScriptSub *unit;
    struct ScriptThread *self;
    s8 targeted[OPUS_VISIBILITY_COUNT];
    ShapeDrawParams shape __attribute__((packed)); /* retain thread alignment */
} OpusCommandResult;

typedef struct ScriptThread {
    OpusCommandResult result;
    float translation[4];
    float m40[4][4];
    float m80[4][4];            /* matrices built by opu_mdmap */
    float mC0[4][4];
    /* Character transforms and draw setup reuse this scratch area.
       Keep the thread's four-byte alignment despite the packed UV pair. */
    union {
        float matrix[4][4];
        OpMdDrawReq draw __attribute__((packed));
        u8 bytes[0x110];
    } scratch;
    u8 yieldTicks;              /* nonzero ends command dispatch, 1 resumes next tick */
    u8 pad211[1];
    s16 updatesPaused;
    s16 slotIndex;
    s16 taskIndex;
    s16 listCursor;
    u16 flags;
    u8 listIndex;
    u8 secondPass;
    s8 inBattle;                /* MsBattleChrStart selects live character dimensions */
    s8 skipFirstPass;
    ScriptSub *sub;
    s16 *activeList;
    u8 pad228[0x58];
    float localMatrix[4][4];
    float m2C0[4][4];
    OpusPool pool;
    u8 pad3B4[4];
    u16 h3B8;
} ScriptThread;

/* Each tick adds step to value. Animation setup writes both halves at once. */
typedef union {
    s32 word;
    struct {
        s16 value;
        s16 step;
    } parts;
} OppAnimScalar;

/* Each animation vector is transferred as one quadword. The VU integrates
 * XYZ, then scalar and packed-byte operations restore the fourth lanes. */
typedef union OppAnimPosition {
    u_long128 quad;
    struct {
        float xyz[3];
        OppAnimColor color;
    } parts;
} OppAnimPosition;

typedef union OppAnimVelocity {
    u_long128 quad;
    struct {
        float xyz[3];
        OppAnimColor colorStep;
    } parts;
} OppAnimVelocity;

typedef union OppAnimAcceleration {
    u_long128 quad;
    struct {
        float xyz[3];
        OppAnimScalar angle;
    } parts;
} OppAnimAcceleration;

typedef struct AnimWork {
    u8 *pc;
    ShapeAnimation *animation;
    union {
        int word;
        struct {
            u8 flags;
            u8 commandDelay;
            u8 frameDelay;
            u8 frame;
        } state;
    } control;
    OppAnimScalar scale;
    OppAnimPosition position;
    OppAnimVelocity velocity;
    OppAnimAcceleration acceleration;
    float finishArgs[3];         /* position or bone parameters, selected by finishMode */
    u16 subIndex;
    u8 finishMode;
    u8 loopCount;
} AnimWork;

typedef struct OppAnimList {
    u16 count;
    u16 writeCursor;
    union {
        u32 word;
        s16 half[2];
    } drawParams;
    OppAnimColor color;
    u8 pad0C[0x14];
    AnimWork entries[0];
} OppAnimList;

typedef u8 *OppAnimCommand(ScriptThread *, OpusPool *, u8 *, AnimWork *);
typedef OppAnimCommand *OppAnimHandler;

/* The first handles mirror the battle roster. When battle ends, live
 * handles move into the remaining slots and their indices are remapped. */
enum {
    OP_BATTLE_HANDLES = 32,
    OP_EXTRA_HANDLES = 208,
    OP_CHARACTER_COUNT = OP_BATTLE_HANDLES + OP_EXTRA_HANDLES,
    OP_CHARACTER_UNMAPPED = 0xFFFF,
    OP_SCRIPT_NO_CHARACTER = 0xFF
};

typedef struct OpCharacterRemap {
    u16 newIndex[OP_CHARACTER_COUNT]; /* indexed by the previous handle slot */
} OpCharacterRemap;

/* Both RGBA factors default to 0x80 per channel. The renderer multiplies
 * their RGB components and divides by 128 squared. */
enum { OP_STATUS_STONE = 1 };
typedef struct OpCharacterStatus {
    Chr *chr;
    int key;
    struct Oef2Hdr *effect;
    u16 flags;
    u16 characterIndex;
    u32 primaryRgba;
    u8 mdcSlot[2];              /* low and overlay heaps, 0xFF if unassigned */
    u8 previousFieldMode;      /* last mode sampled for script transitions */
    u8 statusFlags;
    u32 secondaryRgba;
    u8 pad1C[4];
} OpCharacterStatus;

/* Hue wraps at 0x300. Saturation is in units of 1/256. */
typedef struct OpHsv {
    s16 h, s, v, a;
} OpHsv;

typedef struct OpPaletteSnapshot {
    u16 paletteCount;
    u16 colorCount[15];
    OpHsv colors[0];
} OpPaletteSnapshot;

enum { OP_EFFECT_STATUS_COUNT = 0x200 };

/* Script thread slot table (0x20 byte records). */
typedef struct OpEffectStatus {
    int key;
    ScriptSub *sub;
    u8 targetCount;
    u8 sourceCount;
    u8 padA[2];
    int flags;
    u8 targets[8];
    u8 sources[4];
    u8 resourceIndex;
    u8 terminationSent;
    u8 pad1E[2];
} OpEffectStatus;

/* ops_init_work clears 0x100 bytes. Each of the eight resource handles
 * owns two texture/palette pairs, reloaded together by func_002D09E0. */
typedef struct HandlePool {
    struct Oef2Hdr *cur;
    struct Oef2Hdr *ovl;
    struct Oef2Hdr *encounter;
    u8 flags[4];
    struct Oef2Hdr *weapon[4];              /* 0x10 */
    u8 pad20[0x20];
    struct Oef2Hdr *resources[8];           /* 0x40 */
    union {
        u8 bits[8];             /* func_002963E0 and func_00296430 */
        s8 used[8];             /* opu_tc_load tests bit 7 */
    } textureMask;              /* 0x60 */
    u8 weaponSequence[4];       /* 0x68 */
    s8 weaponLevel[4];          /* 0x6C */
    u8 pad70[0x10];
    struct Oef2Texture *tex[8][2]; /* 0x80 */
    struct Oef2Clut *clut[8][2];   /* 0xC0 */
} HandlePool;

enum {
    OEF2_CUE_SEP = 1,
    OEF2_CUE_STREAM = 2,
    OEF2_CUE_CAPACITY = 32
};

/* OEF2 table 6. Keep the struct tag used in overlay forward declarations. */
typedef struct PtrHolder8 {
    u8 type;
    u8 pad01[7];
    union {
        struct SepHeader *sep;
        void *stream;
        s32 offset; /* Before relocation, distance from SEP data to its bank. */
        u32 address;
    } data;
    union {
        struct SqsBankHdr *bank;
        s32 encoded; /* Negative values except INT_MIN reference another cue by low byte. */
        u32 address;
    } bankRef;
} Oef2SoundCue;

typedef struct Oef2SoundQueue {
    Oef2SoundCue *pending[OEF2_CUE_CAPACITY];
    int flags[OEF2_CUE_CAPACITY];
    u16 head;
    u16 count;
    s8 phase;
    u8 pad105[3];
    Oef2SoundCue *streams[2];   /* NULL is idle, -1 waits for the channel */
} Oef2SoundQueue;

/* The test loader uses one mask bit per path pair. The buffer pairs
 * have a different order, with encounter before extra. */
enum {
    OP_TEST_BATTLE = 1 << 0,
    OP_TEST_MONSTER = 1 << 1,
    OP_TEST_WEAPON = 1 << 2,
    OP_TEST_EXTRA = 1 << 4,
    OP_TEST_ENCOUNTER = 1 << 5
};

typedef struct OpTestResource {
    struct Oef2Hdr *header;
    void *data;
} OpTestResource;

typedef struct OpTestPaths {
    char header[0x100];
    char data[0x100];
} OpTestPaths;

/* Shared input and effect test controls at D_2008250. */
typedef struct HwRegs2008250 {
    u8 pad0;
    s8 b1;
    s8 b2;
    s8 b3;
    s8 b4;
    s8 b5;
    s8 b6;
    u8 pad7;
    s8 b8;
    u8 b9;
    s8 b0A;
    s8 b0B;
    u8 pad0C[0x34];
    u16 h40; /* OP_TEST_* resource mask */
    s16 h42;
    s16 maxCameraDistance;
    u8 pad46[0x3A];
    OpTestResource battle;
    OpTestResource monster;
    OpTestResource weapon;
    OpTestResource encounter;
    u8 padA0[8];
    OpTestResource extra;
    int battleIndex;
    int monsterIndex;
    int weaponIndex;
    int encounterIndex;
    u8 padC0[0x40];
    struct {
        OpTestPaths battle, monster, weapon;
        u8 reserved[sizeof(OpTestPaths)];
        OpTestPaths extra, encounter;
    } paths;
} HwRegs2008250;

typedef ListNode ObjTable;

/* D_00703FF0. DEBT(NAME): merged from w9 "SysFlags" (b[1], b[5], h20) and w10 "W10Mgr" (flag8, val9, flagF, buf). */
typedef struct SysFlags {
    u8 b[8];
    u8 flag8;
    u8 val9;
    u8 bA;
    u8 padB[1];
    u16 hC;
    u8 bE;
    u8 hasSavedBackColor;
    int savedBackColor[4];
    u16 h20;
    u8 b22;
    u8 b23;
} SysFlags;

/* Message passed to the attach-style opcode handlers. */
typedef struct ScriptMsg {
    int id;
    int idx;
} ScriptMsg;


/* The renderer indexes the color history by particle age. */
typedef struct Particle {   /* 0xA0 bytes */
    u32 flags;              /* bit 0: alive */
    u16 time, frame;
    u32 age;
    u8 padC[4];
    Vec4 position;
    Vec4 vel;
    Vec4 scale;
    Vec4 scaleStep;
    Vec4 rotation;
    float transform[4][4];
} Particle;

typedef struct ParticleExt { /* 0xB0 bytes, with per-particle acceleration */
    u32 flags;
    u16 time, frame;
    u32 age;
    u8 padC[4];
    Vec4 position;
    Vec4 vel;
    Vec4 acceleration;
    Vec4 scale;
    Vec4 scaleStep;
    Vec4 rotation;
    float transform[4][4];
} ParticleExt;

typedef struct ParticleFrameCursor {
    u16 elapsed;
    union { u16 word; u8 index; } frame;
} ParticleFrameCursor;

/* DEBT(TYPE): the speed load must alias float stores for the original schedule. */
typedef union ParticleSpeed {
    u16 h;
    float f;
} ParticleSpeed;

typedef struct ParticleTransform {
    Vec4 translation;
    Vec4 scale;
    u8 mode;
    u8 flipMask;
} ParticleTransform;

/* Slot zero of the trail renderers combines the point ring and frame clock. */
typedef struct ParticleTrail {
    u8 count;
    u8 cur;
    u16 time;
    u16 frame;
    u8 pad06[10];
    Vec4 points[0];
} ParticleTrail;

typedef struct ParticleTrailKey {
    u8 pad00[4];
    u32 id;
    u16 rate;
    u8 pad0A[6];
    s16 color[4];
    float endScale;
    float spacing;
    u16 copies;
    u8 flag800, flag400, secondMatrix;
} ParticleTrailKey;

typedef struct ParticleGradientKey {
    u8 pad00[4];
    u32 id;
    u16 rate;
    u8 pad0A[2];
    float startScale, endScale;
    u8 startColor[4], endColor[4];
    float spacing;
    u16 copies;
    u8 drawFirst;
    u8 flag800, flag400, secondMatrix;
} ParticleGradientKey;

typedef struct ParticleDrawKey {
    u8 burst, interval;
    u8 flag800, flag400, secondMatrix;
    u8 pad5[11];
    ParticleTransform local;
} ParticleDrawKey;

typedef struct PtEmitter {
    u32 frame, id;
    int count;
    ParticleSpeed speed;
    float spread[4];
    u8 spreadMode;
    u8 pad21[0x1F];
    Vec4 velocity;
    float velocityRange[4];
    Vec4 acceleration;
    Vec4 scale;
    float scaleRange[4];
    Vec4 scaleStep, scaleAccel;
    float rotationRange[4];
    ParticleDrawKey draw;
} PtEmitter;

typedef struct PtEmitterB {
    u32 frame, id;
    int count;
    ParticleSpeed speed;
    float spread[4];
    u8 spreadMode;
    u8 pad21[0xF];
    Vec4 velocity;
    float velocityRange[4];
    Vec4 acceleration;
    Vec4 scale;
    float scaleRange[4];
    Vec4 scaleStep, scaleAccel;
    float rotationRange[4];
    ParticleDrawKey draw;
} PtEmitterB;

/* Four halfword channels recorded per age and scaled by the draw callback. */
typedef struct ParticleColor16 {
    u16 channel[4];
} ParticleColor16;

typedef struct T6_PSysW {
    Vec4 matrix[4];
    Particle *parts;            /* 0xA0-byte particles, flag word first */
    void *aux;
    int delay;
    u32 next;
    ParticleColor16 *colors;
    u32 nrec;
    int done;
} T6_PSysW, PtOwner;

typedef struct T6_PSysB {
    Vec4 matrix[4];
    Particle *parts;
    int delay;
    u32 next;
    ParticleColor16 *colors;
    u32 nrec;
    int done;
} T6_PSysB, PtOwnerB;

/* Each allocation has a 16-byte header. The last block is a used sentinel. */
typedef struct HBlk {
    struct HBlk *next;
    struct HBlk *prev;
    int used;
    int pad;
} HBlk;

typedef struct HHead {
    HBlk *cur;
    HBlk *first;
    HBlk *last;
    int used;
} HHead;

typedef struct HeapMgr {
    HHead main;
    HHead sub;
    struct T6_LtRes *res;
    ShapeAnimation **tbl;
    struct T6_LtGrp *grp;
} HeapMgr;

typedef struct {
    ParticleFrameCursor cursor;
    float fraction;
} KeLnsItem;

/* Position is relative to the sphere center. The intersection parameter
   is measured in units of one displacement vector. */
typedef struct BallLine {
    Vec4 origin;
    Vec4 displacement;
    float radius;
    float t;
} __attribute__((aligned(16))) BallLine;

typedef struct ParticleModelMatrix {
    Vec4 basis[3];
    float x, y, z, w;
} ParticleModelMatrix;

typedef struct ParticleLensWork {
    Vec4 transform[4];
    union {
        Vec4 rows[4];
        struct {
            Vec4 axes[3];
            float x, y, z, intensity;
        } offset;
    } basis;
    float position[3];
    u8 phase;
    u8 intervalMinusOne;
    u8 rangeBias;
    u8 directional;
    /* func_00282798 replaces xyz and preserves the angular limit in W. */
    struct {
        float xyz[3];
        float angularLimit;
    } direction;
    u8 padA0[4];
    float distanceXY;
    float range;
    float attenuation;
} ParticleLensWork;

typedef struct ParticleLensUpdate {
    ParticleLensWork *work;
    Vec4 *position;
    Vec4 *view;
    void *projection;
} ParticleLensUpdate;

typedef struct {
    ParticleLensWork *lens;
    ShapeAnimation **anim;
    u8 count;
    u8 flags;
    s16 spacing;
    s16 start;
    u8 invertAlpha;
    u8 padF;
    KeLnsItem items[0];
} KeLnsSlot;

typedef struct AttachWork {
    ParticleLensWork *lens;
    ShapeAnimation **anim;
    ParticleFrameCursor cursor;
    u16 hC;
    u8 bE;
} AttachWork;

typedef union ParticleDrawColor {
    u32 word;
    u8 channel[4];
} ParticleDrawColor;

typedef struct ParticleAttachDraw {
    AttachWork *work;
    ParticleDrawColor color;
    void *matrix;
    float scale;
    float *axisScale;
} ParticleAttachDraw;

typedef struct ParticleLineDraw {
    KeLnsSlot *slot;
    ParticleDrawColor color;
    void *matrix;
    float scale;
    float length;
    float *axisScale;
} ParticleLineDraw;

typedef struct ParticleTimedDraw {
    AttachWork *work;
    ParticleDrawColor color;
    void *matrix;
    float scale;
    u16 duration;
    u16 mode; /* fade duration or two per-axis scale modes */
    float *axisScale;
} ParticleTimedDraw;

typedef struct ParticleAttachMessage {
    ScriptMsg animation;
    u8 color[4];
    float scale;
} ParticleAttachMessage;

typedef struct ParticleTimedMessage {
    ParticleAttachMessage draw;
    u16 duration;
    u16 mode;
} ParticleTimedMessage;

typedef struct ParticleLineMessage {
    ParticleAttachMessage draw;
    u16 start;
    u16 spacing;
    u16 length;
    u8 seed;
    u8 invertAlpha;
} ParticleLineMessage;

/* Offsets are relative to ScriptWork.data. Readers use the first live
 * object of the class. Spawn events write into the newly created child. */
typedef struct ScriptWorkRef {
    u32 classIndex;
    s32 offset;
} ScriptWorkRef;

/* The random callbacks test a mask. Timed callbacks reload a countdown. */
typedef union ParticleEmissionGate {
    u8 randomMask;
    u8 interval;
} ParticleEmissionGate;

typedef struct ParticlePointBurst {
    u8 count;
    ParticleEmissionGate gate;
    u8 randomOrder;
} ParticlePointBurst;

typedef struct ParticleTimedPoints {
    u16 nextPoint;
    u8 remaining;
} ParticleTimedPoints;

/* Both point arrays use the vertex index from the position group. */
typedef struct ParticlePairedPointKey {
    s32 frame;
    s16 positionGroup;
    s16 directionGroup;
    ParticlePointBurst burst;
    u8 pad0B;
    ScriptWorkRef position;
    ScriptWorkRef direction;
} ParticlePairedPointKey;

typedef struct ParticleDirectionKey {
    s32 frame;
    s16 groupIndex;
    u8 pad6[2];
    float scale;
    ParticlePointBurst burst;
    u8 padF;
    ScriptWorkRef position;
    ScriptWorkRef direction;
} ParticleDirectionKey;

typedef struct ParticleOrientationKey {
    s32 frame;
    s16 groupIndex;
    ParticlePointBurst burst;
    u8 pad9[3];
    ScriptWorkRef position;
    ScriptWorkRef orientation;
} ParticleOrientationKey;

typedef struct ParticleNormalKey {
    s32 frame;
    s16 groupIndex;
    s16 pad06;
    float scale;
    ParticlePointBurst burst;
    u8 pad0F;
    ScriptWorkRef position;
    ScriptWorkRef direction;
    ScriptWorkRef normal;
} ParticleNormalKey;

/* The selected point callback determines the event layout. The orientation
 * key has no scale word, so its burst and destination fields occur earlier. */
typedef union ParticlePointEvent {
    ParticleDirectionKey direction;
    ParticleOrientationKey orientation;
    ParticleNormalKey normal;
} ParticlePointEvent;

typedef struct ParticleHomingKey {
    s32 frameTime;
    float blend;
    ScriptWorkRef target;
} ParticleHomingKey;

typedef struct ParticlePullFieldKey {
    s32 frameTime;
    float radius;
    float strength;
} ParticlePullFieldKey;

typedef struct ParticlePullKey {
    s32 frameTime;
    ScriptWorkRef target;
} ParticlePullKey;

typedef struct ParticleSphereKey {
    s32 frameTime;
    float radius;
} ParticleSphereKey;

typedef struct ParticlePositionMessage {
    int frameTime;
    u8 pad4[0xC];
    float x, y, z;
} ParticlePositionMessage;

typedef struct ParticleInterpolateKey {
    u8 pad0[4];
    u8 count;
    u8 pad5[3];
    ScriptWorkRef position;
    u32 w10;
} ParticleInterpolateKey;

typedef struct HalfBox { short pad; short v2; } HalfBox;

typedef struct PtrHolderC { int pad[3]; HalfBox *pC; } PtrHolderC;


/* ======== types from the 0x2A1778-0x2D6260 (w10) ======== */

/* Globals and prototypes for chunks c_2A1778 .. c_2D6260 (worker 10). */

/* ---- c_2D6260: small slot/flag manager (module name unknown) ---- */
typedef struct W10Evt {     /* DEBT(NAME): guessed; pairs of (current, pending) flag words */
    u32 cur;
    u32 pend;
    u32 w8;
} W10Evt;

typedef struct W10PadInfo {     /* DEBT(NAME): unknown 0x20-byte per-slot record */
    u8 data[0x20];
} W10PadInfo;

/* DEBT(NAME): pad structs (name and member names are guesses from usage; sizes 0x20 / 0xC0 are certain) */
typedef struct W10PadEnt {      /* one ring-buffer sample */
    u8 kind;        /* 0 */
    u8 id1;         /* 1 */
    u16 w2;
    u16 w4;
    u16 w6;
    u16 w8;
    u16 wA;
    u8 axes[16];    /* C: 0x80 = neutral */
    u16 w1C;
    u16 w1E;
} W10PadEnt;

typedef struct W10Pad {
    W10PadEnt ring[4];  /* 00 */
    u8 stat[4];     /* 80 */
    u8 axes[16];    /* 84 */
    s16 repDelay;   /* 94: frames before a held button starts repeating */
    s16 repRate;    /* 96: frames between repeats */
    u16 buttons;    /* 98: pressed buttons (active high) */
    u16 buttonsStick; /* 9A: buttons plus d-pad bits derived from the left stick */
    u8 head;        /* 9C: index of newest ring entry */
    u8 active;      /* 9D */
    u8 pad9E;
    u8 type;        /* 9F */
    u16 repCnt[2][4]; /* A0: per-button repeat counters */
    u8 out[6];      /* B0 */
    u8 shift[2];    /* B6 */
    u8 res[6];      /* B8 */
    u8 val[2];      /* BE */
} W10Pad;

/* ---- c_2D5180: event flag sets / command queue (module name unknown) ---- */


typedef struct W10Cmd {     /* DEBT(NAME): guessed; entry of the 17-slot queue at D_0078BAE0 */
    s16 id;
    s16 val;
    s32 arg;
} W10Cmd;

typedef struct ThreadParam {    /* EE kernel ThreadParam (sceThreadParam layout) */
    s32 status;
    void (*entry)(void *);
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;

typedef struct SemaParam {      /* EE kernel SemaParam (sceSemaParam layout) */
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    s32 attr;
    s32 option;
} SemaParam;

/* ---- c_2B24F8: timed callback queue (4 banks of 0x20 entries) + DMA helpers ---- */
/* Dispatch and removal take a flat bank offset. IDs are local to a bank. */
enum {
    OP_TIMED_BANK_SIZE = 32,
    OP_TIMED_BANK_0 = 0,
    OP_TIMED_BANK_1 = OP_TIMED_BANK_SIZE,
    OP_TIMED_BANK_2 = 2 * OP_TIMED_BANK_SIZE,
    OP_TIMED_BANK_3 = 3 * OP_TIMED_BANK_SIZE,
    OP_TIMED_CAPACITY = 4 * OP_TIMED_BANK_SIZE
};

typedef struct OpTimedCallback {
    OpTimedHandler fn;
    void *arg0;
    void *arg1;
    u16 count;      /* remaining runs, 0 = unlimited */
    u16 pad;
} OpTimedCallback;

/* ======== types from the 0x2D5000-0x2FFFFF sound wrappers, soft float and libc (w11) ======== */

/*
 * Soft-float support (libgcc fp-bit.c, double flavour) linked into the game.
 * Layout matches libgcc 2.95: struct fp_number_type, FLO_union_type.
 */
typedef unsigned long long fractype;

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        fractype ll;
        unsigned int l[2];
    } fraction;
} fp_number_type;

typedef union {
    double value;
    fractype value_raw;
    struct {
        fractype fraction : 52;
        unsigned int exp : 11;
        unsigned int sign : 1;
    } bits;
} FLO_union_type;

typedef union {
    float value;
    unsigned int value_raw;
    struct {
        unsigned int fraction : 23 __attribute__((packed));
        unsigned int exp : 8 __attribute__((packed));
        unsigned int sign : 1 __attribute__((packed));
    } bits;
} FLO_union_sf;

/* single precision flavour of the same library */
typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        unsigned int ll;
    } fraction;
} fp_number_sf;

/*
 * newlib 1.x pieces (libc area 0x2ED000-0x2F2300): struct _reent and friends.
 * DEBT(PADDING): only the members used by the matched functions are named.
 */
typedef int (*W11ReadFn)(void *cookie, char *buf, int n);
typedef int (*W11WriteFn)(void *cookie, const char *buf, int n);
typedef long (*W11SeekFn)(void *cookie, long off, int whence);
typedef int (*W11CloseFn)(void *cookie);

typedef struct W11File {
    u8 *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    u8 *_bf_base;
    int _bf_size;
    int _lbfsize;
    void *_cookie;
    W11ReadFn _read;
    W11WriteFn _write;
    W11SeekFn _seek;
    W11CloseFn _close;
    u8 *_ub_base;
    int _ub_size;
    u8 *_up;
    int _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    u8 *_lb_base;
    int _lb_size;
    int _blksize;
    int _offset;
    struct W11Reent *_data;
} W11File; /* newlib FILE, 0x58 bytes */

typedef struct W11Bigint {
    struct W11Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    u32 _x[1];
} W11Bigint; /* newlib Bigint (dtoa/strtod) */

struct W11Glue {
    struct W11Glue *_next;
    int _niobs;
    W11File *_iobs;
};

typedef struct W11Reent {
    int _errno;
    W11File *_stdin;
    W11File *_stdout;
    W11File *_stderr;
    u8 pad0[0x30 - 0x10];
    int _current_category;
    const char *_current_locale;
    int __sdidinit;
    void (*__cleanup)(struct W11Reent *);
    struct W11Bigint *_result;
    int _result_k;
    struct W11Bigint *_p5s;
    W11Bigint **_freelist;
    u8 pad0b[0x58 - 0x50];
    u32 _rand_next;
    char *_strtok_last;
    u8 pad1[0x1D8 - 0x60];
    struct W11Glue __sglue;
    W11File __sf[3];
} W11Reent;

/* DEBT(NAME): ring buffer layout inferred from func_002F96D0/func_002F9710 */
typedef struct W11Ring {
    int size;
    int count;
    char *rd;
    char *wr;
    char data[1];
} W11Ring;

/* Bank header prefix. SQS rounds the word table up to four entries for DMA. */
typedef struct SqsBankHdr {
    int w0;
    int dataBytes;
    int wordCount;
    int recordCount;
} SqsBankHdr;

typedef struct SepHeader {
    int w0;
    int w4;
    int id;
    int size;
} SepHeader;

typedef struct PadFrame {
    u8 data[32];
    u8 pad20[0x10];
    u8 f30[4][4];
    u8 f40[4][4];
    u16 h50[4];
    s32 frame;
    u32 w5C;
    int length;
    u8 b64;
    u8 b65;
    u8 b66;
    u8 b67;
    u8 b68;
    u8 b69;
    u8 b6A;
    u8 b6B;
    u8 pad6C[4];
    u8 state;
    u8 requestState;
    u8 b72;
    u8 pad73[6];
    u8 status[4];
    u8 pad7D[3];
} PadFrame;

typedef struct PadBuffer {
    PadFrame frames[2];
} PadBuffer;

/* 16-byte command record (type 0x70 in b3) */
typedef struct CmdRec {
    s16 w0;
    u8 b2;
    u8 b3;
    s32 w4;
    s32 w8;
    s32 wC;
} CmdRec;

typedef struct Rec0E {
    s16 h0;
    u16 h2;
    s16 h4;
    s16 h6;
    u8 pad8[2];
    s8 b0A;
    u8 pad0B[3];
} Rec0E;
extern Rec0E D_006930B8[];

/* 8-byte entry of the D_00692928 queue (4 entries); DEBT(NAME): fields named by offset */
typedef struct Ent8 { s16 h0; s16 h2; s16 h4; s16 h6; } Ent8;

/* One 16-byte GS/DMA packet quadword. It is a union because the display-list code writes it through the union
 * members, which keeps the stores ordered against the InvokedFromSelectCursor cursor updates (alias set 0 in ee-gcc 2.9). */
typedef union Qword {
    u_long128 ul128;
    u64 ul64[2];
    u32 ui32[4];
    float f32[4];
} Qword;

/* Particle GIF chain. The opening DMA tag is filled when the packet closes. */
typedef struct ParticleGifPacket {
    Qword *base;
    Qword *cursor;
    s32 capacityBytes;
} ParticleGifPacket;

typedef struct OpChain10 {
    u32 tag;
    void *next;
    struct OpChain10 *last;
    u32 padC;
} OpChain10;

typedef struct {
    u64 nloop : 15;
    u64 pad : 49;
} GifTag15;

typedef struct {
    u64 FBP : 9;
    u64 pad09 : 7;
    u64 FBW : 6;
    u64 pad22 : 2;
    u64 PSM : 6;
    u64 pad30 : 2;
    u64 FBMSK : 32;
} GsFrameReg;

typedef struct {
    GsFrameReg f;
    union {
        s64 d;
        s32 w[2];
    } id;
} GsFramePkt;

/* DMA lists use aligned quadwords. Cmd16 also occurs in objects with 8-byte alignment. */
typedef union {
    Qword data;
    Cmd16 cmd;
    GifTag15 tag;
    GsFramePkt frame;
} GsDmaPkt;

/* Menu command object, one per slot of D_00668740 (state machine driven through the
   handlers in fn[]). DEBT(NAME): member names are guesses from use. */
struct MenuCmd;
typedef s32 (*MessageHandler)(struct MenuCmd *window);
typedef void (*MessagePadHandler)(int id);
enum { MESSAGE_INPUT_CHOICE = 1, MESSAGE_INPUT_NUMBER = 2 };

typedef struct MenuCmd {
    /* 0x00 */ s16 w00;
    /* 0x02 */ s16 h02;
    /* 0x04 */ s16 id;
    /* 0x06 */ u8 pad06[0x08 - 0x06];
    /* 0x08 */ s32 x08;
    /* 0x0C */ s16 h0C;
    /* 0x0E */ s16 h0E;
    /* 0x10 */ u16 h10;
    /* 0x12 */ s16 w12;
    /* 0x14 */ s16 h14;
    /* 0x16 */ s16 h16;
    /* 0x18 */ s16 h18;
    /* 0x1A */ s16 h1A;
    /* 0x1C */ s16 inputMode;
    /* 0x1E */ s16 w1E;
    /* 0x20 */ s16 h20;
    /* 0x22 */ s16 creditName;
    /* 0x24 */ s16 prefixWords;
    /* 0x26 */ s16 h26;
    /* 0x28 */ s16 totalWords;
    /* 0x2A */ s16 prefixWidth;
    /* 0x2C */ s16 state;
    /* 0x2E */ s16 sub;
    /* 0x30 */ s16 x;
    /* 0x32 */ s16 y;
    /* 0x34 */ s16 x1;
    /* 0x36 */ s16 y1;
    /* 0x38 */ s16 w;
    /* 0x3A */ s16 h;
    /* 0x3C */ s16 h3C;
    /* 0x3E */ s16 h3E;
    /* 0x40 */ U3Rect box;
    /* 0x48 */ V4Rgba4 color;
    /* 0x4C */ u8 *primaryText;
    /* 0x50 */ u8 *primaryPage;
    /* 0x54 */ u8 *primaryEnd;
    /* 0x58 */ u8 pad58[0xC];
    /* 0x64 */ u8 *alternateText;
    /* 0x68 */ u8 *alternatePage;
    /* 0x6C */ u8 *alternateEnd;
    /* 0x70 */ u8 pad70[0xC];
    /* 0x7C */ u8 *cursor;
    /* 0x80 */ u8 *messageStart;
    /* 0x84 */ u8 *pageStart;
    /* 0x88 */ u8 *text;
    /* 0x8C */ s32 x8C;
    /* 0x90 */ s32 x90;
    /* 0x94 */ s32 x94;
    /* 0x98 */ s32 x98;
    /* 0x9C */ s32 x9C;
    /* 0xA0 */ s32 xA0; /* accumulated message reveal time */
    /* 0xA4 */ s32 xA4;
    /* 0xA8 */ TextItem pageItem;
    /* 0xBC */ TextItem nextItem;
    /* 0xD0 */ struct MessageInput *slot;
    /* 0xD4 */ MessageHandler initText;
    /* 0xD8 */ MessageHandler initWindow;
    /* 0xDC */ MessagePadHandler handlePad;
    /* 0xE0 */ MessageHandler fn[10];
    /* 0x108 */ MessageHandler f108;
    /* 0x10C */ MessageHandler draw;
} MenuCmd;

typedef struct MessageInputEntry {
    s16 flag;
    s16 width;
    s16 x;
    s16 y;
} MessageInputEntry;

/* TOFuncPadMessageSelect and TOFuncPadMessageInputValue share the cursor.
 * Each bank contains eight 0x138-byte records (func_00204168). */
typedef struct MessageInput {
    s8 b0;
    s8 state;
    s8 cursor;
    s8 cancelCursor;
    s8 first;
    s8 limit;
    s8 requiredChoices;
    s8 choiceCount;
    s16 maxWidth;
    u8 pad0A[2];
    s32 value;
    s32 initialValue;
    u8 pad14[4];
    u8 choices[8];
    u8 pad20[0x38 - 0x20];
    MessageInputEntry entries[32];
} MessageInput;

typedef struct R4Ptrs {
    s16 w00;
    u8 pad02[2];
    s16 w04;
    s16 w06;
    s16 h8;
    s16 hA;
    s16 hC;
    u8 pad0E[2];
    MenuSlot *p10;
    MenuCmd *p14;
    MessageInput *input;
} R4Ptrs;

typedef void (*CdCallback)(int); /* libcdvd completion handler (sceCdCallback) */

/* Battle command windows in D_003249C0, stride 0xCC. */
typedef struct BattleMenuWindow BattleMenuWindow;
typedef int (*BattleMenuCallback)(BattleMenuWindow *window);
struct BattleMenuWindow {
    u8 b0;
    s8 state;
    s8 isTarget;
    u8 pad03[3];
    s16 kind;
    s16 owner;
    s8 selectionCount;
    s8 selectionIndex;
    u16 commandId;
    u16 selectedRows[4];
    u16 selectedItems[4];
    u16 h1E;
    /* 0x20 */ s16 *items;
    s32 count;
    s16 nfields;
    s16 showZero;
    u16 fields[6]; /* high byte is field kind, low byte is argument */
    s16 cols, rows, h3C;
    u8 pad3E[2];
    s16 top, cursor, h44;
    u8 pad46[0x56 - 0x46];
    s16 posX, posY;
    u8 pad5A[0x62 - 0x5A];
    s16 colWidth, h64, nameWidth;
    s16 frame[4], area[4];
    /* 0x78 */ void (*draw)(BattleMenuWindow *);
    BattleMenuCallback f7C;
    BattleMenuCallback render;
    BattleMenuCallback initialize;
    BattleMenuCallback open;
    BattleMenuCallback update;
    BattleMenuCallback close;
    s16 h94, h96;
    u8 pad98[8];
    s32 nlabels;
    u8 *label[2];
    u8 padAC[0xC4 - 0xAC];
    s16 targetSide, targetMode;
    s32 targetMask;
};

#endif /* FFX_TYPES_H */
