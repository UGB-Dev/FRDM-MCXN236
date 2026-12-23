/*
 * LPSPI.h
 *
 *  Created on: 1 dic. 2026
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
void SPI_Send_NByte(const uint8_t* Data, uint32_t NData);

#ifdef __cplusplus
}
#endif
#endif /* LPSPI_H_ */
