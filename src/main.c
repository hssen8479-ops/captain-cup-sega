#include <genesis.h>

#define MAX_MENU 4

const char* menuItems[MAX_MENU] = {
    "1. DRIBBLE   (GUTS: 0)",
    "2. PASS      (GUTS: 0)",
    "3. DRIVE SHOT(INF GUTS)",
    "4. SPECIAL   (INF GUTS)"
};

s16 selected = 0;
u16 myScore = 0;
u16 oppScore = 0;
u16 state = 0;
u16 actionType = 0;

void drawUI() {
    VDP_clearTextArea(0, 0, 40, 28);

    VDP_drawText("== CAPTAIN CUP: INFINITE GUTS ==", 4, 1);
    VDP_drawText("HEROES:", 4, 3);
    char buf[20];
    sprintf(buf, "%d", myScore);
    VDP_drawText(buf, 12, 3);

    VDP_drawText("RIVALS:", 22, 3);
    sprintf(buf, "%d", oppScore);
    VDP_drawText(buf, 30, 3);

    VDP_drawText("PLAYER: TSUBASA-STYLE", 4, 5);
    VDP_drawText("GUTS: 999/999 [UNLIMITED]", 4, 6);

    VDP_drawText("----------------------------------------", 0, 8);
    VDP_drawText("----------------------------------------", 0, 18);

    if (state == 0) {
        VDP_drawText("   O    (YOU)             (GK)   X   ", 2, 12);
        VDP_drawText("  /|\\                    /|\\       ", 2, 13);
        VDP_drawText("  / \\          o         / \\       ", 2, 14);
        VDP_drawText("CHOOSE ACTION (D-PAD + A/START):", 4, 20);

        for (u16 i = 0; i < MAX_MENU; i++) {
            if (i == selected) {
                VDP_drawText(">", 3, 22 + i);
            } else {
                VDP_drawText(" ", 3, 22 + i);
            }
            VDP_drawText(menuItems[i], 5, 22 + i);
        }
    } else {
        if (actionType == 0) {
            VDP_drawText("DRIBBLE! PASSED THE DEFENDER!", 5, 11);
            VDP_drawText("   O--->   o                 X   ", 3, 14);
        } else if (actionType == 1) {
            VDP_drawText("GOLDEN PASS TO STRIKER!", 7, 11);
            VDP_drawText("   O  ---------->  O    o    X   ", 3, 14);
        } else if (actionType == 2) {
            VDP_drawText("!!! DRIVE SHOT !!!", 11, 10);
            VDP_drawText("   O   ====> [BALL] ====>  GOAL!!", 3, 13);
            VDP_drawText("NO GUTS LOST! 999/999 REMAINS!", 5, 16);
        } else {
            VDP_drawText("!!! SPECIAL MIRACLE SHOT !!!", 6, 10);
            VDP_drawText("  *O*  >>>>>>>>>>>>>>>>>>> GOAL!!", 3, 13);
            VDP_drawText("INFINITE POWER! UNSTOPPABLE!", 6, 16);
        }
        VDP_drawText("PRESS A OR START TO CONTINUE", 6, 23);
    }
}

void myJoyHandler(u16 joy, u16 changed, u16 stateJoy) {
    if (joy == JOY_1) {
        if (state == 0) {
            if (changed & stateJoy & BUTTON_UP) {
                selected--;
                if (selected < 0) selected = MAX_MENU - 1;
                drawUI();
            } else if (changed & stateJoy & BUTTON_DOWN) {
                selected++;
                if (selected >= MAX_MENU) selected = 0;
                drawUI();
            } else if ((changed & stateJoy & BUTTON_A) || (changed & stateJoy & BUTTON_START)) {
                actionType = selected;
                if (actionType == 2 || actionType == 3) {
                    myScore++;
                }
                state = 1;
                drawUI();
            }
        } else {
            if ((changed & stateJoy & BUTTON_A) || (changed & stateJoy & BUTTON_START)) {
                state = 0;
                drawUI();
            }
        }
    }
}

int main() {
    JOY_init();
    JOY_setEventHandler(&myJoyHandler);

    PAL_setColor(0, RGB24_TO_VDPCOLOR(0x002266));
    PAL_setColor(15, RGB24_TO_VDPCOLOR(0xFFFFFF));

    drawUI();

    while (1) {
        SYS_doVBlankProcess();
    }
    return 0;
}
