#define T_Carrier_SLAVE_ADDRESS  0x70
#define MLX90614 0xB4

#define TCA9544A_ADDR 	0x70


//**** MLX60614 Ram ****//
#define Ta				0x06
#define Tobj1			0x07
#define Tobj2			0x08
#define Fcty_Em_CMD		0x04
#define Fcty_Em_DATA	0x0F



//**** MLX60614 eep ****//
#define Em_eep_CMD	0x24  // 0x04
#define Em_data_CMD	0x2F  // 0x0F


#define HIBYTE(value)             ((unsigned char)((value) / 0x100))
#define LOBYTE(value)             ((unsigned char)(value))

#define 	NY1EEPROM_ADDRESS	0xA2
#define 	Start_Addr	0xFA //0x00

#define 	VenturaID_ADDRESS	0xA4
#define 	VD_Start_Addr		0xFA //0x61

#define _HIGH    1
#define _LOW     0

#define I2C_ACKNOWLEDGE        	_LOW
#define I2C_NON_ACKNOWLEDGE    _HIGH

#define	I2C_WRITE	0
#define	I2C_READ	1

#define MAX77348A	0xD0 //0x68 Slave Addr
#define MAX77348B   0xD8 //0x6C Slave Addr
#define MAX77348C	0xDC //0x6E Slave Addr

#define TCA9555		0x46 // 0x23 Slave Addr
#define TCA_Port0_IN	0x00
#define TCA_Port1_IN	0x01
#define TCA_Port0_OUT	0x02
#define TCA_Port1_OUT	0x03
#define Config_PORT0 	0x06
#define Config_PORT1 	0x07


#define BIT0  	0x01
#define BIT1  	0x02
#define BIT2    0x04
#define BIT3    0x08
#define BIT4    0x10
#define BIT5    0x20
#define BIT6    0x40
#define BIT7    0x80
#define BIT8    0x0100
#define BIT9    0x0200
#define BIT10   0x0400
#define BIT11   0x0800
#define BIT12   0x1000
#define BIT13   0x2000
#define BIT14   0x4000
#define BIT15   0x8000

unsigned char i2c_MLXStart(void);
void i2c_MLXStop(void);
unsigned char i2c_MLXSendByte(unsigned char value);
unsigned char i2c_MLXMasterStart(unsigned char direct, unsigned char addr);
unsigned char i2c_MLXReceiveByte(unsigned char ack);
//extern void MLX_I2C_Read(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count);
extern unsigned char MLX_I2C_Read(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count);
extern void MLX_I2C_Write(unsigned char slaveAddr, unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen);


unsigned char EXT_i2c_MLXStart(void);
void EXT_i2c_MLXStop(void);
unsigned char EXT_i2c_MLXSendByte(unsigned char value);
unsigned char EXT_i2c_MLXMasterStart(unsigned char direct, unsigned char addr);
unsigned char EXT_i2c_MLXReceiveByte(unsigned char ack);
//extern void MLX_I2C_Read(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count);
extern unsigned char EXT_MLX_I2C_Read(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count);
extern void EXT_MLX_I2C_Write(unsigned char slaveAddr, unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen);

/*unsigned char MLX_I2C_Read_EEPROM(unsigned char dev, unsigned char reg, unsigned char *buf);*/



unsigned char ET_RDV_i2c_Start(void);
void ET_RDV_i2c_Stop(void);
unsigned char ET_RDV_i2c_SendByte(unsigned char value);
unsigned char ET_RDV_i2c_MasterStart(unsigned char direct, unsigned char addr);
unsigned char ET_RDV_i2c_ReceiveByte(unsigned char ack);
void ET_RDV_UTIL_SeqRead(unsigned char deviceID,unsigned char addr, unsigned char *buffer, unsigned char count);
void ET_RDV_UTIL_SeqWrite(unsigned char slaveAddr,unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen);
void ET_RDV_Send_DPRedirveEn(void);


unsigned char i2c_Start(void);
void i2c_Stop(void);
unsigned char i2c_SendByte(unsigned char value);
unsigned char i2c_MasterStart(unsigned char direct, unsigned char addr);
unsigned char i2c_ReceiveByte(unsigned char ack);
void UTIL_SeqRead(unsigned char deviceID,unsigned char addr, unsigned char *buffer, unsigned char count);
void UTIL_SeqWrite(unsigned char slaveAddr,unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen);
void Send_DPRedirveEn(void);

bool TCA9544A_Sel_CH(uint8_t channel);



void i2c_24AA025_Start(void);
void i2c_24AA025_Stop(void);
unsigned char i2c_24AA025_ReceiveByte(unsigned char ack);
unsigned char i2c_24AA025_SendByte(unsigned char value);
extern void rm24AA025_SequensRead(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count);
void rm24AA025_SelecRead(unsigned char deviceID, unsigned char addr, unsigned char *buffer);
void rm24AA025_PageWrite(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count);

unsigned char i2c_MasterStart_Scan(unsigned char direct, unsigned char addr);
unsigned char I2C_SlaveScan(void);


void BUBO_WRITE(unsigned char Volt);
void TCA9555_INIT(void);
void TCA9555_CONTROL(unsigned char port);

/* *****************************************************************************
 End of File
 */
