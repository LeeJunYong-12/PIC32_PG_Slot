#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "app.h"
#include "io_define.h"
#include "Delay_control.h"
#include "ExternalControl.h"
#include "SocketCommu.h"
#include "I2C.h"

////////////////////////////////////////////////////////////////////////////////////
////////////////////////////// MLX TEMP SENSOR1  ///////////////////////////////////
#if 0
#endif

// CPU 클록에 맞게 수정하세요 (예: 200MHz)
#define CPU_CLOCK_HZ           200000000UL
#define CORE_TIMER_FREQ        (CPU_CLOCK_HZ / 2)       // Core Timer는 CPU의 절반
#define TICKS_PER_MICROSECOND  (CORE_TIMER_FREQ / 1000000UL)

uint32_t micros(void)
{
    uint32_t ticks = _CP0_GET_COUNT();
    return ticks / TICKS_PER_MICROSECOND;
}

#define MLX_TIMEOUT_US   2000   // 최대 2ms 타임아웃 (필요시 조정)


unsigned char i2c_MLXStart(void)
{
	TEMP_SDA_HIGH;
	delay_u(9);
	TEMP_SCL_HIGH;
	delay_u(9);
	TEMP_SDA_LOW;
	delay_u(9);
	TEMP_SCL_LOW;
	delay_u(9);		
	
	return 1;
}

void i2c_MLXStop(void)
{ 
	TEMP_SCL_LOW;
	delay_u(9);
	TEMP_SDA_LOW;
	delay_u(9);
	TEMP_SCL_HIGH;
	delay_u(9);
	TEMP_SDA_HIGH;
	delay_u(9);		
}

unsigned char i2c_MLXSendByte(unsigned char value)
{
	unsigned char i;
	unsigned char result;

	//UART1_printf("MLXSendByte1 : 0x%02X\r\n", value);

	for(i=0; i<8; i++) // Send data via i2c pin
	{ 
		if(value&BIT7)
			TEMP_SDA_HIGH;
		else
			TEMP_SDA_LOW;

		delay_u(12);
		TEMP_SCL_HIGH;
		delay_u(12);
		TEMP_SCL_LOW;
		delay_u(12);
		value<<=1;
	}
	TEMP_SCL_LOW;
	
	TEMP_SDA_HIGH;
	TEMP_SDA_READ_SET;
	delay_u(12);
	TEMP_SCL_HIGH;
	if(TEMP_SDA_READ)
		result=1;
	else
		result=0;
	delay_u(12);	
	TEMP_SCL_LOW;
	delay_u(12);

	TEMP_SDA_OUT_SET;
	
	return result;
}

unsigned char i2c_MLXReceiveByte(unsigned char ack)
{
	unsigned char i;
	unsigned char value=0;

	TEMP_SDA_READ_SET;
	delay_u(12);

	for (i=0; i<8; i++)
	{ 
		value<<=1;
		TEMP_SCL_HIGH;
		delay_u(12);
		if (TEMP_SDA_READ)
			value|=BIT0;
		delay_u(12);
		TEMP_SCL_LOW;
		delay_u(12);
	}

	TEMP_SDA_OUT_SET;
	TEMP_SDA_LOW;
	delay_u(12);
	
	if(ack)	{TEMP_SDA_LOW;}
	else	{TEMP_SDA_HIGH;}
	delay_u(12);
	TEMP_SCL_HIGH;
	delay_u(12);
	TEMP_SCL_LOW;
	delay_u(12);

	return value;  	
}

unsigned char i2c_MLXMasterStart(unsigned char direct, unsigned char addr)
{ 
	unsigned char retry=3;

	if(direct==I2C_READ) // Set I2C direction bit.
		addr|=BIT0;
	else
		addr&=~BIT0;

	while(retry--)
	{ 
		if(i2c_MLXStart()==0)
			continue;

		if(i2c_MLXSendByte(addr)==I2C_ACKNOWLEDGE) // send address success
			return TRUE;
		delay_u(12);
	
	}
	i2c_MLXStop();
	return 0;
}

