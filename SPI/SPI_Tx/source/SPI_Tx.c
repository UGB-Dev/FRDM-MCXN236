/*
 * AUTOR 		: UGB_Dev
 * DATE  		: 23/11/2026
 * VERSION 		: V1.0.0
 * DESCRIPTION	: SPI_Tx; Configuracion del periferico FLEXCOM para generar el protocolo
 *                LPSPI y controlar un Display TFT.
 */

#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "Delay.h"
#include "GC9A01.h"
#include "LPSPI.h"

typedef struct{
	float X;
	float Y;
}Vector;

typedef struct{
	Vector Pos;
	Vector Vel;
	uint8_t lx;
	uint8_t ly;
}CUADRADO;

CUADRADO Cuadro = {{30,38},{4.5,4},20,20};

int main(void) {

    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif

    Delay_Init();
    SPI_Init();
    Delay_MS(1000);

    /* INICIALIZACION DE TFT */
    GC9A01_Init();
    GC9A01_Clear_Display(GC9A01_BLACK);
    GC9A01_Print_Buffer();

    while(1) {
    	Cuadro.Pos.X += Cuadro.Vel.X;
    	Cuadro.Pos.Y += Cuadro.Vel.Y;

    	if(Cuadro.Pos.X < Cuadro.lx || Cuadro.Pos.X>(GC9A01_WIDTH-Cuadro.lx)){
    		Cuadro.Vel.X = - Cuadro.Vel.X;
    	}

    	if(Cuadro.Pos.Y < Cuadro.ly || Cuadro.Pos.Y>(GC9A01_HEIGHT-Cuadro.ly)){
			Cuadro.Vel.Y = - Cuadro.Vel.Y;
		}

    	GC9A01_Cuadro_Solido(Cuadro.Pos.X, Cuadro.Pos.Y, Cuadro.lx, Cuadro.ly, GC9A01_RED);
		GC9A01_Print_Buffer();
		GC9A01_Clear_Display(GC9A01_BLACK);
    }
}
