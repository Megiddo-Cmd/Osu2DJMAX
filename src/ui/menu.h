#ifndef OSU2DJMAX_MENU_H
#define OSU2DJMAX_MENU_H
#define MENU_WIDTH 480
#define MENU_HEIGHT 272

typedef enum {
    MENU_OSZ_SELECT,
    MENU_DIFFICULTY,
    MENU_DETAILS,
    MENU_ERROR
} MenuScreen;

MenuScreen ui_menu_current(void);
#endif
