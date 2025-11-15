/**
	******************************************************************************
  * @file    spi_config.c
  * @author  Kyro Qu
  * @version V1.0.0
  * @date    15-November-2025
  * @brief   This file contains SPI1 init and SPI1 send or receive   .
  * @other   	
		STM32F103C8T6+AS5047P:使用结构体位域和联合体体验每一位的寄存器配置SPI
		还可以配置的0和1再次用枚举类型（enum）或则宏来封装，使其进一步抽象
  ******************************************************************************
  */

#include "spi_config.h"

void SPI1_Master_Init(void)
{

			SPI1_REG->CR1.BIT.SPE = 0;	// 关闭SPI（配置前必须先禁能）

			SPI1_REG->CR1.ALL = 0x00000000; // 清零

			// 使用位域逐项配置
			SPI1_REG->CR1.BIT.MSTR = 1;         // SPI_Mode_Master: 主模式
			SPI1_REG->CR1.BIT.BR = 1;           // SPI_BaudRatePrescaler_8: 波特率=fPCLK/8 (001b)
			SPI1_REG->CR1.BIT.CPOL = 0;         // SPI_CPOL_Low: 时钟极性低（空闲为低）
			SPI1_REG->CR1.BIT.CPHA = 1;         // SPI_CPHA_2Edge: 时钟相位=1（第二个边沿采样）
			SPI1_REG->CR1.BIT.SSM = 1;          // SPI_NSS_Soft: 软件管理NSS
			SPI1_REG->CR1.BIT.SSI = 1;          // 内部NSS高电平（主模式必须）
			SPI1_REG->CR1.BIT.DFF = 1;          // SPI_DataSize_16b: 16位数据帧格式
			SPI1_REG->CR1.BIT.LSBFIRST = 0;     // SPI_FirstBit_MSB: MSB先行
			SPI1_REG->CR1.BIT.BIDIMODE = 0;     // SPI_Direction_2Lines_FullDuplex: 双向模式关闭（全双工）
			SPI1_REG->CR1.BIT.BIDIOE = 0;       // 输出使能（在双向模式下有效，全双工时无效）


			SPI1_REG->CR2.ALL = 0x00000000;     // 配置CR2寄存器，关闭DMA和中断

			SPI1_REG->CRCPR.BIT.CRCPOLY = 7;    // 配置CRC多项式，SPI_CRCPolynomial = 7
			SPI1_REG->CR1.BIT.SPE = 1;          // 使能SPI
}


// SPI_DR 数据寄存器 待发送或者已经收到的数据写操作将，数据写到发送缓冲区；读操作将返回接收缓冲区里的数据。


// SPI_SR  TXE：发送缓冲为空，1：发送缓冲为空。
// 发送数据
void SPI1_SendData(uint16_t Data)
{
    // 等待发送缓冲区空
    while (!SPI1_REG->SR.BIT.TXE);
    
    SPI1_REG->DR.ALL = Data;  // 把数据写入DR寄存器
}

// SPI_SR  RXNE：接收缓冲非空，0：接收缓冲为空；
// 接收数据
uint16_t SPI1_ReceiveData(void)
{
    // 等待接收缓冲区非空
    while (!SPI1_REG->SR.BIT.RXNE);
    
    return SPI1_REG->DR.ALL;  // 返回接收到的数据
}