// 안전한 I2C 읽기 (타임아웃 포함)
unsigned char MLX_I2C_Read(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count)
{
    unsigned short int retry = 3;
    unsigned char slaveAddr = deviceID;
    unsigned char status = 1; // 0=성공, 1=실패

    while (retry--)
    {
        uint32_t start_us = micros();

		if (i2c_MLXMasterStart(I2C_WRITE, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;
		if (i2c_MLXSendByte(addr)==I2C_NON_ACKNOWLEDGE)
			continue;
		if (i2c_MLXMasterStart(I2C_READ, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;

        // 데이터 수신
        while (count)
        {
            // 타임아웃 체크
            if ((micros() - start_us) > MLX_TIMEOUT_US) {
                break;
            }

            count--;
            *buffer = i2c_MLXReceiveByte(count > 0 ? 1 : 0); // 마지막 바이트는 NACK
            buffer++;
        }

        delay_u(12);
        status = 0; // 성공
        break;
    }

    TEMP_SDA_OUT_SET;
    i2c_MLXStop();

    return status;
}


void MLX_I2C_Write(unsigned char slaveAddr,unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen)
{
	i2c_MLXMasterStart(I2C_WRITE, slaveAddr);
	i2c_MLXSendByte(Index);

	while(ucBufLen--) // loop of writting data
	{
		i2c_MLXSendByte(*pBuf);
		pBuf++; // next byte pointer
	} // while

	i2c_MLXStop();
}

#if 0
#endif

//////////////////////////////EXTENAL MLX TEMP SENSOR1  ///////////////////////////////////
unsigned char EXT_i2c_MLXStart(void)
{
	EXT_TEMP_I2C_SDA_HIGH;
	delay_u(9);
	EXT_TEMP_I2C_SCL_HIGH;
	delay_u(9);
	EXT_TEMP_I2C_SDA_LOW;
	delay_u(9);
	EXT_TEMP_I2C_SCL_LOW;
	delay_u(9);		
	
	return 1;
}

void EXT_i2c_MLXStop(void)
{ 
	EXT_TEMP_I2C_SCL_LOW;
	delay_u(9);
	EXT_TEMP_I2C_SDA_LOW;
	delay_u(9);
	EXT_TEMP_I2C_SCL_HIGH;
	delay_u(9);
	EXT_TEMP_I2C_SDA_HIGH;
	delay_u(9);		
}

unsigned char EXT_i2c_MLXSendByte(unsigned char value)
{
	unsigned char i;
	unsigned char result;

	//UART1_printf("MLXSendByte1 : 0x%02X\r\n", value);

	for(i=0; i<8; i++) // Send data via i2c pin
	{ 
		if(value&BIT7)
			EXT_TEMP_I2C_SDA_HIGH;
		else
			EXT_TEMP_I2C_SDA_LOW;

		delay_u(12);
		EXT_TEMP_I2C_SCL_HIGH;
		delay_u(12);
		EXT_TEMP_I2C_SCL_LOW;
		delay_u(12);
		value<<=1;
	}
	EXT_TEMP_I2C_SCL_LOW;
	
	EXT_TEMP_I2C_SDA_HIGH;
	EXT_TEMP_I2C_SDA_INPUT;
	delay_u(12);
	EXT_TEMP_I2C_SCL_HIGH;
	if(EXT_TEMP_I2C_SDA_READ)
		result=1;
	else
		result=0;
	delay_u(12);	
	EXT_TEMP_I2C_SCL_LOW;
	delay_u(12);

	EXT_TEMP_I2C_SDA_OUTPUT;
	
	return result;
}

unsigned char EXT_i2c_MLXReceiveByte(unsigned char ack)
{
	unsigned char i;
	unsigned char value=0;

	EXT_TEMP_I2C_SDA_INPUT;
	delay_u(12);

	for (i=0; i<8; i++)
	{ 
		value<<=1;
		EXT_TEMP_I2C_SCL_HIGH;
		delay_u(12);
		if (EXT_TEMP_I2C_SDA_READ)
			value|=BIT0;
		delay_u(12);
		EXT_TEMP_I2C_SCL_LOW;
		delay_u(12);
	}

	EXT_TEMP_I2C_SDA_OUTPUT;
	EXT_TEMP_I2C_SDA_LOW;
	delay_u(12);
	
	if(ack)	{EXT_TEMP_I2C_SDA_LOW;}
	else	{EXT_TEMP_I2C_SDA_HIGH;}
	delay_u(12);
	EXT_TEMP_I2C_SCL_HIGH;
	delay_u(12);
	EXT_TEMP_I2C_SCL_LOW;
	delay_u(12);

	return value;  	
}

unsigned char EXT_i2c_MLXMasterStart(unsigned char direct, unsigned char addr)
{ 
	unsigned char retry=3;

	if(direct==I2C_READ) // Set I2C direction bit.
		addr|=BIT0;
	else
		addr&=~BIT0;

	while(retry--)
	{ 
		if(EXT_i2c_MLXStart()==0)
			continue;

		if(EXT_i2c_MLXSendByte(addr)==I2C_ACKNOWLEDGE) // send address success
			return TRUE;
		delay_u(12);
	
	}
	EXT_i2c_MLXStop();
	return 0;
}

// 안전한 I2C 읽기 (타임아웃 포함)
unsigned char EXT_MLX_I2C_Read(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count)
{
    unsigned short int retry = 3;
    unsigned char slaveAddr = deviceID;
    unsigned char status = 1; // 0=성공, 1=실패

    while (retry--)
    {
        uint32_t start_us = micros();

		if (EXT_i2c_MLXMasterStart(I2C_WRITE, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;
		if (EXT_i2c_MLXSendByte(addr)==I2C_NON_ACKNOWLEDGE)
			continue;
		if (EXT_i2c_MLXMasterStart(I2C_READ, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;

        // 데이터 수신
        while (count)
        {
            // 타임아웃 체크
            if ((micros() - start_us) > MLX_TIMEOUT_US) {
                break;
            }

            count--;
            *buffer = EXT_i2c_MLXReceiveByte(count > 0 ? 1 : 0); // 마지막 바이트는 NACK
            buffer++;
        }

        delay_u(12);
        status = 0; // 성공
        break;
    }

    EXT_TEMP_I2C_SDA_OUTPUT;
    EXT_i2c_MLXStop();

    return status;
}

/*unsigned char MLX_I2C_Read_EEPROM(unsigned char dev, unsigned char reg, unsigned char *buf)
{
    // 1) Start + Write Address
    EXT_i2c_MLXStart();

    if (EXT_i2c_MLXSendByte(dev) != 0) return 1;       // 0xB4
    if (EXT_i2c_MLXSendByte(reg) != 0) return 1;            // EEPROM address

    // 2) Repeated Start (중요!!)
    EXT_TEMP_I2C_SDA_HIGH;
    EXT_TEMP_I2C_SCL_HIGH;
    delay_u(5);
    EXT_TEMP_I2C_SDA_LOW;
    delay_u(5);
    EXT_TEMP_I2C_SCL_LOW;

    // 3) Read Address
    if (EXT_i2c_MLXSendByte((dev) | 1) != 0) return 1; // 0xB5

    // 4) Read 3 bytes (LSB / MSB / PEC)
    buf[0] = EXT_i2c_MLXReceiveByte(1);
    buf[1] = EXT_i2c_MLXReceiveByte(1);
    buf[2] = EXT_i2c_MLXReceiveByte(0);

    EXT_i2c_MLXStop();
    return 0;
}*/



void EXT_MLX_I2C_Write(unsigned char slaveAddr,unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen)
{
	EXT_i2c_MLXMasterStart(I2C_WRITE, slaveAddr);
	EXT_i2c_MLXSendByte(Index);

	while(ucBufLen--) // loop of writting data
	{
		EXT_i2c_MLXSendByte(*pBuf);
		pBuf++; // next byte pointer
	} // while

	EXT_i2c_MLXStop();
}

#if 0
#endif

////////////////////////////// master iic driver 2 carrier ID check  ///////////////////////////////////
unsigned char ET_RDV_i2c_Start(void)
{

	ET_RDV_I2C_SDA_HIGH;
	delay_u(3);
	ET_RDV_I2C_SCL_HIGH;
	delay_u(3);
	ET_RDV_I2C_SDA_LOW;
	delay_u(9);
	ET_RDV_I2C_SCL_LOW;
	delay_u(9);

	return 1;
}

void ET_RDV_i2c_Stop(void)
{

	ET_RDV_I2C_SCL_LOW;
	delay_u(9);
	ET_RDV_I2C_SDA_LOW;
	delay_u(9);
	ET_RDV_I2C_SCL_HIGH;
	delay_u(9);
	ET_RDV_I2C_SDA_HIGH;
	delay_u(9);

}

//============================================
unsigned char ET_RDV_i2c_SendByte(unsigned char value)
{
	unsigned char i;
	unsigned char result;

	for (i=0; i<8; i++) // Send data via i2c pin
	{
		if (value&BIT7)
			ET_RDV_I2C_SDA_HIGH;
		else
			ET_RDV_I2C_SDA_LOW;

		delay_u(10);
		ET_RDV_I2C_SCL_HIGH;
		delay_u(10);
		ET_RDV_I2C_SCL_LOW;
		value<<=1;
	}
	ET_RDV_I2C_SCL_LOW;
	ET_RDV_I2C_SDA_HIGH;
	ET_RDV_I2C_SDA_INPUT; 
	delay_u(5);

	ET_RDV_I2C_SCL_HIGH;
	delay_u(9);//Nop();Nop();Nop();
	if(ET_RDV_I2C_SDA_READ)
		result=1;
	else// if(!(Is_SDAPin()))
		result=0;

	ET_RDV_I2C_SCL_LOW;
	delay_u(10);

	ET_RDV_I2C_SDA_OUTPUT;//mPORTCSetPinsDigitalOut(BIT_3);

	return result;
}

unsigned char ET_RDV_i2c_MasterStart(unsigned char direct, unsigned char addr)
{
	unsigned char retry=3;
	unsigned char ret;

	if (direct==I2C_READ) // Set I2C direction bit.
		addr|=BIT0;
	else{
		addr&=~BIT0;
	}

    while (retry--)
    {
        if (ET_RDV_i2c_Start() == 0)
        {
            ET_RDV_i2c_Stop();
            delay_u(10);
            continue;
        }

        ret = ET_RDV_i2c_SendByte(addr);
        if (ret == I2C_ACKNOWLEDGE){
			
        	//i2c_Stop1();
        	delay_u(10);
            return TRUE;
        }
    }

	return FALSE;
}

//============================================
unsigned char ET_RDV_i2c_ReceiveByte(unsigned char ack)
{
	unsigned char i;
	unsigned char value=0;

	ET_RDV_I2C_SDA_INPUT;
	delay_u(20);

	for (i=0; i<8; i++)
	{ 
		value<<=1;
		ET_RDV_I2C_SCL_HIGH;
		delay_u(20);
		if (ET_RDV_I2C_SDA_READ)
			value|=BIT0;
		delay_u(20);
		ET_RDV_I2C_SCL_LOW;
		delay_u(20);
	}

	ET_RDV_I2C_SDA_OUTPUT;
	ET_RDV_I2C_SDA_LOW;
	delay_u(20);
	
	if(ack)	{ET_RDV_I2C_SDA_LOW;}
	else	{ET_RDV_I2C_SDA_HIGH;}
	delay_u(20);
	ET_RDV_I2C_SCL_HIGH;
	delay_u(20);
	ET_RDV_I2C_SCL_LOW;
	delay_u(20);

	return value;
}


void ET_RDV_UTIL_SeqRead(unsigned char deviceID,unsigned char addr, unsigned char *buffer, unsigned char count)
{
    unsigned short int retry = 3;
    unsigned char slaveAddr = deviceID;
    unsigned char status = 1; // 0=성공, 1=실패

    while (retry--)
    {
        uint32_t start_us = micros();

		if (ET_RDV_i2c_MasterStart(I2C_WRITE, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;
		if (ET_RDV_i2c_SendByte(addr)==I2C_NON_ACKNOWLEDGE)
			continue;
		if (ET_RDV_i2c_MasterStart(I2C_READ, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;

        // 데이터 수신
        while (count)
        {
            // 타임아웃 체크
            if ((micros() - start_us) > 2000) {
                break;
            }

            count--;
            *buffer = ET_RDV_i2c_ReceiveByte(count > 0 ? 1 : 0); // 마지막 바이트는 NACK
            buffer++;
        }

        delay_u(20);
        status = 0; // 성공
        break;
    }

    ET_RDV_I2C_SDA_OUTPUT;
    ET_RDV_i2c_Stop();
}


void ET_RDV_UTIL_SeqWrite(unsigned char slaveAddr,unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen)
{
	unsigned char ucDummy; // loop dummy

	// NVR_WRITE_ENABLE();
	//EEP_WP_LOW;
	ucDummy = 3;
	while(ucDummy--)
	{
		if(ET_RDV_i2c_MasterStart(I2C_WRITE, slaveAddr)==I2C_ACKNOWLEDGE){
		    //printf("TI eDP OK\n\r");
			continue;
		}
		if (ET_RDV_i2c_SendByte(Index) == I2C_NON_ACKNOWLEDGE) // check non-acknowledge
			continue;


		while(ucBufLen--) // loop of writting data
		{
			ET_RDV_i2c_SendByte(*pBuf); // send byte
			pBuf++; // next byte pointer
		} // while
		break;
	} // while

	ET_RDV_i2c_Stop();
	//EEP_WP_HIGH;

}

void ET_RDV_Send_DPRedirveEn(void)
{
	unsigned char temp[2];
	temp[0]= 0x7B; // 0000 1011
	ET_RDV_UTIL_SeqWrite(0x0E,0x02, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x05, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x08, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x0B, temp, 1);

	temp[0]=0x04; //DP_Set_Val; // 0000 1011
	ET_RDV_UTIL_SeqWrite(0x0E,0x03, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x06, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x09, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x0C, temp, 1);
}

#if 0
#endif

unsigned char i2c_Start(void)
{

	REDRIVER_I2C_SDA_HIGH;
	delay_u(3);
	REDRIVER_I2C_SCL_HIGH;
	delay_u(3);
	REDRIVER_I2C_SDA_LOW;
	delay_u(9);
	REDRIVER_I2C_SCL_LOW;
	delay_u(9);

	return 1;
}

void i2c_Stop(void)
{

	REDRIVER_I2C_SCL_LOW;
	delay_u(9);
	REDRIVER_I2C_SDA_LOW;
	delay_u(9);
	REDRIVER_I2C_SCL_HIGH;
	delay_u(9);
	REDRIVER_I2C_SDA_HIGH;
	delay_u(9);

}

//============================================
unsigned char i2c_SendByte(unsigned char value)
{
	unsigned char i;
	unsigned char result;

	for (i=0; i<8; i++) // Send data via i2c pin
	{
		if (value&BIT7)
			REDRIVER_I2C_SDA_HIGH;
		else
			REDRIVER_I2C_SDA_LOW;

		delay_u(10);
		REDRIVER_I2C_SCL_HIGH;
		delay_u(10);
		REDRIVER_I2C_SCL_LOW;
		value<<=1;
	}
	REDRIVER_I2C_SCL_LOW;
	REDRIVER_I2C_SDA_HIGH;
	REDRIVER_I2C_SDA_INPUT; 
	delay_u(5);

	REDRIVER_I2C_SCL_HIGH;
	delay_u(9);//Nop();Nop();Nop();
	if(REDRIVER_I2C_SDA_READ)
		result=1;
	else// if(!(Is_SDAPin()))
		result=0;

	REDRIVER_I2C_SCL_LOW;
	delay_u(10);

	REDRIVER_I2C_SDA_OUTPUT;//mPORTCSetPinsDigitalOut(BIT_3);

	return result;
}

/*unsigned char i2c_MasterStart(unsigned char direct, unsigned char addr)
{
	unsigned char retry=3;

	if (direct==I2C_READ) // Set I2C direction bit.
		addr|=BIT0;
	else
		addr&=~BIT0;

	while (retry--)
	{
		if (i2c_Start()==0)
			continue;

		if (i2c_SendByte(addr)==I2C_ACKNOWLEDGE) // send address success
			return TRUE;
		i2c_Stop();
		delay_u(1);

	}
	return 0;
}*/

unsigned char i2c_MasterStart(unsigned char direct, unsigned char addr)
{ 
	unsigned char retry=3;
	unsigned char ret;

	if (direct==I2C_READ) // Set I2C direction bit.
		addr|=BIT0;
	else{
		addr&=~BIT0;
	}

    while (retry--)
    {
        if (i2c_Start() == 0)
        {
            i2c_Stop();
            delay_u(10);
            continue;
        }

        ret = i2c_SendByte(addr);
        if (ret == I2C_ACKNOWLEDGE){
			
        	//i2c_Stop1();
        	delay_u(10);
            return TRUE;
        }
    }

	return FALSE;
}


//============================================
unsigned char i2c_ReceiveByte(unsigned char ack)
{
	unsigned char i;
	unsigned char value=0;

	REDRIVER_I2C_SDA_INPUT;
	delay_u(20);

	for (i=0; i<8; i++)
	{ 
		value<<=1;
		REDRIVER_I2C_SCL_HIGH;
		delay_u(20);
		if (REDRIVER_I2C_SDA_READ)
			value|=BIT0;
		delay_u(20);
		REDRIVER_I2C_SCL_LOW;
		delay_u(20);
	}

	REDRIVER_I2C_SDA_OUTPUT;
	REDRIVER_I2C_SDA_LOW;
	delay_u(20);
	
	if(ack)	{REDRIVER_I2C_SDA_LOW;}
	else	{REDRIVER_I2C_SDA_HIGH;}
	delay_u(20);
	REDRIVER_I2C_SCL_HIGH;
	delay_u(20);
	REDRIVER_I2C_SCL_LOW;
	delay_u(20);

	return value;  	
}

void UTIL_SeqRead(unsigned char deviceID,unsigned char addr, unsigned char *buffer, unsigned char count)
{
    unsigned short int retry = 3;
    unsigned char slaveAddr = deviceID;
    unsigned char status = 1; // 0=성공, 1=실패

    while (retry--)
    {
        uint32_t start_us = micros();

		if (i2c_MasterStart(I2C_WRITE, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;
		if (i2c_SendByte(addr)==I2C_NON_ACKNOWLEDGE)
			continue;
		if (i2c_MasterStart(I2C_READ, slaveAddr)==I2C_ACKNOWLEDGE)
			continue;

        // 데이터 수신
        while (count)
        {
            // 타임아웃 체크
            if ((micros() - start_us) > 2000) {
                break;
            }

            count--;
            *buffer = i2c_ReceiveByte(count > 0 ? 1 : 0); // 마지막 바이트는 NACK
            buffer++;
        }

        delay_u(20);
        status = 0; // 성공
        break;
    }

    REDRIVER_I2C_SDA_OUTPUT;
    i2c_Stop();

    //return status;
}

void UTIL_SeqWrite(unsigned char slaveAddr,unsigned char Index, unsigned char *pBuf, unsigned char ucBufLen)
{
	unsigned char ucDummy; // loop dummy

	// NVR_WRITE_ENABLE();
	//EEP_WP_LOW;
	ucDummy = 3;
	while(ucDummy--)
	{
		if(i2c_MasterStart(I2C_WRITE, slaveAddr)==I2C_ACKNOWLEDGE){
		    //printf("TI eDP OK\n\r");
			continue;
		}
		if (i2c_SendByte(Index) == I2C_NON_ACKNOWLEDGE) // check non-acknowledge
			continue;


		while(ucBufLen--) // loop of writting data
		{
			i2c_SendByte(*pBuf); // send byte
			pBuf++; // next byte pointer
		} // while
		break;
	} // while

	i2c_Stop();
	//EEP_WP_HIGH;

}


void Send_DPRedirveEn(void)
{
	unsigned char temp[2];
	temp[0]= GlobalSetting1.Re_Temp[0]; //temp[0]= 0x7B; // 0000 1011
	UTIL_SeqWrite(0x06,0x02, temp, 1);
	UTIL_SeqWrite(0x06,0x05, temp, 1);
	UTIL_SeqWrite(0x06,0x08, temp, 1);
	UTIL_SeqWrite(0x06,0x0B, temp, 1);

	temp[0]= GlobalSetting1.Re_Temp[1]; //temp[0]=0x04; //DP_Set_Val; // 0000 1011
	UTIL_SeqWrite(0x06,0x03, temp, 1);
	UTIL_SeqWrite(0x06,0x06, temp, 1);
	UTIL_SeqWrite(0x06,0x09, temp, 1);
	UTIL_SeqWrite(0x06,0x0C, temp, 1);
}

void ET_DPRedirveEn(void)
{
	unsigned char temp[2];
	temp[0]= GlobalSetting1.Re_Temp[2]; //temp[0]= 0x7B; // 0000 1011
	ET_RDV_UTIL_SeqWrite(0x0E,0x02, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x05, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x08, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x0B, temp, 1);

	temp[0]= GlobalSetting1.Re_Temp[3]; //temp[0]=0x04; //DP_Set_Val; // 0000 1011
	ET_RDV_UTIL_SeqWrite(0x0E,0x03, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x06, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x09, temp, 1);
	ET_RDV_UTIL_SeqWrite(0x0E,0x0C, temp, 1);
}

bool TCA9544A_Sel_CH(uint8_t channel) {
    if(channel>3) return false;

    uint8_t cmd = 0b100; // B2=1
    switch(channel) {
        case 0: cmd |= 0b00; break;
        case 1: cmd |= 0b01; break;
        case 2: cmd |= 0b10; break;
        case 3: cmd |= 0b11; break;
    }

    i2c_Start();
    if(i2c_SendByte(TCA9544A_ADDR <<1)) { i2c_Stop(); return false; }
    if(i2c_SendByte(cmd)) { i2c_Stop(); return false; }
    i2c_Stop();
    return true;
}


#if 0
#endif

//============================================
//============================================
void i2c_24AA025_Start(void)
{
	REDRIVER_I2C_SCL_LOW;
	REDRIVER_I2C_SDA_LOW;

	REDRIVER_I2C_SDA_HIGH;
	delay_u(4);
	REDRIVER_I2C_SCL_HIGH;

	delay_u(4);
	REDRIVER_I2C_SDA_LOW;
	delay_u(4);
	REDRIVER_I2C_SCL_LOW;
	delay_u(4);
}

//=============================================
// Setup i2c Stop condition
void i2c_24AA025_Stop(void)
{ // SCL=L, SDA=L, Stop condition.

	REDRIVER_I2C_SCL_LOW;
	REDRIVER_I2C_SDA_LOW;

	delay_u(4);
	REDRIVER_I2C_SCL_HIGH;
	delay_u(4);
	REDRIVER_I2C_SDA_HIGH;
	delay_u(4);
}

unsigned char i2c_24AA025_ReceiveByte(unsigned char ack)
{
	unsigned char i = 0;
	unsigned char value = 0;

	REDRIVER_I2C_SDA_INPUT; //mPORTCSetPinsDigitalIn(BIT_3); // SDA INPUT
	delay_u(5);

	for (i = 0; i < 8; i++)
	{
		value <<= 1;
		REDRIVER_I2C_SDA_HIGH;
		delay_u(3);
		REDRIVER_I2C_SCL_HIGH;
		delay_u(3);
		if (REDRIVER_I2C_SDA_READ)
			value |= BIT0;
		REDRIVER_I2C_SCL_LOW;
		delay_u(3);
	}
	REDRIVER_I2C_SDA_OUTPUT;//mPORTCSetPinsDigitalOut(BIT_3);

	if (ack)
		REDRIVER_I2C_SDA_LOW;
	else
		REDRIVER_I2C_SDA_HIGH;

	delay_u(3);

	REDRIVER_I2C_SCL_HIGH;
	delay_u(3);

	REDRIVER_I2C_SCL_LOW;

	return value;
}

unsigned char i2c_24AA025_SendByte(unsigned char value)
{
	unsigned char i = 0;
	unsigned char result = 0;

	for (i = 0 ; i < 8 ; i++) // Send data via i2c pin
	{
		if (value & 0x80)
			REDRIVER_I2C_SDA_HIGH;
		else
			REDRIVER_I2C_SDA_LOW;

		delay_u(4);
		REDRIVER_I2C_SCL_HIGH;
		delay_u(4);
		REDRIVER_I2C_SCL_LOW;
		value<<=1;
	}

	REDRIVER_I2C_SCL_LOW;
	REDRIVER_I2C_SDA_HIGH;
	REDRIVER_I2C_SDA_READ; //mPORTCSetPinsDigitalIn(BIT_3); // SDA INPUT
	delay_u(4);

	REDRIVER_I2C_SCL_HIGH;

	if(REDRIVER_I2C_SDA_READ)
		result=1;
	else
		result=0;

	REDRIVER_I2C_SCL_LOW;
	delay_u(4);

	REDRIVER_I2C_SDA_OUTPUT;//mPORTCSetPinsDigitalOut(BIT_3);

	return result;
}


void rm24AA025_SequensRead(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count)
{
	unsigned char i = 0;
	unsigned char temp[12];

	unsigned char j;

	i2c_24AA025_Start();
	deviceID += I2C_WRITE;
	i2c_24AA025_SendByte(deviceID);
	i2c_24AA025_SendByte(addr);

	i2c_24AA025_Start();

	deviceID += I2C_READ;
	i2c_24AA025_SendByte(deviceID);

	for(i = 0 ; i < count - 1; i++)
	{
		temp[i] = i2c_24AA025_ReceiveByte(1);
	}
	temp[i] = i2c_24AA025_ReceiveByte(0);

	i2c_24AA025_Stop();

    for(j=0; j<6; j++){
		buffer[2*j] = (temp[j] & 0xF0) >> 4;
		buffer[2*j+1] = (temp[j] & 0x0F);

		if(buffer[2*j] < 10) 	buffer[2*j] = buffer[2*j] + 0x30;
		else 					buffer[2*j] = buffer[2*j] + 0x37;
	    if(buffer[2*j+1] < 10) 	buffer[2*j+1] = buffer[2*j+1] + 0x30;
        else				 	buffer[2*j+1] = buffer[2*j+1] + 0x37;
    }

	printf("f_CARRIER Sequens READ DATA\r\n");
	for(i = 0; i < count ; i++)
	{
		printf("0x%02X, ", buffer[i]);
	}
	printf("\n\r");

}


void rm24AA025_SelecRead(unsigned char deviceID, unsigned char addr, unsigned char *buffer)
{
	i2c_24AA025_Start();

	deviceID += I2C_WRITE;

	i2c_24AA025_SendByte(deviceID);

	i2c_24AA025_SendByte(addr);

	i2c_24AA025_Start();

	deviceID += I2C_READ;
	i2c_24AA025_SendByte(deviceID);

	buffer[0] = i2c_24AA025_ReceiveByte(0);

	i2c_24AA025_Stop();

	printf("f_CARRIER Selec READ DATA -> 0x%x(addr : )\r\n", buffer[0], addr);
}

void rm24AA025_PageWrite(unsigned char deviceID, unsigned char addr, unsigned char *buffer, unsigned char count)
{
	unsigned char i = 0;

	for(i = 0 ; i < count  ; i++)
	{
		i2c_24AA025_Start();

		deviceID += I2C_WRITE;
		i2c_24AA025_SendByte(deviceID);

		i2c_24AA025_SendByte(addr + i);


		i2c_24AA025_SendByte(buffer[i]);

		i2c_24AA025_Stop();
		delay_m(10);
	}

	printf("f_CARRIER Page Write DATA\r\n");
	for(i = 0; i < count ; i++)
	{
		printf("0x%x, ", buffer[i]);
	}
	printf("\n\r");
}

unsigned char i2c_MasterStart_Scan(unsigned char direct, unsigned char addr)
{
    unsigned char retry = 3;
    unsigned char ret;
    unsigned char slave_addr_8bit;

    // 주소 변형 없이 별도 변수 사용
    if (direct == I2C_READ)
        slave_addr_8bit = (addr << 1) | 0x01;
    else
        slave_addr_8bit = (addr << 1) & 0xFE;

    while (retry--)
    {
        if (i2c_Start() == 0)
        {
            i2c_Stop();
            delay_u(10);
            continue;
        }

        ret = i2c_SendByte(slave_addr_8bit);
        if (ret == I2C_ACKNOWLEDGE){
			
        	//i2c_Stop1();
        	delay_u(10);
            return TRUE;
        }

    }

    return FALSE;
}

unsigned char I2C_SlaveScan(void)
{
    unsigned char addr;
    unsigned char result;
    unsigned char foundCount = 0;  

    printf("Scanning I2C addresses...\r\n");

    for(addr = 0x02; addr <= 0x77; addr++)
    {
        result = i2c_MasterStart_Scan(I2C_WRITE, addr);
        i2c_Stop();

        if(result == TRUE) // ACK check
        {
            printf("Found device 7bit : 0x%02X, 8bit : 0x%02X\r\n", addr, (addr << 1));
            foundCount++;
        }
    }

    if(foundCount == 0)
        printf("No I2C devices found.\r\n");

    printf("Scan complete.\r\n");

    return foundCount; 
}

#if 0
#endif 

void BUBO_WRITE(unsigned char Volt)
{
	unsigned char en_data;

	en_data = 0x00;  // LOCKMSK
	UTIL_SeqWrite(MAX77348B, 0x50, &en_data, 1);
	en_data = 0x55;  // LOCKUNLOCK
	UTIL_SeqWrite(MAX77348B, 0x51, &en_data, 1);

	en_data = 0x80;    // EN SET
    UTIL_SeqWrite(MAX77348B, 0x01, &en_data, 1);
    delay_m(3);

    switch(Volt)
    {
   		/////////////////D993,D994////////////////
        case 0x01:
            en_data = 0xD4; // 3.5V // OUTPUT 3.3V
            break;
        case 0x02:
            en_data = 0xD6; // 3.6V // OUTPUT 3.4V
            break;
        case 0x03:
            en_data = 0xD8; // 3.7V // OUTPUT 3.5V
            break;
        case 0x04:
            en_data = 0xDA; // 3.8V // OUTPUT 3.6V
            break;
		////////////////////D992//////////////////
        case 0x10:
            en_data = 0xCA; // 3.0V // OUTPUT 2.8V
            break;
        case 0x11:
            en_data = 0xCC; // 3.1V // OUTPUT 2.9V
            break;
        case 0x12:
            en_data = 0xCE; // 3.2V // OUTPUT 3.0V
            break;
        case 0x13:
            en_data = 0xD0; // 3.3V // OUTPUT 3.1V
            break;
		///////////////X4023,X4024////////////////
        case 0x20:
            en_data = 0xDC; // 3.0V // OUTPUT 3.7V
            break;
        case 0x21:
            en_data = 0xDE; // 3.1V // OUTPUT 3.8V
            break;
        case 0x22:
            en_data = 0xE0; // 3.2V // OUTPUT 3.9V
            break;
        case 0x23:
            en_data = 0xE2; // 3.3V // OUTPUT 4.0V
            break;

		default:
			en_data = 0xCA; // 3.0V // OUTPUT 2.8V
			break;
    }
    UTIL_SeqWrite(MAX77348B, 0x02, &en_data, 1); // CFG1

	en_data = 0x01;  // LOCKMSK
	UTIL_SeqWrite(MAX77348B, 0x50, &en_data, 1);
	en_data = 0xAA;  // LOCKUNLOCK
	UTIL_SeqWrite(MAX77348B, 0x51, &en_data, 1);
}

void BUBO_WRITE_CUSTOM(unsigned char Volt)
{
	unsigned char en_data;

	en_data = 0x00;  // LOCKMSK
	UTIL_SeqWrite(MAX77348B, 0x50, &en_data, 1);
	en_data = 0x55;  // LOCKUNLOCK
	UTIL_SeqWrite(MAX77348B, 0x51, &en_data, 1);

	en_data = 0x80;    // EN SET
    UTIL_SeqWrite(MAX77348B, 0x01, &en_data, 1);
    delay_m(3);

    UTIL_SeqWrite(MAX77348B, 0x02, &Volt, 1); // CFG1

	en_data = 0x01;  // LOCKMSK
	UTIL_SeqWrite(MAX77348B, 0x50, &en_data, 1);
	en_data = 0xAA;  // LOCKUNLOCK
	UTIL_SeqWrite(MAX77348B, 0x51, &en_data, 1);
}

void TCA9555_INIT(void)
{
	unsigned char slaveAddr;
	unsigned char Data[2];

	slaveAddr = TCA9555;
	Data[0] = 0x0F; // 0x00 -> 0x0F
	UTIL_SeqWrite(slaveAddr, Config_PORT1, Data, 1); // PORT1 OUTPUT SET
}

void TCA9555_CONTROL(unsigned char port)
{
	unsigned char slaveAddr;
	unsigned char Data[2];

	slaveAddr = TCA9555;

	if(port == 0x01 || port == 0x10 || port == 0x20)	// P14
	{
		Data[0]=0x10;
		UTIL_SeqWrite(slaveAddr, TCA_Port1_OUT, Data, 1);
	}
	else if(port == 0x02 || port == 0x11 || port == 0x21) // P15
	{
		Data[0]=0x20;
		UTIL_SeqWrite(slaveAddr, TCA_Port1_OUT, Data, 1);
	}
	else if(port == 0x03 || port == 0x12 || port == 0x22) // P16
	{
		Data[0]=0x40;
		UTIL_SeqWrite(slaveAddr, TCA_Port1_OUT, Data, 1);
	}
	else if(port == 0x04 || port == 0x13 || port == 0x23) // P17
	{
		Data[0]=0x80;
		UTIL_SeqWrite(slaveAddr, TCA_Port1_OUT, Data, 1);
	}
	else	// All Off
	{
		Data[0]=0x00;
		UTIL_SeqWrite(slaveAddr, TCA_Port1_OUT, Data, 1);
	}
}

void TCA9555_CONTROL_CUSTOM(unsigned char port)
{
	unsigned char slaveAddr;
	unsigned char off = 0;
	
	slaveAddr = TCA9555;

	//0x10 : GPIO_VDDEL_RES_1_3V3
	//0x20 : GPIO_VDDEL_RES_2_3V3
	//0x40 : GPIO_VDDEL_RES_3_3V3
	//0x80 : GPIO_VDDEL_RES_4_3V3

	if(port == 0x10	|| port == 0x20 || port == 0x40 || port == 0x80)
	{
		UTIL_SeqWrite(slaveAddr, TCA_Port1_OUT, &port, 1);
	}
	else
	{
		UTIL_SeqWrite(slaveAddr, TCA_Port1_OUT, &off, 1);
	}
}

/* *****************************************************************************
 End of File
 */
