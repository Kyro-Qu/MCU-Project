# Register configuration chip



STM32F103C8T6+AS5047P

使用结构体位域和联合体体验每一位的寄存器配置

还可以配置的0和1再次用枚举类型（enum）或则宏来封装，使其进一步抽象





## AS5047P

SPI 接口的 AS5047P

### Chip Port

- CSn：SPI chip select (active low)
- CLK：SPI clock
- MISO：SPI master data input, slave output
- MOSI：SPI master data output, slave input
- VDDI：Power supply 3V3
- GND：Power supply Ground

下拉选择设备



### SPI Timing Diagram

uses mode=1 (CPOL=0, CPHA=1)  

![image-20251115142108264](寄存器配置芯片_Img/image-20251115142108264.png)



![image-20251115151035939](寄存器配置芯片_Img/image-20251115151035939.png)



## SPI1

### SPI1 寄存器

STM32 Reference manual from ST Website

https://www.st.com/resource/en/reference_manual/cd00171190-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf

![image-20251115163651381](寄存器配置芯片_Img/image-20251115163651381.png)



Find SPI base address  form Memory map

#### SPI1 基地址

```c
SPI1 Boundary address 0x4001 3000 - 0x4001 33FF	
```

![image-20251115164023994](寄存器配置芯片_Img/image-20251115164023994.png)

有上图可知，**SPI1的基地址为`0x40013000`**

```c
// SPI1   0x40013000

#define SPI1_BASE_ADDRESS                ((uint32_t)0x40013000)
```



检验： 通过stm32 SDK查看:	file    stm32f10x_spi.h

```c
#define PERIPH_BASE           ((uint32_t)0x40000000) /*!< Peripheral base address in the alias region */
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x10000)
#define SPI1_BASE             (APB2PERIPH_BASE + 0x3000)
#define SPI1                ((SPI_TypeDef *) SPI1_BASE)
```

1. **PERIPH_BASE** = `0x40000000`
2. **APB2PERIPH_BASE** = `0x40000000 + 0x10000` = **`0x40010000`**
3. **SPI1_BASE** = `0x40010000 + 0x3000` = **`0x40013000`**



CLOCK   APB2

https://www.st.com.cn/resource/en/datasheet/stm32f103c8.pdf

![image-20251115165657928](寄存器配置芯片_Img/image-20251115165657928.png)





#### 读写数据

Data register：Data received or to be transmitted.

Address offset: 0x0C
Reset value: 0x0000

```c
#define SPI1_BASE_ADDRESS                ((uint32_t)0x40013000)
#define SPI1_DR                    		(SPI1_BASE_ADDRESS+0x0C)
```

![image-20251115173510571](寄存器配置芯片_Img/image-20251115173510571.png)



#### 寄存器总概述

![image-20251115182742074](寄存器配置芯片_Img/image-20251115182742074.png)

```c
#define SPI1_BASE_ADDRESS    ((uint32_t)0x40013000)

#define SPI_CR1      (SPI1_BASE_ADDRESS + 0x00)  // SPI控制寄存器1
#define SPI_CR2      (SPI1_BASE_ADDRESS + 0x04)  // SPI控制寄存器2

#define SPI_SR       (SPI1_BASE_ADDRESS + 0x08)  // SPI状态寄存器
#define SPI_DR       (SPI1_BASE_ADDRESS + 0x0C)  // SPI数据寄存器

#define SPI_CRCPR    (SPI1_BASE_ADDRESS + 0x10)  // SPI CRC多项式寄存器
#define SPI_RXCRCR   (SPI1_BASE_ADDRESS + 0x14)  // SPI接收CRC寄存器
#define SPI_TXCRCR   (SPI1_BASE_ADDRESS + 0x18)  // SPI发送CRC寄存器

#define SPI_I2SCFGR  (SPI1_BASE_ADDRESS + 0x1C)  // I2S配置寄存器
#define SPI_I2SPR    (SPI1_BASE_ADDRESS + 0x20)  // I2S预分频寄存器

```



SPI_Config.h

