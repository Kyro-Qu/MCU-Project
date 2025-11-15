/************************************************
读取AS5047P的角度(SPI1)
PA4--CS
PA5--SLK
PA6--MISO
PA7--MOSI
************************************************/
/***************************************************************************/
#define SPI_CS_L  GPIO_ResetBits(GPIOA, GPIO_Pin_4)      //CS_L
#define SPI_CS_H GPIO_SetBits(GPIOA, GPIO_Pin_4)         //CS_H
/***************************************************************************/
extern void delay_s(u32 i);
#include "spi_config.h"
#include "as5047p.h"

/***************************************************************************/
void AS5047P_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	SPI_InitTypeDef  SPI_InitStructure;

	//  配置		
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE);

	// GPIO 配置	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;  //PA4--CS--推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	SPI_CS_H;
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;//PA5--CLK,PA6--MISO,PA7--MOSI,
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	
	// SPI 配置
	SPI1_Master_Init();
	
	
	
}
/***************************************************************************/
uint16_t SPIx_ReadWriteByte(uint16_t byte)
{
	SPI1_SendData(byte);
	return SPI1_ReceiveData();
}


/***************************************************************************/
uint16_t ReadRegister(uint16_t addr)
{
	uint16_t back;
	
	SPI_CS_L;
	SPIx_ReadWriteByte(addr);
	SPI_CS_H;
	delay_s(20);  //1us
	
	SPI_CS_L;
	back = SPIx_ReadWriteByte(0);
	SPI_CS_H;	
	delay_s(20);  //1us
	
	return back;
}
/***************************************************************************/
void WriteRegister(uint16_t addr,uint16_t data)
{
	SPI_CS_L;
	SPIx_ReadWriteByte(addr);
	SPI_CS_H;
	delay_s(20);  //1us
	
	SPI_CS_L;
	SPIx_ReadWriteByte(data);
	SPI_CS_H;
	delay_s(20);  //1us
}
/***************************************************************************/

