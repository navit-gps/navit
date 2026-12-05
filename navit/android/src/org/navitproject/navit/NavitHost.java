package org.navitproject.navit;

interface NavitHost {
    void fullscreen(int fullscreen);
    void disableSuspend();
    void runOptionsItem(int id);
    void showMenu();
    int showNativeKeyboard();
    void hideNativeKeyboard();
    void exitNavit();
}