```c
#ifndef __SPI_CONFIG_H
#define __SPI_CONFIG_H

#define SPI1_BASE_ADDRESS    ((uint32_t)0x40013000)


/*
  采用结构体位域与和联合体
既能按位域访问，也能按 16/32 位整体读写寄存器
	整体写寄存器 → CR1.ALL
	按位写寄存器 → CR1.BIT.字段
	整体读 → 看整个寄存器的原始值 ALL
*/

// =======================
// SPI_CR1 (0x00)
// =======================
typedef union {
    struct {
        uint32_t CPHA       : 1;   // 位0: 时钟相位
        uint32_t CPOL       : 1;   // 位1: 时钟极性
        uint32_t MSTR       : 1;   // 位2: 主设备选择
        uint32_t BR         : 3;   // 位5:3: 波特率控制
        uint32_t SPE        : 1;   // 位6: SPI使能
        uint32_t LSBFIRST   : 1;   // 位7: LSB优先
        uint32_t SSI        : 1;   // 位8: 内部从设备选择
        uint32_t SSM        : 1;   // 位9: 软件 NSS 管理
        uint32_t RXONLY     : 1;   // 位10: 只接收模式
        uint32_t DFF        : 1;   // 位11: 数据帧格式(0=8bit,1=16bit)
        uint32_t CRCNEXT    : 1;   // 位12: 下一个传输为 CRC
        uint32_t CRCEN      : 1;   // 位13: CRC使能
        uint32_t BIDIOE     : 1;   // 位14: 输出使能（双向模式）
        uint32_t BIDIMODE   : 1;   // 位15: 双向数据模式
        uint32_t RESERVED   : 16;  // 位31:16: 保留
    } BIT;
    uint32_t ALL;
} SPI_CR1_Type;

// =======================
// SPI_CR2 (0x04)
// =======================
typedef union {
    struct {
        uint32_t RXDMAEN    : 1;   // 位0: 接收 DMA 使能
        uint32_t TXDMAEN    : 1;   // 位1: 发送 DMA 使能
        uint32_t SSOE       : 1;   // 位2: NSS 输出使能
        uint32_t RESERVED0  : 2;   // 位4:3: 保留
        uint32_t ERRIE      : 1;   // 位5: 错误中断使能
        uint32_t RXNEIE     : 1;   // 位6: 接收缓冲非空中断使能
        uint32_t TXEIE      : 1;   // 位7: 发送缓冲空中断使能
        uint32_t RESERVED1  : 24;  // 位31:8: 保留
    } BIT;
    uint32_t ALL;
} SPI_CR2_Type;

// =======================
// SPI_SR (0x08)
// =======================
typedef union {
    struct {
        uint32_t RXNE       : 1;   // 位0: 接收缓冲非空
        uint32_t TXE        : 1;   // 位1: 发送缓冲空
        uint32_t RESERVED0  : 2;   // 位3:2: 保留
        uint32_t CRCERR     : 1;   // 位4: CRC错误
        uint32_t MODF       : 1;   // 位5: 模式故障
        uint32_t OVR        : 1;   // 位6: 溢出标志
        uint32_t BSY        : 1;   // 位7: 总线忙
        uint32_t RESERVED1   : 24;  // 位31:8: 保留
    } BIT;
    uint32_t ALL;
} SPI_SR_Type;

// =======================
// SPI_DR (0x0C)
// =======================
typedef union {
    struct {
        uint32_t DR         : 16;  // 位15:0: 数据寄存器
        uint32_t RESERVED   : 16;  // 位31:16: 保留
    } BIT;
    uint32_t ALL;
} SPI_DR_Type;

// =======================
// SPI_CRCPR (0x10)
// =======================
typedef union {
    struct {
        uint32_t CRCPOLY    : 16;  // 位15:0: CRC 多项式
        uint32_t RESERVED   : 16;  // 位31:16: 保留
    } BIT;
    uint32_t ALL;
} SPI_CRCPR_Type;

// =======================
// SPI_RXCRCR (0x14)
// =======================
typedef union {
    struct {
        uint32_t RXCRC      : 16;  // 位15:0: 接收 CRC
        uint32_t RESERVED   : 16;  // 位31:16: 保留
    } BIT;
    uint32_t ALL;
} SPI_RXCRCR_Type;

// =======================
// SPI_TXCRCR (0x18)
// =======================
typedef union {
    struct {
        uint32_t TXCRC      : 16;  // 位15:0: 发送 CRC
        uint32_t RESERVED   : 16;  // 位31:16: 保留
    } BIT;
    uint32_t ALL;
} SPI_TXCRCR_Type;

// =======================
// SPI_I2SCFGR (0x1C)
// =======================
// 参考 RM0008 节 23.5.8
typedef union {
    struct {
        uint32_t CHLEN         : 1;   // 位0: 声道长度 (0=16位,1=32位) (仅当 DATLEN=00 有效)
        uint32_t DATLEN        : 2;   // 位2:1: 数据长度 (00=16,01=24,10=32,11=禁止)
        uint32_t CKPOL         : 1;   // 位3: I2S 时钟极性 (0 = 低, 1 = 高)			
        uint32_t I2SSTD        : 2;   // 位5:4: I2S 标准选择 (00 Philips, 01 左对齐, 10 右对齐, 11 PCM)			
	      uint32_t RESERVED0     : 1;   // 位6: 保留 (硬件强制为0)		
        uint32_t PCMSYNC       : 1;   // 位7: PCM 帧同步 (0 = 短帧, 1 = 长帧)	
        uint32_t I2SCFG        : 2;   // 位9:8: I2S 配置 (00: 从设备发送, 01: 从设备接收, 10: 主设备发送, 11: 主设备接收)
        uint32_t I2SE          : 1;   // 位10: I2S 使能 (0 = 关闭, 1 = 使能)		
        uint32_t I2SMOD        : 1;   // 位11: I2S 模式选择 (0 = SPI, 1 = I2S)
        uint32_t RESERVED1		 : 20;   // 位15:12: 保留，硬件强制为0	
    } BIT;
    uint32_t ALL;
} SPI_I2SCFGR_Type;

// =======================
// SPI_I2SPR (0x20)
// =======================
// 参考 RM0008 节 23.5.9，复位值 0x0002
typedef union {
    struct {
        uint32_t I2SDIV        : 8;   // 位7:0: I2S 线性预分频 (不得为 0 或 1)
        uint32_t ODD           : 1;   // 位8: 奇系数预分频 (0: factor = I2SDIV*2, 1: factor = I2SDIV*2 +1)		
        uint32_t MCKOE         : 1;   // 位9: 主时钟输出使能 (I2S 主设备模式专用)			
        uint32_t RESERVED31_16 : 22;  // 位31:10: 保留
    } BIT;
    uint32_t ALL;
} SPI_I2SPR_Type;

// =======================
// SPI Register Block (完整)
// =======================
typedef struct {
    SPI_CR1_Type      CR1;       // 0x00 SPI控制寄存器1
    SPI_CR2_Type      CR2;       // 0x04 SPI控制寄存器2
    SPI_SR_Type       SR;        // 0x08 SPI状态寄存器
    SPI_DR_Type       DR;        // 0x0C SPI数据寄存器
    SPI_CRCPR_Type    CRCPR;     // 0x10 SPI CRC多项式寄存器
    SPI_RXCRCR_Type   RXCRCR;    // 0x14 SPI接收CRC寄存器
    SPI_TXCRCR_Type   TXCRCR;    // 0x18 SPI发送CRC寄存器
    SPI_I2SCFGR_Type  I2SCFGR;   // 0x1C I2S 配置寄存器
    SPI_I2SPR_Type    I2SPR;     // 0x20 I2S 预分频寄存器
} SPI1_TypeDef;

#define SPI1_REG ((SPI1_TypeDef *)SPI1_BASE_ADDRESS)

#endif
```

### 具体操作

#### 初始化



```c
    SPI1_REG->CR1.BIT.SPE = 0;	    // 关闭SPI（配置前必须先禁能）
```

![image-20251115212636351](寄存器配置芯片_Img/image-20251115212636351.png)

```c
SPI1_REG->CR1.ALL = 0x00000000;  // 清零
```



#### 读取与写入

数据寄存器 (Data register)：位15:0 SPI_DR[15:0] ，待发送或者已经收到的数据

```c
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
```



![image-20251115212312621](寄存器配置芯片_Img/image-20251115212312621.png)

![image-20251115212329973](寄存器配置芯片_Img/image-20251115212329973.png)





























