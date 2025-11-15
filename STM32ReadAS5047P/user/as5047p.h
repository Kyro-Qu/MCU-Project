/************************************************
读取AS5047P的角度(SPI1)
PA4--CS
PA5--SLK
PA6--MISO
PA7--MOSI
************************************************/
/***************************************************************************/
#ifndef __AS5047P_H
#define __AS5047P_H
#include "stdint.h"



void AS5047P_Init(void); 
uint16_t SPIx_ReadWriteByte(uint16_t byte); 
uint16_t ReadRegister(uint16_t addr); 
void WriteRegister(uint16_t addr,uint16_t data); 


#endif