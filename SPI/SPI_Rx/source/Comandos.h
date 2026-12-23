/*

    Comandos.h

*/

#ifndef __COMANDOS__
#define __COMANDOS__

#ifdef __cplusplus
 extern "C" {
#endif

/* COMANDOS HANDSHAKE */
#define Preambulo    0x01
#define Capture_Mod  0x42

/* BOTONES EN MODO DIGITAL */
#define PSOne_NByte_Digital 3
#define PSOne_Mode_Digital  0x41
#define PSOne_SELECT        0xFE   //0b11111110
#define PSOne_START         0xF7   //0b11110111
#define PSOne_Up            0xEF   //0b11101111
#define PSOne_Righ          0xDF   //0b11011111
#define PSOne_Down          0xBF   //0b10111111
#define PSOne_Left          0x7F   //0b01111111
#define PSOne_L2            0xFE   //0b11111110
#define PSOne_R2            0xFD   //0b11111101
#define PSOne_L1            0xFB   //0b11111011
#define PSOne_R1            0xF7   //0b11110111
#define PSOne_Triangle      0xEF   //0b11101111
#define PSOne_Circle        0xDF   //0b11011111
#define PSOne_X             0xBF   //0b10111111
#define PSOne_Square        0x7F   //0b01111111

/* BOTONES EN MODO ANALOGICO */
#define PSOne_NByte_Analog         7
#define PSOne_Mode_Analog          0x73
#define PSOne_SELECT_Analog        0xFE   //0b11111110
#define PSOne_JoyL_Analog          0xFD   //0b11111101
#define PSOne_JoyR_Analog          0xFB   //0b11111011
#define PSOne_START_Analog         0xF7   //0b11110111
#define PSOne_Up_Analog            0xEF   //0b11101111
#define PSOne_Righ_Analog          0xDF   //0b11011111
#define PSOne_Down_Analog          0xBF   //0b10111111
#define PSOne_Left_Analog          0x7F   //0b01111111
#define PSOne_L2_Analog            0xFE   //0b11111110
#define PSOne_R2_Analog            0xFD   //0b11111101
#define PSOne_L1_Analog            0xFB   //0b11111011
#define PSOne_R1_Analog            0xF7   //0b11110111
#define PSOne_Triangle_Analog      0xEF   //0b11101111
#define PSOne_Circle_Analog        0xDF   //0b11011111
#define PSOne_X_Analog             0xBF   //0b10111111
#define PSOne_Square_Analog        0x7F   //0b01111111

#ifdef __cplusplus
 }
#endif //__COMANDOS__
#endif