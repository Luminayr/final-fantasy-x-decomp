#ifndef FFX_MENU_TRANSITION_H
#define FFX_MENU_TRANSITION_H

/* Publish the new state only after the current state's action is complete. */
#define MENU_CALL_AND_SET_STATE(action, state, next) { \
    action; \
    __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): load the next state in v1 after the call. */ \
    *(state) = (next); \
}

/* The asynchronous read starts here. The next state polls for completion. */
#define MENU_READ_AND_SET_STATE(file, index, dest, state, next) { \
    TkCdReadNB(file, index, dest); \
    __asm__ volatile("" ::: "$3"); /* DEBT(ORDER): load the next state in v0 after the read request. */ \
    *(state) = (next); \
}

#endif
