/*
 * AUTOR 		: UGB_Dev
 * DATE  		: 20/12/2026
 * VERSION 		: V1.0.0
 * DESCRIPTION	: SPI_Rx; Configuracion del periferico FLEXCOM para generar el protocolo 
 *                SPI usado en un control PSOne.
 */
 
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "Delay.h"
#include "LPSPI.h"
#include "PSOne.h"

/* FORMATO :
 * 				MODO | BYTE1 | BYTE2 | BYTE3 | BYTE4| BYTE5 | BYTE6
 */
uint8_t PSOne_Trama[8] = {0,0,0,0,0,0,0,0};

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
    PSOne_Init();
    Delay_MS(1000);

    while(1) {
    	PSOne_Capturar_Trama(PSOne_Trama);
    	if(PSOne_Trama[2] == PSOne_SELECT){
    		PRINTF("BOTON SELECT\n");
    	}
    	if(PSOne_Trama[2] == PSOne_START){
			PRINTF("BOTON START\n");
		}
    	if(PSOne_Trama[2] == PSOne_Up){
			PRINTF("BOTON UP\n");
		}
    	if(PSOne_Trama[2] == PSOne_Righ){
			PRINTF("BOTON RIGH\n");
		}
    	if(PSOne_Trama[2] == PSOne_Down){
			PRINTF("BOTON DOWN\n");
		}
		if(PSOne_Trama[2] == PSOne_Left){
			PRINTF("BOTON LEFT\n");
		}
		if(PSOne_Trama[3] == PSOne_L2){
			PRINTF("BOTON L2\n");
		}
		if(PSOne_Trama[3] == PSOne_R2){
			PRINTF("BOTON R2\n");
		}
		if(PSOne_Trama[3] == PSOne_L1){
			PRINTF("BOTON L1\n");
		}
		if(PSOne_Trama[3] == PSOne_R1){
			PRINTF("BOTON R1\n");
		}
		if(PSOne_Trama[3] == PSOne_Triangle){
			PRINTF("BOTON TRIANGULO\n");
		}
		if(PSOne_Trama[3] == PSOne_Circle){
			PRINTF("BOTON CIRCULO\n");
		}
		if(PSOne_Trama[3] == PSOne_X){
			PRINTF("BOTON X\n");
		}
		if(PSOne_Trama[3] == PSOne_Square){
			PRINTF("BOTON CUADRADO\n");
		}
    	Delay_MS(10);

    }
}
