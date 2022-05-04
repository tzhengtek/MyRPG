/*
** EPITECH PROJECT, 2022
** macro_boutons
** File description:
** boutons_macro
*/

#ifndef BOUTONS_MACRO_H_
    #define BOUTONS_MACRO_H_

    //menu_bouton_data
    static const int NBR_BT_MENU = 3;
    static const int POS_Y_MENU_BT = 400;
    static const int POS_X_MENU_QUIT = 440;
    static const int POS_X_MENU_PLAY = 640;
    static const int POS_X_MENU_OPTION = 840;

    //pause_bouton_data
    static const int NBR_BT_PAUSE = 4;
    static const int POS_Y_PAUSE_BT = 400;
    static const int POS_X_PAUSE_QUIT = 340;
    static const int POS_X_PAUSE_MENU = 540;
    static const int POS_X_PAUSE_OPTION = 740;
    static const int POS_X_PAUSE_RESUM = 940;

    //option_boutons_data
    static const int NBR_BT_OPTION = 10;
    static const int POS_Y_OPTION_DOWN = 100;
    static const int POS_Y_OPTION_UP = 175;
    static const int POS_Y_OPTION_LEFT = 250;
    static const int POS_Y_OPTION_RIGHT = 325;
    static const int POS_Y_OPTION_ATTACK = 400;
    static const int POS_Y_OPTION_DASH = 475;
    static const int POS_Y_OPTION_SLIDER = 150;
    static const int POS_Y_OPTION_MENU = 650;
    static const int POS_Y_OPTION_INV = 550;
    static const int POS_Y_OPTION_COMP = 625;
    static const int POS_X_KEYSET = 900;
    static const int POS_X_SLIDER = 250;
    static const int POS_X_BACK_MENU = 200;

    // sprite_sheet_data
    static const char SPRITE_SHEET[17] = "asset/buttons.png";
    static const float BT_SCALE = 1.75;
    static const int BIG_BT_WIDTH = 80;
    static const int BIG_BT_HEIGHT = 32;
    static const int BT_PLAY_LEFT = 0;
    static const int BT_OPTION_LEFT = 0;
    static const int BT_TUTO_LEFT = 0;
    static const int BT_QUIT_LEFT = 0;
    static const int BT_RESUM_LEFT = 0;
    static const int BT_PLAY_TOP = 0;
    static const int BT_OPTION_TOP = 128;
    static const int BT_TUTO_TOP = 96;
    static const int BT_QUIT_TOP = 224;
    static const int BT_RESUM_TOP = 352;

#endif /* !BOUTONS_MACRO_H_ */
