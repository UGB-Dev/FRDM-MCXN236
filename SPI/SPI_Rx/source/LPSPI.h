/*
 *         LPSPI.h
 *
 *      Author: UGB_Dev
 */

#ifndef LPSPI_H_
#define LPSPI_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "MCXN236.h"
#include <stdint.h>

void SPI_Init(void);
void SPI_Send_NByte(const uint8_t* Data, uint32_t NData, uint8_t* Buffer);
void SPI_Send_Byte(uint8_t Data, uint8_t* Buffer);

#ifdef __cplusplus
}
#endif
#endif /* LPSPI_H_ */
