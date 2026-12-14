#ifndef FFX_MENU_TRANSITION_H
#define FFX_MENU_TRANSITION_H

/* Publish the new state only after the current state's action is complete. */
#define MENU_CALL_AND_SET_STATE(action, state, next) { \
    action; \
    __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): load the next state in v1 after the call. */ \
    *(state) = (next); \
}

#endif
