#ifndef FFX_MENU_TRANSITION_H
#define FFX_MENU_TRANSITION_H

/* The confirmation sound must play before the menu state is published. */
#define MENU_SOUND_AND_STATE(state, sound, next) { \
    SndSepPlaySimple(sound); \
    __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): load the next state in v1 after playing the sound. */ \
    *(state) = (next); \
}

#endif
