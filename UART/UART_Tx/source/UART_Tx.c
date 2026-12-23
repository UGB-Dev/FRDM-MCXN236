/*
 * AUTOR 		: UGB_Dev
 * DATE  		: 23/11/2026
 * VERSION 		: V1.0.0
 * DESCRIPTION	: UART; Configuracion del periferico FLEXCOM para generar el protocolo
 *                UART en el pin GPIO0_5 .
 */

#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "Delay.h"

void Send_Byte(uint8_t Data);
void Send_String(const char* Data);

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

    /* PASO 1: CONFIGURACION DE RELOJ */
    SYSCON -> AHBCLKCTRL0 |= SYSCON_AHBCLKCTRL0_PORT0_MASK;  // HABILITA RELOJ PORT 0
    SYSCON -> AHBCLKCTRL1 |= SYSCON_AHBCLKCTRL1_FC0_MASK; // HABILITA RELOJ LP_FLEXCOMM0

    SYSCON -> PLLCLKDIVSEL = 0; // SELECCION DE PLL0_CLK PARA USARSE EN DIVSEL DEL PERIFERICO FLEXCOMM
    SYSCON -> PLLCLKDIV &= ~SYSCON_PLLCLKDIV_HALT_MASK; // BORRA BIT HALT PARA QUE EL MICROCONTROLADOR NO SE DETENGA

    SYSCON -> FCCLKSEL[0] = 0x1; // SELECION DE PLL_CLK_DIV(PLL_CLK0) COMO FUENTE DE RELOJ (150 MHz)
    SYSCON -> FLEXCOMMCLKDIV[0] &= ~SYSCON_FLEXCOMMXCLKDIV_FLEXCOMMCLKDIV_HALT_MASK; // BORRA BIT HALT PARA QUE EL MICROCONTROLADOR NO SE DETENGA

    /* PASO 2: CONFIGURACION IO */
    PORT0 -> PCR[5] = 0x2 << PORT_PCR_MUX_SHIFT; // GPIO0_5 COMO SALIDA ALTERNATIVA FLEXCOMM (ALT2)

    /* PASO 3: CONFIGURACION DEL UART EN FLEXCOMM */
    LP_FLEXCOMM0 -> PSELID |= 1<<LP_FLEXCOMM_PSELID_PERSEL_SHIFT; // SELECCIONA EL PERIFERICO UART COMO PREDETERMINADO

    /* PASO 4: CONFIGURACION DEL LPUART */
     // BAUD = (SystemCoreClock)/(BAUD[SBR] * (OSR+1)) ; OSR=16 default ; SystemCoreClock = 150MHz
    LPUART0 -> BAUD = 13 << LPUART_BAUD_OSR_SHIFT; // OVERSAMPLING = 13
    uint16_t OSR_ =  ((LPUART0 -> BAUD & LPUART_BAUD_OSR_MASK) >> LPUART_BAUD_OSR_SHIFT);
    LPUART0 -> BAUD |= SystemCoreClock / (115200 * (OSR_+1) ); // BAUD[SBR] = 150MHz / (115200 * ( 13+1)) = 93

    LPUART0 -> CTRL = LPUART_CTRL_R9T8_MASK | // 9 BITS RECEPTOR Y 8 BITS TRANSMISOR
    				  LPUART_CTRL_TXDIR_MASK | // PIN Tx(GPIO0_5) COMO TRANSMISOR
					  LPUART_CTRL_TE_MASK; // HABILITACION DEL TRANSMISOR LPUART

    while(1) {
    	Send_String("ESTE ES UN MENSAJE DE UART USANDO EL PERIFERICO FLEXCOMM(LPUART0) \n");
    	Delay_MS(500);
    }
}

void Send_Byte(uint8_t Data){
	while(!(LPUART0 -> STAT & LPUART_STAT_TDRE_MASK)); // SI ES 0 EL BUFFER ESTA VACIO Y PUEDE TRANSMITIR
	LPUART0 -> DATA = Data;
}

void Send_String(const char* Data){
	while(*Data != 0){
		Send_Byte(*Data++);
	}
}
