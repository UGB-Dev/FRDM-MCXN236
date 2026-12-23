/*

    PSOne.c

*/

#include "PSOne.h"

void PSOne_Init(void){
    SPI_Init();
    /* PASO 1: CONFIGURACION DE RELOJ */
	SYSCON -> AHBCLKCTRL0 |= SYSCON_AHBCLKCTRL0_GPIO1_MASK | // HABILITA RELOJ GPIO 1
							 SYSCON_AHBCLKCTRL0_GPIO4_MASK | // HABILITA RELOJ GPIO 5
							 SYSCON_AHBCLKCTRL0_PORT1_MASK;  // HABILITA RELOJ PORT 1

	GPIO1 -> PDDR |= GPIO_PDDR_PDD16_MASK; // GPIO1_16 COMO SALIDA; ATT
	GPIO4 -> PDDR |= GPIO_PDDR_PDD0_MASK; // GPIO4_0 COMO SALIDA; ACK
    
    PSOne_ATT_H;
}

void PSOne_Capturar_Trama(uint8_t *Dat){
    PSOne_ATT_L;
    Delay_US(5);
    PSOne_Enviar(Preambulo);
    *(++Dat) = PSOne_Recibir(Capture_Mod); // Captura el modo actual del control PS1
    Delay_US(5);
    switch (Dat[0]) {
        case PSOne_Mode_Digital:
            for (uint8_t i=0; i<PSOne_NByte_Digital; i++) {
                *(Dat+i) = PSOne_Recibir(0x00);
                Delay_US(5);
            }
            break;
        
        case PSOne_Mode_Analog:
            for (uint8_t i=0; i<PSOne_NByte_Analog; i++) {
                *(Dat+i) = PSOne_Recibir(0x00);
                Delay_US(5);
            }
            break;
    }
    
    PSOne_ATT_H;
}

/*void PSOne_Enviar_MultiData(uint8_t* Dato, uint16_t Longitud){
    uint8_t* Aux = Dato;
    //SPI_CS_L();
    for (uint16_t i=0; i< Longitud; i++) {
    	SPI_Send_Byte(*(Aux++));
    }
    //SPI_CS_H();
}

uint8_t PSOne_Recibir_Char(uint8_t ADDR){
    uint8_t Data_Recibido=0;
    PSOne_ATT_L;
    Delay_US(1);
    //SPI_Enviar(ADDR);
   // SPI_Enviar(ADDR); //dummy
    SPI1 -> DATAR = ADDR;
    while(!(SPI1 -> STATR & SPI_STATR_RXNE));
    while((SPI1 -> STATR & SPI_STATR_BSY));
    SPI1 -> DATAR = 0x00;
    while(!(SPI1 -> STATR & SPI_STATR_RXNE));
    while((SPI1 -> STATR & SPI_STATR_BSY));
    PSOne_ATT_H;
    Data_Recibido = SPI1 -> DATAR;
     
    return Data_Recibido;
}*/

void PSOne_Enviar(uint8_t Data){
	uint8_t a=0;
	SPI_Send_Byte(Data, &a);
    Delay_US(10);
}

uint8_t PSOne_Recibir(uint8_t Data){
    uint8_t Captura_Dummy=0;
    SPI_Send_Byte(Data, &Captura_Dummy);
    return Captura_Dummy;
}
