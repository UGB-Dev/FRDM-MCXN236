/*
 * AUTOR 		: UGB_Dev
 * DATE  		: 17/11/2026
 * VERSION 		: V1.0.0
 * DESCRIPTION	: ADC; Captura de voltaje de salida del sensor de luz
 *                ubicado en el GPIO0_25 usando el ADC del canal B_17.
 */

#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_lpadc.h"

#define SPC_ACTIVE_CFG1_VREF_ENA  0x1

uint8_t Tick_us = 0;
uint32_t Tick_ms=0;

void Delay_Init(void);
void Delay_MS(uint32_t ms);
uint16_t Capture_ADC(void);
uint16_t adc_value0=0, adc_value1=0;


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


    /* PASO 1: CONFIGURACION DEL RELOJ */
    SYSCON -> AHBCLKCTRL1 |= SYSCON_AHBCLKCTRL1_ADC0_MASK; // HABILITACION RELOJ ADC
    SYSCON -> AHBCLKCTRL0 |= SYSCON_AHBCLKCTRL0_GPIO0_MASK | // HABILITACION RELOJ GPIO0
    		                 SYSCON_AHBCLKCTRL0_PORT0_MASK;  // HABILITACION RELOJ PORT0

    /* PASO 2: CONFIGURACION DEL SYSTEM POWER CONTROL (SPC) */
    SPC0 -> ACTIVE_CFG1  |= SPC_ACTIVE_CFG1_VREF_ENA; // HABILITACION DEL VOLTAJE DE REFERENCIA

    /* PASO 3: CONFIGURACION DEL GPIO Y PORT */
    GPIO0 -> PDDR &= ~GPIO_PDDR_PDD25_MASK; // PIN GPIO0_25 COMO ENTRADA ( SENSOR LUZ EN PLACA FRDM-MCXN236)
    PORT0 -> PCR[25] = 0; // PIN GPIO0_25 COMO ADC ( MODO ALTERNATIVO ALT0 = GPIO = ADC)

    /* PASO 4: CONFIGURACION DEL ADC */
    SYSCON -> ADC0CLKSEL = 0x01; // EL ADC USARA PLL COMO FUENTE DE RELOJ (150 MHz)
    SYSCON -> ADC0CLKDIV &= ~SYSCON_ADC0CLKDIV_HALT_MASK; // BORRA BIT HALT PARA QUE EL MICROCONTROLADOR NO SE DETENGA
    SYSCON -> ADC0CLKDIV |= 2; // 150 MHz/ (2+1) = 50 MHz  ; Fmax del ADC es de 60 MHz

    ADC0 -> CMD[0].CMDL |= 3<< ADC_CMDL_CTYPE_SHIFT; // SELECCION DEL CANAL B COMO INDEPENDIENTE (0b11)
    ADC0 -> CMD[0].CMDL |= ADC_CMDL_ALTBEN_MASK; // HABILITA EL USO DEL CANAL B
    ADC0 -> CMD[0].CMDL |= 17<<ADC_CMDL_ALTB_ADCH_SHIFT; // SELECCION DEL CANAL B_17
    ADC0 -> TCTRL[0] |= 1<<ADC_TCTRL_TCMD_SHIFT; // SELECCIONA EL CMD1 (CMD[0]) PARA CONVERSION ADC
    ADC0 -> TCTRL[0] |= ADC_TCTRL_FIFO_SEL_B_MASK; // SELECCIONA EL BUFFER FIFO1 COMO ALMACENAMIENTO DEL CANAL B
    ADC0 -> CTRL |= ADC_CTRL_ADCEN_MASK; // HABILITA EL ADC

    float Value_VDD = 0;
    uint16_t Entero=0, Flotante=0;

    while(1) {
    	Value_VDD = (Capture_ADC()*3.3)/4096;
    	Entero = Value_VDD;
    	Flotante = (Value_VDD - Entero)*100;
    	PRINTF("Vout Sensor Luz= %d.%02d \n", Entero, Flotante);
    	Delay_MS(250);
    }
}


uint16_t Capture_ADC(void){
	ADC0 -> SWTRIG |= ADC_SWTRIG_SWT0_MASK; // SE GENERA UNA PETICION DE CONVERSION ADC
	while((ADC0 -> FCTRL[1] & ADC_FCTRL_FCOUNT_MASK) == 0); // ESPERA HASTA DETECTAR UN CONTEO DE CONVERSION
	return( (ADC0 -> RESFIFO[1] & 0xFFFF)>>0x3);
}

/* FUNCIONES PARA GENERAR DELAY POR SYSTICK*/
void Delay_Init(void){
	SysTick -> CTRL = SysTick_CTRL_CLKSOURCE_Msk; // FUENTE DE RELOJ PRINCIPAL (MAIN = 150 MHz)

	Tick_us = SystemCoreClock / 1000000;
	Tick_ms = Tick_us*1000 -1;
}

void Delay_MS(uint32_t ms){
	for( ; ms>0; ms--){ // TIMEmax = (2^24)/150MHz = 111.848 ms
		SysTick -> LOAD = Tick_ms; // 150MHz/Fbase = 150MHz/1000 = 150K Tick = 150K Tick/150MHz = 1ms por cada Tick
		SysTick -> VAL = 0;
		SysTick -> CTRL |= SysTick_CTRL_ENABLE_Msk; // HABILITA SYSTICK
		while(!(SysTick -> CTRL & SysTick_CTRL_COUNTFLAG_Msk)); // ESPERA HASTA QUE VAL SEA CERO
		SysTick -> CTRL &= ~SysTick_CTRL_ENABLE_Msk; // DESHABILITA SYSTICK
	}
}
