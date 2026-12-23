/*

    PSOne.h

*/

#ifndef __PSOne__
#define __PSOne__

#ifdef __cplusplus
 extern "C" {
#endif

#include "MCXN236.h"
#include "LPSPI.h"
#include "Comandos.h"
#include "Delay.h"

/* COMMANDOS */


/*          
     ---------- --------- --------- ------- ----- ----------- ---------- --------- ---------
    |   PSOne  |   Data  | Command | Motor | GND | VCC(3.3V) |   ATT    |   CLK   |   ACK   |
     ---------- --------- --------- ------- ----- ----------- ---------- --------- ---------
    | MCXN236  |  MISO   |   MOSI  |   NC  | GND | VCC(3.3V) |    PC0   |   CLK   |   PC1   |
     ----------|    +    |--------- ------- ----- ----------- ---------- --------- ---------
               | PULL-UP |
                --------- 
    |          | GPIO1_2 | GPIO1_0 |   NC  |                 | GPIO1_16 | GPIO1_1 | GPIO4_0 | // Pines del mcxn236
*/

 /* PIN CONTROL PSONE
  *  _____________________________________________________________
  *  \                     |        VCC       |                  /
  *   \   DAT  COM  MOTOR  | GND   3.3V  ATT  |  CLK  NC  ACK   /
  *    \___________________|__________________|________________/
  *
  */

#define PSOne_ATT_H (GPIO1 -> PDOR |= GPIO_PDOR_PDO16_MASK)
#define PSOne_ATT_L (GPIO1 -> PDOR &= ~GPIO_PDOR_PDO16_MASK)
#define PSOne_ACK_H (GPIO4 -> PDOR |= GPIO_PDOR_PDO0_MASK)
#define PSOne_ACK_L (GPIO4 -> PDOR |= ~GPIO_PDOR_PDO0_MASK;)

void PSOne_Init(void);
uint8_t PSOne_Recibir_Char(uint8_t ADDR);
void PSOne_Capturar_Trama(uint8_t *Dat);
void PSOne_Enviar_MultiData(uint8_t* Dato, uint16_t Longitud);
void PSOne_Enviar(uint8_t Data);
uint8_t PSOne_Recibir(uint8_t Data);

#ifdef __cplusplus
 }
#endif //__PSOne__
#endif
