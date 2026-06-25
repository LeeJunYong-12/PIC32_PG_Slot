#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdio.h>
#include <stdlib.h>
#include <string.h>                // Defines EXIT_FAILURE
#include <p32XXXX.h>
#include <stdarg.h>
#include "app.h"

//#include "Uart1.h"
#include "ExternalControl.h"
#include "io_define.h"

#include "SocketCommu.h"
#include "DPM7K_SPI.h"

unsigned char CLK_FLAG = 0;
unsigned int Total_Length = 0;
unsigned char read_table[500] = {0,};
unsigned char DP_Status[4];

#define	MAX_PACKET_SIZE	256
unsigned char B_TimeOut;
extern unsigned char DIC_TYPE;
extern unsigned int Current_measure_On;

#define    DP_DEBUG 	0

APP_DATA appData;
//#define	   PUC_DATA_DEBUG


void DPM7K_SPI_start(void)
{
	DPM7K_SPI_CLK_LOW;
	DPM7K_SPI_CS_LOW;
	//SPI_DELAY();
	delay_u(2);
}

void DPM7K_SPI_end(void)
{
	//SPI_DELAY();
	delay_u(2);
	//DPM7K_SPI_CLK_LOW;
	DPM7K_SPI_CS_HIGH;
}

void DP_SPI_MOSI_OUT(unsigned short out)
{
	if(out)
		DPM7K_SPI_SDO_HIGH;
	else
		DPM7K_SPI_SDO_LOW;
}

unsigned char DP_SPI_ReadVal_MISO(void)
{
	return DPM7K_SPI_SDI;
}

void DP_SPI_TXRX3(unsigned short tx_data)
{
	unsigned int i;
	unsigned short bitCheckVal = 0x0100;

	for (i=0; i<9; i++)
	{
		DP_SPI_MOSI_OUT(tx_data & bitCheckVal);
		(bitCheckVal>>=1);
		DPM7K_SPI_CLK_LOW;
		delay_u(2);
		DPM7K_SPI_CLK_HIGH;
	}
	delay_u(2);
	DPM7K_SPI_CLK_LOW;
}

unsigned char DP_SPI_TXRX(unsigned char tx_data)
{
	unsigned char  rx_data = 0;
	unsigned int i;
	unsigned char bitCheckVal = 0x80;

	for (i=0; i<8; i++)
	{
		DP_SPI_MOSI_OUT(tx_data & bitCheckVal);
		(bitCheckVal>>=1);
		DPM7K_SPI_CLK_LOW;
		delay_u(1);
		DPM7K_SPI_CLK_HIGH;
		(rx_data<<=1);
		if(DP_SPI_ReadVal_MISO())
			rx_data |= 0x1;

		if((7 == i))
			break;
	}
	DPM7K_SPI_CLK_LOW;
	return rx_data;
}

void DP_WR_Seq_Register(unsigned char Command, unsigned char *data, unsigned short Length)
{
	unsigned int i;
	//printf("Command : 0x%02X, Length : %d\n\r", Command, Length);

	DPM7K_SPI_start();
	Write_Command_SPI(Command);

	if(Length != 0)
	{
		for(i=0;i<Length;i++)
		{
			//printf("0x%02X, ", data[i]);
			Write_Data_SPI(data[i]);
		}
	}
	//printf("\n\r");
	DPM7K_SPI_end();
}


void DP_RE_Seq_Register(unsigned char Address, unsigned char *data)
{
	unsigned int i;
	unsigned char Length;
	Length = data[1];

	//printf("Command : 0x%02X, DATA[0] : 0x%02X, data[1] : %d\n\r", Address, data[0], data[1]);
	DPM7K_SPI_start();

	Write_Command_SPI(Address);
	Write_Command_SPI(data[0]);

	for(i=0;i<(Length);i++)
	{
		read_table[i]= spi8_read(); 
	}
	DPM7K_SPI_end();

    #if 0
	printf("Read : ");
	for(i=0;i<(Length);i++)
	{
		printf("0x%x, ",read_table[i]);
	}
	printf("\r\n");
	#endif
}


void DP_DirectControl(unsigned char Mode, unsigned char *BufferPage)
{
	lpCMD_LONG_PACKET pPacket = (lpCMD_LONG_PACKET) BufferPage;
	unsigned short i,j,COUNTDATA = 0;
	unsigned short temp, ncnt = 0;
	unsigned short state = 0;
	unsigned char  nState;

	for(i=0;i<(pPacket->Para2);i++)
	{
	    if(1)
		{
			DPM7K_SPI_start();
			temp = pPacket->Para3[(2+COUNTDATA)] | 0x0000;
			DP_SPI_TXRX3(temp);

			//printf("Data : ");
			for(j=0;j<(pPacket->Para3[(0+COUNTDATA)]);j++)
			{
			    //delay_u(2);
				temp = pPacket->Para3[(j+(3+COUNTDATA))] | 0x0100;
				//printf("0x%02X, ",pPacket->Para3[(3+COUNTDATA+j)]);
				DP_SPI_TXRX3(temp);
			}
			//printf("\r\n");
			DPM7K_SPI_end();
			if(pPacket->Para3[(1+COUNTDATA)])
			{
				delay_m(pPacket->Para3[(1+COUNTDATA)]);
			}

	        if(pPacket->Para3[(2+COUNTDATA)] == 0x30)
	        {
				while(ncnt < 2000)
				{
					DelayUs(DP_Time);
					nState = 1;
					nState = DpReadForPNCStatus();
					if(nState)	ncnt++;
				    else
					{
					    //printf("Direct_DPW_Status OK\r\n");
						ncnt=0;
						break;
				    }
					if(ncnt == 1999)
					{
						B_TimeOut = 1;
						printf("Direct_DPW_Status NG\r\n");
						ncnt=0;
						state++;
						break;
					}
				}
	        }
			COUNTDATA=(COUNTDATA+(3+pPacket->Para3[(0+COUNTDATA)]));
		}
    }
	//printf("state : %d\r\n",state);
	if(state == 0)	GlobalSetting1.DpAck = 1;
	else			GlobalSetting1.DpAck = 0;
}
void DP_SPI_Write(unsigned short tx_data)
{

	unsigned int i;
	unsigned short bitCheckVal = 0x0100;

	for (i=0; i<9; i++)
	{
		delay_u(1);  // 1208
		DP_SPI_MOSI_OUT(tx_data & bitCheckVal);
		bitCheckVal = bitCheckVal >> 1;
		DPM7K_SPI_CLK_HIGH;
        //SPI_DELAY(); 
		delay_u(2);  
		DPM7K_SPI_CLK_LOW;
		//delay_u(5);  
	}
}


void Write_Command_SPI(unsigned char tCMD)
{
	//unsigned short Tempdata;
    unsigned short tCMD1;

	tCMD1=tCMD|0x0000;
    DP_SPI_Write(tCMD1);
}

void Write_Data_SPI(unsigned char tValue)
{
    //unsigned short Tempdata;
	unsigned short tCMD1;

	tCMD1=tValue|0x0100;
	DP_SPI_Write(tCMD1);
}


/***********************************************************************************/
//DP_Write(0x31, data °¹¼ö , 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);
/***********************************************************************************/

void DP_Write(unsigned int reg, ...)
{
	unsigned short i=0;
	unsigned char list[500] = {0,};
	unsigned short cnt=0;
	unsigned short ncnt=0;
	unsigned char Status;

	va_list var11;
	va_start(var11,reg); 

	list[0]= va_arg(var11, unsigned int);
	cnt = list[0];

	for(i=0 ; i < cnt; i++)
	{
		list[i]= va_arg(var11, unsigned int);
	}
	va_end(var11);

	if(reg == 0x31)
	{
	    //if(B_TimeOut == 0)
	    //{
			DPM7K_SPI_CLK_LOW; ////SPI_CLK_Init
			DPM7K_SPI_CS_LOW;   ////CS_Enable
			Write_Command_SPI(reg); //0x53);

			//printf("Data : ");
			for(i=0 ; i<cnt ; i++)
			{
				Write_Data_SPI(list[i]);
				//printf("0x%02X ",list[i]);
			}
			//printf("\r\n");

			DPM7K_SPI_CS_HIGH;	 ////CS_Disable
			delay_u(1);
			DPM7K_SPI_CLK_LOW; ////SPI_CLK_Init
			DPM7K_SPI_CS_LOW;	////CS_Enable

			Write_Command_SPI(0x30);
			Write_Data_SPI(0x01);

			DPM7K_SPI_CS_HIGH;	 ////CS_Disable

			while (ncnt < 3000)
		    {
		        if (GlobalSetting1.Hz_Flag == 0)
		            delay_u(DP_Time);
		        else
		            delay_m(1);

		        Status = DpReadForPNCStatus();
		        if (!Status)
		            return;     // Ack OK

		        ncnt++;
		    }

		    //B_TimeOut = 1;
		    printf("DP_Write Ack NG \r\n");

	}
	else
	{
		DPM7K_SPI_CLK_LOW; ////SPI_CLK_Init		
		DPM7K_SPI_CS_LOW;   ////CS_Enable		
		Write_Command_SPI(reg); //0x53);
		for(i=0 ; i<cnt ; i++)
		{
			Write_Data_SPI(list[i]);
		}
		DPM7K_SPI_CS_HIGH;	 ////CS_Disable

		while (ncnt < 3000)
	    {
	        if (GlobalSetting1.Hz_Flag == 0)
	            delay_u(DP_Time);
	        else
	            delay_m(1);

	        Status = DpReadForPNCStatus();
	        if (!Status)
	            return;     // Ack OK

	        ncnt++;
	    }
		printf("SPI_Write Ack NG \r\n");
	}
}

void DP_Write_ACK(unsigned int reg, ...)
{
	;;;;
}

void DP_Read_Pointer(unsigned char reg,         unsigned short cnt, unsigned char *data)
{
    unsigned short i;
    unsigned int ncnt = 0;
    unsigned char Status;

    if (reg != 0x31)
        return;

    /* SPI Write (Pointer Setting) */
    DPM7K_SPI_CLK_LOW;
    DPM7K_SPI_CS_LOW;

    Write_Command_SPI(reg);
    for (i = 0; i < cnt; i++)
    {
        Write_Data_SPI(data[i]);
    }

    DPM7K_SPI_CS_HIGH;
    delay_u(1);

    /* Trigger Read */
    DPM7K_SPI_CLK_LOW;
    DPM7K_SPI_CS_LOW;

    Write_Command_SPI(0x30);
    Write_Data_SPI(0x01);

    DPM7K_SPI_CS_HIGH;

    /* Ack Check */
    while (ncnt < 3000)
    {
        if (GlobalSetting1.Hz_Flag == 0)
            delay_u(DP_Time);
        else
            delay_m(1);

        Status = DpReadForPNCStatus();
        if (!Status)
            return;     // Ack OK

        ncnt++;
    }

    //B_TimeOut = 1;
    printf("FW_SendDPAckPack RE_NG \r\n");
}


unsigned char DP_Write_Pointer(unsigned char reg,         unsigned short cnt, unsigned char *data)
{
    unsigned short i;
    unsigned int ncnt = 0;
    unsigned char Status;

    if (reg != 0x31)
        return 0;

    /* SPI Write Data */
    DPM7K_SPI_CLK_LOW;
    DPM7K_SPI_CS_LOW;

    Write_Command_SPI(reg);
    for (i = 0; i < cnt; i++)
    {
        Write_Data_SPI(data[i]);
    }

    DPM7K_SPI_CS_HIGH;
    delay_u(1);

    /* Trigger Write */
    DPM7K_SPI_CLK_LOW;
    DPM7K_SPI_CS_LOW;

    Write_Command_SPI(0x30);
    Write_Data_SPI(0x01);

    DPM7K_SPI_CS_HIGH;

    /* Ack Check */
    while (ncnt < 3000)
    {
        if (GlobalSetting1.Hz_Flag == 0)
            delay_u(DP_Time);
        else
            delay_m(1);

        Status = DpReadForPNCStatus();

        if (!Status)
            return 1;   // Ack OK

        ncnt++;
    }

    printf("DP_Write_Pointer Ack NG \r\n");
    return 0;           // Timeout
}

unsigned char spi8_read(void)
{
	unsigned char r_data = 0;
	unsigned char i;

	for(i=0; i<8; i++)
	{
		r_data = r_data << 1;

		DPM7K_SPI_CLK_HIGH;
		//SPI_DELAY();
		delay_u(2);

		if(DPM7K_SPI_SDI)
			r_data = r_data|1;
		else
			r_data = r_data|0;
		//SPI_DELAY();
		delay_u(2);

		DPM7K_SPI_CLK_LOW;
 		//SPI_DELAY();
		delay_u(2);
	}
	return r_data;
}


void Dpm_read(unsigned char cnt)
{
	unsigned char i;

	DPM7K_SPI_CLK_LOW;	////SPI_CLK_Init
	DPM7K_SPI_CS_LOW;   ////CS_Enable

	Write_Command_SPI(0x33);// actual address by dsoh 2013-0110
	Write_Command_SPI(0xFA);// actual address by dsoh 2013-0110

	for(i=0;i<cnt;i++)
	{
		read_table[i] = spi8_read();
	}
	DPM7K_SPI_CS_HIGH;   ////CS_Disable

	for(i=0;i<(cnt);i++)
    printf("READ> cnt=%d,  read_table[%d]=0x%x\r\n",cnt, i,read_table[i]);
}


unsigned char DPM_Status_read(void)
{
	unsigned char Status;

	DPM7K_SPI_CLK_LOW;	////SPI_CLK_Init
	DPM7K_SPI_CS_LOW;   ////CS_Enable

	Write_Command_SPI(0x30);// actual address by dsoh 2013-0110
	Write_Command_SPI(0xFA);// actual address by dsoh 2013-0110

	Status = spi8_read();
	//printf("Status[%d]=0x%02X, "Status);

	DPM7K_SPI_CS_HIGH;   ////CS_Disable

    return Status;
}

void DPM7K_Status_Read_Fun(void)
{
    unsigned short i=0;

	DPM7K_SPI_CLK_LOW;	////SPI_CLK_Init
	DPM7K_SPI_CS_LOW;   ////CS_Enable

	Write_Command_SPI(0x30);// actual address by dsoh 2013-0110
	Write_Command_SPI(0xFA);// actual address by dsoh 2013-0110

	//printf("DP Status : ");
	for(i=0;i<4;i++)
	{
		DP_Status[i]= spi8_read();
		//printf("0x%02X, ",DP_Status[i]);
	}
	DPM7K_SPI_CS_HIGH;   ////CS_Disable
	//printf("\r\n");

}

unsigned char DpReadForPNCStatus(void)
{
	//0 : Not Error, 1 : No Ack, 4 : Time out, etc : other error
	unsigned int TimeOutCnt=0;

	while (1)
	{
		DPM7K_Status_Read_Fun();
		if ((DP_Status[0] == 0) && (DP_Status[2] == 0 || DP_Status[2] == 1 || DP_Status[2] == 0x77 || DP_Status[2] == 4 || DP_Status[2] == 0x5A))
        {
            /*if(DP_Status[2] == 4)			printf("DP Status : 4_TimeOut\r\n");
			else if(DP_Status[2] == 1)		printf("DP Status : 1_No Ack\r\n");
			else if(DP_Status[2] == 0x77) 	printf("DP Status : 0x77\r\n");
			else if(DP_Status[2] == 0x5A)	printf("DP Status : 0x5A\r\n");
			else if(DP_Status[2] == 0)		printf("DP Status : 0x00\r\n");*/
			return 0;
		}
		else if (++TimeOutCnt > 5)
		{
			TimeOutCnt = 0;
			//printf("DP NG Status : 0x%02X , 0x%02X\r\n",DP_Status[0],DP_Status[2]);
			return 1;
		}
	}
}

unsigned short DPM7K_read(unsigned char cdata1,unsigned char cdata2,unsigned char cdata3,unsigned char cdata4)
{
	unsigned char re_data,re_data2=0;
	unsigned short read_data;

	DPM7K_SPI_CLK_LOW;	////SPI_CLK_Init
	DPM7K_SPI_CS_LOW;   ////CS_Enable

	Write_Command_SPI(cdata1);// actual address by dsoh 2013-0110
	Write_Command_SPI(cdata2);// actual address by dsoh 2013-0110

	re_data = spi8_read();
	re_data2 = spi8_read();

	DPM7K_SPI_CS_HIGH;   ////CS_Disable
	read_data = (re_data2 << 8 | re_data);
	return read_data;
}

void DPM7K_Read_Fun(unsigned char Address,unsigned char cdata,unsigned short Length)
{
    unsigned short i=0;
	//printf("Command : 0x%02X, DATA[0] : 0x%02X, data[1] : %d\n\r", Address, cdata, Length);

	DPM7K_SPI_start();
	Write_Command_SPI(Address);
	Write_Command_SPI(cdata);

	for(i=0;i<(Length);i++)
	{
		read_table[i]= spi8_read(); //DPM7K_read_SPI_1Byte();
	}
	DPM7K_SPI_end();

    #if DP_DEBUG
		printf("Read : ");
		for(i=0;i<(Length);i++)
		{
			printf("0x%02X, ",read_table[i]);
		}
		printf("\r\n");
	#endif

}


void OC_DP_Read_Fun(unsigned char Address,unsigned char cdata,unsigned short Length)
{
    unsigned short i=0;

	DPM7K_SPI_start();
	Write_Command_SPI(Address);
	Write_Command_SPI(cdata);

	for(i=0;i<(Length);i++)
	{
		read_table[i]= spi8_read();
	}
	DPM7K_SPI_end();

    #if 0
		printf("Read : ");
		for(i=0;i<(Length);i++)
		{
			printf("0x%02X, ",read_table[i]);
		}
		printf("\r\n");
	#endif

}


void DP_LOCK_CHK(void)
{
	unsigned char Buff[255];

	DP_Write(0x31, 8, 0x00, 0x20, 0x01, 0x03, 0x02, 0x02, 0x00, 0x00);

    //dp.read.cl        0x00 0x20 0x01 0x03    size-1  "addr[7:0]"  "addr[15:8]" "addr[23:16]"    "addr[31:0]"
    DPM7K_Read_Fun(0x33, 0xFA, 4);

	memcpy(Buff, read_table, 4);
	//Buff = DPM7K_read(0x33, 0xFA, 0x04, 0x00);
    printf("DP LOCK : 0x%02X,0x%02X,0x%02X,0x%02X\n\r",Buff[0],Buff[1],Buff[2],Buff[3]);

}


#if 0
unsigned char D99X_C2_CHIP_ERASE(void)
{
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

    printf("\n\rOrbit D-IC QR ERASE\n\r");
	//power.off vpp #SPI_WPB=6V  
	//### A19 Barcode Write in Flash #######################################################
	//## Seq0 Unlock ##  
	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);  
	  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	  			
	//dp.write.ob 0xC000 0x60 			# MANU_COMMAND[7:0]=0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x60);  
	 
	//dp.write.ob 0xC00B 0x20 			# F_MANU_06(erase)=enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
	  
	//delay 200
	delay_m(200);
	
	//dp.write.ob 0xC000 0x05
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x05);  	  
	
	//dp.write.ob 0xC00A 0x10
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
	  	
	//dp.write.ob 0xC00B 0x04
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  
	 
	//dp.read.ob 0xC016 1
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,  0x16, 0xC0, 0x00, 0x00);	  
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);

	if(read_table[0] == 0x00)
	{
		ERROR_FLAG = 0;	
		printf("Erase Status : OK\r\n"); 
	}
	else
	{
		ERROR_FLAG = 1;
		printf("Erase Status : NG\n"); 
	}
	printf("Erase Status : 0x%02X\r\n", read_table[0]); 
	
     return ERROR_FLAG;
}

unsigned char D96X_FLASH_ERASE(void)
{
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

    printf("Orbit D-IC QR ERASE\n\r");
	//power.off vpp #SPI_WPB=6V  
	//### A19 Barcode Write in Flash ###########################################################
	//## Seq0 Unlock ##  
	
	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);  
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
  
	//dp.write.ob 0xC200 0x01		# manual_pwron_trig = 1  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);  
  
	//dp.write.ob 0xC300 0x55		# Auto_PWR_ON = 0x55  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x55);  

	//////////////////////////////////eeprom on-line /////////////////////////////////////////	
	//dp.write.ob 0xC000 0x01  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x01);  
	  
	//dp.write.ob 0xC00A 0x20  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x20);  
	  
	//dp.write.ob 0xC008 0x02 0x00	
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x08, 0xC0, 0x00, 0x00, 0x02, 0x00);   
	  
	//dp.write.ob 0xC00B 0x02  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x02); 

	///////////////////////////////////////////////////////////////////////////////////	
	//dp.write.ob 0xC000 0x20 			# MANU_COMMAND[7:0]=0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);  
	
	//dp.write.ob 0xC004 0x0F 0xF0 0x00		# Flash Address
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF0, 0x00);  
  
	//dp.write.ob 0xC00B 0x20 			# F_MANU_06(erase)=enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
	
	//delay 200
	delay_m(200);
	///////////////////////////////////////////////////////////////////////////////////

	//dp.write.ob 0xC000 0x20 			# MANU_COMMAND[7:0]=0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);  
	
	//dp.write.ob 0xC004 0x0F 0xF0 0x00		# Flash Address
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x00);  
	  
	//dp.write.ob 0xC00B 0x20 			# F_MANU_06(erase)=enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
	
	//delay 200
	delay_m(200);
	///////////////////////////////////////////////////////////////////////////////////

	//dp.write.ob 0xC000 0x20 			# MANU_COMMAND[7:0]=0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);  
	
	//dp.write.ob 0xC004 0x0F 0xF1 0x20		# Flash Address
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x20);  
  
	//dp.write.ob 0xC00B 0x20 			# F_MANU_06(erase)=enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
	
	//delay 200
	delay_m(200);
	////////////////////////////////////////////////////////////////////////////////////
	
	//dp.write.ob 0xC000 0x50
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x50);  
	
	//dp.write.ob 0xC00A 0x10
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
	
	//dp.write.ob 0xC00B 0x04
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  

	//dp.read.ob 0xC016 1
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1, 0x16, 0xC0, 0x00, 0x00);  
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);

	if(read_table[0] == 0x00)	ERROR_FLAG = 0;	
	else						ERROR_FLAG = 1;

	printf("Erase Status : 0x%02X\r\n", read_table[0]); 

     return ERROR_FLAG;
}

void D96X_EEP_READ(unsigned char *Result1, unsigned char *Result2, unsigned char *Result3)
{
	unsigned char index = 0;
	unsigned char addr = 0;// i = 0;
	//unsigned char ReadError = 0;

	printf("\n\rOrbit D-IC uFlex READ\n\r");

	//### Flash Read ###
    //power.on vpp  
	//## Seq1 Unlock ##  
	
	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);  
	
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	
	//## Seq2 flash load setting ##  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  

	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  

	//dp.write.ob 0xC017 0x01  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x17, 0xC0, 0x00, 0x00, 0x01);  

	//dp.write.ob 0xC0C2 0x00  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x00);  

	//dp.write.ob 0xC00B 0x08  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x08);  

	//dp.write.ob 0xC004 0x0F 0xF0 0x00 # Barcode Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF0, 0x00);

	//dp.write.ob 0xC001 0x00 0x00 0xB0 # Read size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0xB0);

	//## Seq3 read flash data ##  
	//dp.read.ob 0xC100 16      	//dp.read.ob 0xC110 16      	//dp.read.ob 0xC120 16      	//dp.read.ob 0xC130 16   
	//dp.read.ob 0xC140 16       	//dp.read.ob 0xC150 16      	//dp.read.ob 0xC160 16      	//dp.read.ob 0xC170 16    
	//dp.read.ob 0xC180 16      	//dp.read.ob 0xC190 16       	//dp.read.ob 0xC1A0 16 
	for (addr = 0; addr < 0xB0; addr += 0x10)
	{
		DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 16,  addr, 0xC1, 0x00, 0x00);
		  
		//delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 16);

		//printf("************ addr : 0x%02X ************\n\r", addr); 
		for (index = 0; index < 16; index++)
		{
			Result1[index + addr] = read_table[index];
			//printf("Result[%d], read_table[%d], ", (index + addr), index); 
		} 
	}// SN READ
	delay_m(10);
	
	//dp.write.ob 0xC004 0x0F 0xF1 0x00 # uFlex Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x00); 
	
	//dp.write.ob 0xC001 0x00 0x00 0x20 # Read size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x20);  
	
	for (addr = 0; addr < 0x20; addr += 0x10)
	{
		DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 16,  addr, 0xC1, 0x00, 0x00);
		  
		//delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 16);

		//printf("************ addr : 0x%02X ************\n\r", addr); 
		for (index = 0; index < 16; index++)
		{
			Result2[index + addr] = read_table[index];
			//printf("Result[%d], read_table[%d], ", (index + addr), index); 
		} 
	}// UFlex READ
	delay_m(10);

	//dp.write.ob 0xC004 0x0F 0xF0 0x00 # Carrier ID 0x0FF120 
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x20); 

	//dp.write.ob 0xC001 0x00 0x00 0x20 # Read size   17(32)
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x20);

	for (addr = 0x00; addr < 0x10; addr += 0x10)
	{
		DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 16,  addr, 0xC1, 0x00, 0x00);
		  
		//delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 16);

		//printf("************ addr : 0x%02X ************\n\r", addr); 
		for (index = 0; index < 16; index++)
		{
			Result3[index + addr] = read_table[index];
			//printf("Result[%d], read_table[%d], ", (index + addr), index); 
		}  
	}// CARR READ
}

#endif

unsigned char D99X_CHIP_ERASE(void)
{
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1
	unsigned char addr, cnt = 0;


    printf("\n\rOrbit D-IC QR ERASE\n\r");
	//power.off vpp #SPI_WPB=6V  
	//################################################################################################################  
	//dp.write.ob256 0xA000 0x5B	 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);  
	//dp.write.ob256 0xF100 0xF1 0xA2	
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	//dp.write.ob256 0xC200 0x01	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);  
	//dp.write.ob256 0xC000 0x01	 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x01);  
	//dp.write.ob256 0xC00A 0x20	 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x20);  
	//dp.write.ob256 0xC008 0x02 0x00	 
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0x08, 0xC0, 0x00, 0x00, 0x02, 0x00);  
	//dp.write.ob256 0xC00B 0x02	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x02);  
	//dp.write.ob256 0xC000 0x35	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x35);
	//dp.write.ob256 0xC00A 0x10	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);
	//dp.write.ob256 0xC00B 0x04	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);
	delay_m(200);

	while(1)
	{
		delay_m(20);
		//dp.read.ob256 0xC016 0x01 	
		//m DP_READ[1] : 0x00 
		DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 1,  0x16, 0xC0, 0x00, 0x00); 
		delay_m(50);	
		DPM7K_Read_Fun(0x33, 0xFA, 1);
	   
		if(read_table[0] == 0x02)
		{
			ERROR_FLAG = 0;	
			printf("Erase Status : OK\r\n"); 
			break;
		}
		else
		{
			ERROR_FLAG = 1;
			printf("Erase Status : NG\r\n"); 
		}
		if(cnt == 99) break;
		cnt++;
	}

	for (addr = 0x10; addr < 0x80; addr += 0x10)
	{
		//dp.write.ob256 0xC000 0x20	
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);
		//dp.write.ob256 0xC004 0x00 0x10 0x00	  
		DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x00, addr, 0x00); 
		//dp.write.ob256 0xC00B 0x20	
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);
	    delay_m(200);

	}
	
	//dp.write.ob256 0xC000 0x52	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x52);
	//dp.write.ob256 0xC004 0x00 0x80 0x00		
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x00, 0x80, 0x00); 
	//dp.write.ob256 0xC00B 0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);
	delay_m(200);
		
	//dp.write.ob256 0xC000 0xD8
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0xD8);
	//dp.write.ob256 0xC004 0x01 0x00 0x00		
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x01, 0x00, 0x00); 	
	//dp.write.ob256 0xC00B 0x20	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);
	delay_m(200);
	
	//dp.write.ob256 0xC000 0x52
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x52);
	//dp.write.ob256 0xC004 0x02 0x00 0x00	 
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x02, 0x00, 0x00); 	
	//dp.write.ob256 0xC00B 0x20	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);
	delay_m(200);

	for (addr = 0x80; addr < 0xD0; addr += 0x10)
	{
		//dp.write.ob256 0xC000 0x20	
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);
		//dp.write.ob256 0xC004 0x00 0x10 0x00	  
		DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x02, addr, 0x00); 
		//dp.write.ob256 0xC00B 0x20	
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);
		delay_m(200);
	}
	//dp.write.ob256 0xC000 0x05	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x05);
	//dp.write.ob256 0xC00A 0x10	 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10); 	
	//dp.write.ob256 0xC00B 0x04	 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04); 
	//delay 200
	delay_m(200);

	while(1)
	{
		delay_m(20);
		//dp.read.ob256 0xC016 0x01 	
		//m DP_READ[1] : 0x00 
		DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 1,  0x16, 0xC0, 0x00, 0x00); 
		delay_m(20);	
		DPM7K_Read_Fun(0x33, 0xFA, 1);
	   
		if(read_table[0] == 0x00)
		{
			ERROR_FLAG = 0;	
			printf("Erase Status : OK\r\n"); 
			break;
		}
		else
		{
			ERROR_FLAG = 1;
			printf("Erase Status : NG\r\n"); 
		}
		if(cnt == 99) break;
		cnt++;
	}
	printf("Erase Status : 0x%02X\r\n", read_table[0]); 
	
     return ERROR_FLAG;
}

#if 1
unsigned char D970_QR_ERASE(void)
{
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

    printf("\n\rOrbit D-IC QR ERASE\n\r");
	//power.off vpp #SPI_WPB=6V   
	//## Seq0 Unlock ##  		//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);  
	   
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);    
  
	//dp.write.ob 0xC200 0x01		# manual_pwron_trig = 1  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);   
  
	//dp.write.ob 0xC300 0x55		# Auto_PWR_ON = 0x55  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x55);  

	//dp.write.ob 0xC000 0x20 			# MANU_COMMAND[7:0]=0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);  
	
	//dp.write.ob 0xC004 0x0F 0xF0 0x00		# Flash Address
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF0, 0x00);  

	//dp.write.ob 0xC00B 0x20 			# F_MANU_06(erase)=enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
	//delay 200
	delay_m(200);
	
	//dp.write.ob 0xC000 0x50
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x50);  
	  
	//dp.write.ob 0xC00A 0x10
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
	
	//dp.write.ob 0xC00B 0x04
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  

	//dp.read.ob 0xC016 1
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,  0x16, 0xC0, 0x00, 0x00);
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);

	if(read_table[0] == 0x00)	ERROR_FLAG = 0;	
	else						ERROR_FLAG = 1;

	printf("Erase Status : 0x%02X\r\n", read_table[0]); 

     return ERROR_FLAG;
}


unsigned char D970_QR_WRITE(unsigned char *QR_Data)
{
	unsigned char addr = 0;
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

    printf("\n\rOrbit D-IC QR WRITE\n\r");

	//power.off vpp #SPI_WPB=6V  
	//## Seq0 Unlock ##  
	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);  	  
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);    
  
	//dp.write.ob 0xC200 0x01		# manual_pwron_trig = 1  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);  
	  
	//dp.write.ob 0xC300 0x55		# Auto_PWR_ON = 0x55  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x55);  
	  
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	  
	//power.on vpp #SPI_WPB=6V  
	//## Seq1 Double page Buffer Seting ##  
	//dp.write.ob 0xC000 0x32  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x32);  
	  
	//dp.write.ob 0xC004 0x0F 0xF0 0x00	# Barcode in flash Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF0, 0x00);   
  
	//dp.write.ob 0xC001 0x00 0x00 0xB0	# Write Size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0xB0);    
  
	//dp.write.ob 0xC00A 0x21  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x21);    
  
	//## Seq2 Write double page buffer ##  
	//dp.write.ob 0xC0C2 0x00	# AUX page Sel = 0 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x00);   

	//## Barcode info Data 176 byte - test value  
	for (addr = 0; addr < 0xB0; addr += 0x10)
	{
		DP_Write(0x31, 24, 0x00, 0x20, 0x0A, 0x0F, addr, 0xC1, 0x00, 0x00, 
				           QR_Data[addr + 0], QR_Data[addr + 1], QR_Data[addr + 2], QR_Data[addr + 3], QR_Data[addr + 4], QR_Data[addr + 5], QR_Data[addr + 6], QR_Data[addr + 7], 
				           QR_Data[addr + 8], QR_Data[addr + 9], QR_Data[addr + 10], QR_Data[addr + 11], QR_Data[addr + 12], QR_Data[addr + 13], QR_Data[addr + 14], QR_Data[addr + 15]);  	
	}
   
	//dp.write.ob 0xC0C2 0x01	# AUX page Sel = 1 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x01);  
  
	//## Seq3 Program Start ##  
	//dp.write.ob 0xC00B 0x10	# Program Start  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x10);  
	  
	//dp.read.ob 0xC0AC 0x01	# Status Read  
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,	0xAC, 0xC0, 0x00, 0x00);
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);
	
	if(read_table[0] == 0x00)	ERROR_FLAG = 0; 
	else						ERROR_FLAG = 1;

	return ERROR_FLAG;
}

unsigned char D970_EEP_QRCode_Read(unsigned char *Result)
{
	unsigned char index = 0;
	//unsigned char Buff[255];
	unsigned char addr = 0;// i = 0;
    //unsigned int Barcode_Fls_Base = 0x0FF000;
	unsigned char ReadError = 0;

	printf("\n\rOrbit D-IC QR READ\n\r");
    //### Flash Read ###
    //power.on vpp  
	//## Seq1 Unlock ##  
	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);  
	  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
  
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	  
	//## Seq2 flash load setting ##  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  
	  
	//dp.write.ob 0xC004 0x0F 0xF0 0x00 # Barcode Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF0, 0x00);  
	  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  
	  
	//dp.write.ob 0xC001 0x00 0x00 0xB0 # Read size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0xB0); 
  
	//dp.write.ob 0xC017 0x01  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x17, 0xC0, 0x00, 0x00, 0x01);  
	  
	//dp.write.ob 0xC0C2 0x00  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x00);  
	  
	//dp.write.ob 0xC00B 0x08  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x08);    
  
	//## Seq3 read flash data ##  
	//dp.read.ob 0xC100 16      	//dp.read.ob 0xC110 16      	//dp.read.ob 0xC120 16      	//dp.read.ob 0xC130 16   
	//dp.read.ob 0xC140 16       	//dp.read.ob 0xC150 16      	//dp.read.ob 0xC160 16      	//dp.read.ob 0xC170 16    
	//dp.read.ob 0xC180 16      	//dp.read.ob 0xC190 16       	//dp.read.ob 0xC1A0 16  
	for (addr = 0; addr < 0xB0; addr += 0x10)
	{
		DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 16,  addr, 0xC1, 0x00, 0x00);	  
		delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 16);

		//printf("************ addr : 0x%02X ************\n\r", addr); 
		for (index = 0; index < 16; index++)
		{
			Result[index + addr] = read_table[index];
			//printf("Result[%d], read_table[%d], ", (index + addr), index); 
		} 
		//printf("\n\r");
	}
	printf("QR READ \n\r"); 
	
	for (index = 0; index < 173; index++)
	{
		/*if(Result[index] == 0xCD && ReadError == 0)
		{
			ReadError = 1; 
			printf("[%d] Read Data = %c , ReadError : 1\n\r", index, Result[index]); 
			continue;
		}*/
		if(Result[index] == 0xFF)	printf("0x%02X, ", Result[index]); 
		else                        printf("%c",Result[index]);
	}
	printf("\n\r");
		
	return ReadError;
}

unsigned char D970_SB_EEP_QRCode_Read(unsigned char *Result)
{
	unsigned char index = 0;
	//unsigned char Buff[255];
	unsigned char addr = 0;// i = 0;
    //unsigned int Barcode_Fls_Base = 0x0FF000;
	unsigned char ReadError = 0;

	printf("\n\rSunbeam D-IC QR READ\n\r");
    //### Flash Read ###
    //power.on vpp  
	
	//aux.write 0x0451 0x81 			#256byte read enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);

	//#Flash Read Init
	//## Seq1 Unlock ##  
	//aux.write.sb 0xA0 0x0000 0x75        	#PWD1 UNLOCK
	DP_Write(0x31, 9, 0x00, 0x20, 0x10, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x75);  
	  
	//aux.write.sb 0xF1 0x0000 0xF1 0xA2  	#PWD2 UNLOCK
	DP_Write(0x31, 10, 0x00, 0x20, 0x10, 0x01, 0xF1, 0x00, 0x00, 0x00, 0xF1, 0xA2);

	//aux.write.sb 0x6F 0x0000 0xFF 0x80     #Set_MEM_Sel_to_FlashBuffer
	DP_Write(0x31, 10, 0x00, 0x20, 0x10, 0x01, 0x6F, 0x00, 0x00, 0x00, 0xFF, 0x80);  
  
	
	//## Seq2 flash load setting ##  
	//aux.write.sb 0xC1 0x0000 0x06 0x00 0x00 0x00 0x00 0x00 0x00 0x50 0x00	#Enable FlashWrite
	DP_Write(0x31, 17, 0x00, 0x20, 0x10, 0x08, 0xC1, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x00);  
	  
	//aux.write.sb 0xC0 0x0000 0x01								#Flash exe Inst
	DP_Write(0x31, 9, 0x00, 0x20, 0x10, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x01);  

	
	//aux.write.sb 0xC1 0x0000 0x01 0x00 0x02 0x00 0x00 0x00 0x00 0x58 0x00     #Enable_statusreg_quad
	DP_Write(0x31, 17, 0x00, 0x20, 0x10, 0x08, 0xC1, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x58, 0x00);  
	  
	//aux.write.sb 0xC0 0x0000 0x01								#Flash exe Inst
	DP_Write(0x31, 9, 0x00, 0x20, 0x10, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x01); 

	delay_m(20);

	//#Flash Read Setting _ ADDR & Length
	//aux.write.sb 0xC1 0x0000 0x6B 0x1F 0xFF 0x00 0x00 0x00 0x5C 0xAD            #1FF000 173byte read
	DP_Write(0x31, 16, 0x00, 0x20, 0x10, 0x07, 0xC1, 0x00, 0x00, 0x00, 0x6B, 0x1F, 0xFF, 0x00, 0x00, 0x00, 0x5C, 173);  
	  
	//aux.write.sb 0xC0 0x0000 0x01								#Flash exe Inst
	DP_Write(0x31, 9, 0x00, 0x20, 0x10, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x01);  
  
	//## Seq3 read flash data ##  
	//#Flash Read by aux
	//byte[] Read_2E = ReadData_DP_SB256(0x2E, 0, 173, 0);
	DP_Write(0x31, 8, 0x00, 0x20, 0x13, (173 - 1), 0x00, 0x2E, 0x00, 0x00);	  
	delay_m(10);
	DPM7K_Read_Fun(0x33, 0xFA, 173);

	//printf("************ addr : 0x%02X ************\n\r", addr); 
	for (index = 0; index < 173; index++)
	{
		Result[index] = read_table[index];
		//printf("Result[%d], read_table[%d], ", (index + addr), index); 
	} 
	//printf("\n\r");
	
	printf("QR READ \n\r"); 
	
	for (index = 0; index < 173; index++)
	{
		if(Result[index] == 0xFF)	printf("0x%02X, ", Result[index]); 
		else                        printf("%c",Result[index]);
	}
	printf("\n\r");
		
	return ReadError;
}

void D970_LUT_Read(unsigned char *Result)
{
	unsigned char index = 0;
	//unsigned char Buff[255];
	unsigned short addr = 0;// i = 0;
	unsigned char addr_h, addr_m, addr_l;
    //unsigned int Barcode_Fls_Base = 0x0FF000;
	unsigned char ReadError = 0;

	printf("\n\rD970 LUT_READ\n\r");
    //### Flash Read ###
    //power.on vpp  

	for(addr=0x1000; addr < 0x2CAF0; addr += 0x1000)
	{
	    addr_h = (addr >> 16) & 0xFF;
		addr_m = (addr >> 8) & 0xFF;
		addr_l = (addr >> 0) & 0xFF;
			
		//## Seq1 Unlock ##  
		// command.DP_Write(0xA0, 0x00, new byte[] { 0x3A });
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);  
		  
		//command.DP_Write(0xF1, 0x00, new byte[] { 0xF1, 0xA2 });
		DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	  
		// command.DPCD_Write(0x04, 0x51, new byte[] { 0x81 });
		DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
		  
		//## Seq2 flash load setting ##  
		//command.DP_Write(0xC0, 0x00, new byte[] { 0x6B });
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  
		  
		//command.DP_Write(0xC0, 0x04, addr);
		DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x01, 0xC0, 0x00, 0x00, addr_h, addr_m, addr_l);  
		  
		//command.DP_Write(0xC0, 0x00, new byte[] { 0x6B });
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  
		  
		//command.DP_Write(0xC0, 0x01, new byte[] { 0x00, 0x01, 0x00 });
		DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x01, 0x00); 
	  
		//command.DP_Write(0xC0, 0x17, new byte[] { 0x01 }); 
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x17, 0xC0, 0x00, 0x00, 0x01);  
		   
		//dp.write.ob 0xC00B 0x08  
		DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x08);    
	  
		//## Seq3 read flash data ##  
		DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 0xFF, 0x00, 0xC1, 0x00, 0x00);	  
		//delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 256);
	}
}

unsigned char D99X_QR_ERASE(void)
{
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

    printf("\n\rMathon D-IC QR ERASE\n\r");
	//power.off vpp #SPI_WPB=6V  
	//### A19 Barcode Write in Flash #####################################
	//dp.write.ob 0xA000 0x5B   # Unlock CMD2 REG (Group 1) 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);   
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  	  
  
	//dp.write.ob 0xC000 0x35  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x35);  
  
	//dp.write.ob 0xC00A 0x10  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
  
	//dp.write.ob 0xC00B 0x04  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  
  
	//dp.write.ob 0xC000 0x31  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x31);  
  
	//dp.write.ob 0xC00A 0x10  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
  
	//dp.write.ob 0xC009 0x04  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x09, 0xC0, 0x00, 0x00, 0x04);  
  
	//dp.write.ob 0xC00B 0x02  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x02);  
  
	//dp.write.ob 0xC000 0x35  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x35);  
  
	//dp.write.ob 0xC00A 0x10  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
  
	//dp.write.ob 0xC00B 0x04  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  
  
	//dp.write.ob 0xC000 0x20  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);  
  
	//dp.write.ob 0xC004 0x1F 0xF0 0x00  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x1F, 0xF0, 0x00);  

	//dp.write.ob 0xC00B 0x20  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
  
	//dp.write.ob 0xC000 0x05  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x05);  

	//dp.write.ob 0xC00A 0x10  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
  
	//dp.write.ob 0xC00B 0x04  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  

	//dp.read.ob 0xC016 1
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,  0x16, 0xC0, 0x00, 0x00);	  
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);

	if(read_table[0] == 0x00)		ERROR_FLAG = 0;	
	else							ERROR_FLAG = 1;

	printf("Erase Status : 0x%02X\r\n", read_table[0]); 
     return ERROR_FLAG;
}


unsigned char D99X_QR_WRITE(unsigned char *QR_Data)
{
	unsigned char addr = 0;
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

	printf("\n\rMathon D-IC QR WRITE\n\r");

	//power.off vpp #SPI_WPB=6V  
	//### Write Code ######################################################################  
	//### Seq0 Unlock ###################################  
	//dp.write.ob 0xA000 0x5B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);  
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  	  
  
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	  
	//power.on vpp #SPI_WPB=1.8V  
	//dp.write.ob 0xC000 0x35# MANU_COMMAND[7:0]=0x35  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x35);  
  
	//dp.write.ob 0xC00A 0x10# STATUS_SIZE[1:0]=1 Bytes  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);   
  
	//dp.write.ob 0xC00B 0x04# F_MANU_03=enable  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  
	//delay 120  
	delay_m(120);    
  
	//dp.write.ob 0xC000 0x31# MANU_COMMAND[7:0]=0x31  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x31);    
  
	//dp.write.ob 0xC00A 0x20# STATUS_SIZE[1:0]=1 Bytes  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x20);  	  
  
	//dp.write.ob 0xC007 0x00 0x02 0x00# MANU_WR_STATUS[23:0]  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x07, 0xC0, 0x00, 0x00, 0x00, 0x02, 0x00);  
  
	//dp.write.ob 0xC00B 0x02# F_MANU_02=enable  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x02);  
	//delay 120  
	delay_m(120);  
  
	//dp.write.ob 0xC000 0x35# MANU_COMMAND[7:0]=0x35  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x35);  
  
	//dp.write.ob 0xC00A 0x10# STATUS_SIZE[1:0]=1 Bytes  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
  
	//dp.write.ob 0xC00B 0x04# F_MANU_03=enable  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);   
	//delay 120  
	delay_m(120);   
  
	//### Seq1 Double page Buffer Seting ##################################################################  
	//dp.write.ob 0xC000 0x32  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x32);  
  
	//dp.write.ob 0xC004 0x1F 0xF0 0x00# Barcode in flash Address, D901 16Mbit, 0x1FF000  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x1F, 0xF0, 0x00);   
  
	//dp.write.ob 0xC001 0x00 0x00 0xB0# Write Size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0xB0);  
  
	//dp.write.ob 0xC00A 0x21  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x21);    

	//### Seq2 Write double page buffer ###################################################################  
	//dp.write.ob 0xC0E9 0x00# AUX page Sel = 0 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x00);  
	
	//## Barcode info Data 176 byte - test value  
	for (addr = 0; addr < 0xB0; addr += 0x10)
	{
		DP_Write(0x31, 24, 0x00, 0x20, 0x0A, 0x0F, addr, 0xC1, 0x00, 0x00, 
				           QR_Data[addr + 0], QR_Data[addr + 1], QR_Data[addr + 2], QR_Data[addr + 3], QR_Data[addr + 4], QR_Data[addr + 5], QR_Data[addr + 6], QR_Data[addr + 7], 
				           QR_Data[addr + 8], QR_Data[addr + 9], QR_Data[addr + 10], QR_Data[addr + 11], QR_Data[addr + 12], QR_Data[addr + 13], QR_Data[addr + 14], QR_Data[addr + 15]);  		  
	   delay_m(10);
	}
	//### Seq3 Program Start ###############################################################################  
	//dp.write.ob 0xC0E9 0x01# AUX page Sel = 0 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x01);  
  
	//dp.write.ob 0xC000 0x32  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x32);  

	//dp.write.ob 0xC00B 0x10# Program Start  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x10);  
	delay_m(500);
	
	//dp.read.ob 0xC0D1 0x01# Status Read  
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,	0xD1, 0xC0, 0x00, 0x00);  
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);
	
	if(read_table[0] == 0x00)		ERROR_FLAG = 0; 
	else							ERROR_FLAG = 1;

	delay_m(500);

	return ERROR_FLAG;
}

unsigned char D99X_EEP_QRCode_Read(unsigned char *Result)
{
	unsigned char index = 0;
	unsigned char addr = 0;// i = 0;
	unsigned char ReadError = 0;

    printf("\n\rMathon D-IC QR READ\n\r");

    //### Flash Read ###
    //power.on vpp  
	//## Seq1 Unlock ##  	//dp.write.ob 0xA000 0x5B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);    
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	  
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	  
	//dp.write.ob 0xC0E9 0x00   # code ì¶”ê? ?? 
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x00);  
	
	//## Seq2 flash load setting ##  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  

	//dp.write.ob 0xC004 0x1F 0xF0 0x00 # Barcode Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x1F, 0xF0, 0x00);  

	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  
	  
	//dp.write.ob 0xC001 0x00 0x00 0xB0 # Read size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0xB0);  
	  
	//dp.write.ob 0xC017 0x01  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x17, 0xC0, 0x00, 0x00, 0x01);  
	  
	//dp.write.ob 0xC0E9 0x00
	//DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x00);  
	  
	//dp.write.ob 0xC00B 0x08  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x08);  
	  
	//## Seq3 read flash data ##  
	//dp.read.ob 0xC100 16      	//dp.read.ob 0xC110 16      	//dp.read.ob 0xC120 16      	//dp.read.ob 0xC130 16   
	//dp.read.ob 0xC140 16       	//dp.read.ob 0xC150 16      	//dp.read.ob 0xC160 16      	//dp.read.ob 0xC170 16    
	//dp.read.ob 0xC180 16      	//dp.read.ob 0xC190 16       	//dp.read.ob 0xC1A0 16  
	for (addr = 0; addr < 0xB0; addr += 0x10)
	{
		DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 16, addr, 0xC1, 0x00, 0x00);
		  
		delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 16);

		//printf("************ addr : 0x%02X ************\n\r", addr); 
		for (index = 0; index < 16; index++)
		{
			Result[index + addr] = read_table[index];
			//printf("Result[%d], read_table[%d], ", (index + addr), index); 
		} 
		//printf("\n\r");
	}
	printf("QR READ \n\r"); 
	
	for (index = 0; index < 173; index++)
	{
		/*if(Result[index] == 0xCD && ReadError == 0)
		{
			ReadError = 1; 
			printf("[%d] Read Data = %c , ReadError : 1\n\r", index, Result[index]); 
			continue;
		}*/
		if(Result[index] == 0xFF)	printf("0x%02X, ", Result[index]); 
		else                        printf("%c",Result[index]);
	}
	printf("\n\r");

	return ReadError;
}
#endif

#if 1
unsigned char D96X_CarrierJig_ERASE(void)
{
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

    printf("\n\rOrbit D-IC CarrierJig ERASE\n\r");
	//power.off vpp #SPI_WPB=6V  
	//### A19 Barcode Write in Flash ############################################ 
	//## Seq0 Unlock ##  	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);  
	  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	  
	//dp.write.ob 0xC200 0x01		# manual_pwron_trig = 1  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);  
	  
	//dp.write.ob 0xC300 0x55		# Auto_PWR_ON = 0x55  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x55);  
	  			
	//dp.write.ob 0xC000 0x20 			# MANU_COMMAND[7:0]=0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);  
	 
	//dp.write.ob 0xC004 0x0F 0xF1 0x20		# Flash Address
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x20);  
	  
	//dp.write.ob 0xC00B 0x20 			# F_MANU_06(erase)=enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
	  
	//delay 200
	delay_m(200);
	
	//dp.write.ob 0xC000 0x50
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x50);  
	  
	//dp.write.ob 0xC00A 0x10
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);  
	  
	//dp.write.ob 0xC00B 0x04
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  
	 
	//dp.read.ob 0xC016 1
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,  0x16, 0xC0, 0x00, 0x00);  
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);

	if(read_table[0] == 0x00)		ERROR_FLAG = 0;	
	else							ERROR_FLAG = 1;
	printf("Erase Status : 0x%02X\r\n", read_table[0]); 

    return ERROR_FLAG;
}


unsigned char D96X_CarrierJig_WRITE(unsigned char *JIG_Data)
{
	unsigned char addr = 0;
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

	printf("\n\rOrbit D-IC CarrierJIG WRITE\n\r");

	//power.off vpp #SPI_WPB=6V  
	//### A19 Barcode Write in Flash ########################################
	//## Seq0 Unlock ##  	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);  
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	  
	//dp.write.ob 0xC200 0x01		# manual_pwron_trig = 1  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);    
  
	//dp.write.ob 0xC300 0x55		# Auto_PWR_ON = 0x55  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x55);  
	  
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	  
	//power.on vpp #SPI_WPB=6V  
	//## Seq1 Double page Buffer Seting ##  
	//dp.write.ob 0xC000 0x32  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x32);  
	  
	//dp.write.ob 0xC004 0x0F 0xF1 0x20	# Carrier in flash Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x20);  
  
	//dp.write.ob 0xC001 0x00 0x00 0x20	# Write Size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x20);   
  
	//dp.write.ob 0xC00A 0x21  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x21);  
  
	//## Seq2 Write double page buffer ##  
	//dp.write.ob 0xC0C2 0x00	# AUX page Sel = 0 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x00);  
	  
	//##  Carrier info Data 17 byte - test value  
	for (addr = 0x00; addr < 0x10; addr += 0x10)
	{
		DP_Write(0x31, 24, 0x00, 0x20, 0x0A, 0x0F, addr, 0xC1, 0x00, 0x00, 
				           JIG_Data[addr + 0], JIG_Data[addr + 1], JIG_Data[addr + 2], JIG_Data[addr + 3], JIG_Data[addr + 4], JIG_Data[addr + 5], JIG_Data[addr + 6], JIG_Data[addr + 7], 
				           JIG_Data[addr + 8], JIG_Data[addr + 9], JIG_Data[addr + 10], JIG_Data[addr + 11], JIG_Data[addr + 12], JIG_Data[addr + 13], JIG_Data[addr + 14], JIG_Data[addr + 15]);  	
	}
   
	//dp.write.ob 0xC0C2 0x01	# AUX page Sel = 1 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x01);  
	  
	//## Seq3 Program Start ##  
	//dp.write.ob 0xC00B 0x10	# Program Start  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x10);  
	  
	//dp.read.ob 0xC0AC 0x01	# Status Read  
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,	0xAC, 0xC0, 0x00, 0x00); 
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);
	
	if(read_table[0] == 0x00)		ERROR_FLAG = 0; 
	else							ERROR_FLAG = 1;

	return ERROR_FLAG;
}


unsigned char D99X_EEP_CarrierJig_Read(unsigned char *Result)
{
	unsigned char index = 0;
	unsigned char addr = 0;// i = 0;
	unsigned char ReadError = 0;

    printf("\n\rMathon D-IC CarrierJig READ\n\r");
    //power.on vpp  
	//## Seq1 Unlock ##  
	//dp.write.ob 0xA000 0x5B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);    
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	  
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	  
	//dp.write.ob 0xC0E9 0x00   # code ì¶”ê? ?? 
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x00);  
	
	//## Seq2 flash load setting ##  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  


	//dp.write.ob 0xC004 0x1F 0xF0 0x00 # CarrierJig Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x1F, 0xF1, 0x20);  
	
	  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  
	  
	//dp.write.ob 0xC001 0x00 0x00 0x20 # Read size   17(32)
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x20);  
	  
	//dp.write.ob 0xC017 0x01  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x17, 0xC0, 0x00, 0x00, 0x01);  
	  
	//dp.write.ob 0xC0E9 0x00
	//DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x00);  
	  
	//dp.write.ob 0xC00B 0x08  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x08);  	  
  
	//## Seq3 read flash data ##  
	//dp.read.ob 0xC100 16      	//dp.read.ob 0xC110 16      	//dp.read.ob 0xC120 16      	//dp.read.ob 0xC130 16   
	//dp.read.ob 0xC140 16       	//dp.read.ob 0xC150 16      	//dp.read.ob 0xC160 16      	//dp.read.ob 0xC170 16    
	//dp.read.ob 0xC180 16      	//dp.read.ob 0xC190 16       	//dp.read.ob 0xC1A0 16  
	for (addr = 0x00; addr < 0x10; addr += 0x10)
	{
		DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 16,  addr, 0xC1, 0x00, 0x00);
		  
		delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 16);

		//printf("************ addr : 0x%02X ************\n\r", addr); 
		for (index = 0; index < 16; index++)
		{
			Result[index + addr] = read_table[index];
			//printf("Result[%d], read_table[%d], ", (index + addr), index); 
		} 
		//printf("\n\r"); 
	}

	printf("Carr_Read\n\r");
	for (index = 0; index < 17; index++)
	{
		/*if(Result[index] == 0xCD && ReadError == 0)
		{
			ReadError = 1; 
			printf("[%d] Read Data = %c , ReadError : 1\n\r", index, Result[index]); 
			continue;
		}*/
		if(Result[index] == 0xFF)	printf("0x%02X, ", Result[index]); 
		else                        printf("%c",Result[index]);
	}
	printf("\n\r");
	
	return ReadError;
}
#endif

#if 1
unsigned char D96X_uFlex_ERASE(void)
{
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

	printf("\n\rOrbit D-IC uFlex ERASE\n\r");
	//power.off vpp #SPI_WPB=6V   
	//### A19 Barcode Write in Flash ################################################  
	//## Seq0 Unlock ##  	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);  
	  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);    
  
	//dp.write.ob 0xC200 0x01		# manual_pwron_trig = 1  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);   
  
	//dp.write.ob 0xC300 0x55		# Auto_PWR_ON = 0x55  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x55);  
			
	//dp.write.ob 0xC000 0x20 			# MANU_COMMAND[7:0]=0x20
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);  
	
	//dp.write.ob 0xC004 0x0F 0xF1 0x00		# Flash Address
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x00);  
	   
	//dp.write.ob 0xC00B 0x20 			# F_MANU_06(erase)=enable
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);  
	delay_m(200);
	
	//dp.write.ob 0xC000 0x50
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x50);    
	
	//dp.write.ob 0xC00A 0x10
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);   
	
	//dp.write.ob 0xC00B 0x04
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);  

	//dp.read.ob 0xC016 1
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,  0x16, 0xC0, 0x00, 0x00);  
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);

	if(read_table[0] == 0x00)		ERROR_FLAG = 0;	
	else							ERROR_FLAG = 1;
	printf("Erase Status : 0x%02X\r\n", read_table[0]); 
 
     return ERROR_FLAG;
}

unsigned char D96X_uFlex_WRITE(unsigned char *uFlex_Data)
{
	unsigned char addr = 0;
	unsigned char ERROR_FLAG = 0;	//ok : 0, ng : 1

	printf("\n\rOrbit D-IC uFlex WRITE\n\r");

	//power.off vpp #SPI_WPB=6V  
	//### A19 Barcode Write in Flash ###################################################  
	//## Seq0 Unlock ##  	//dp.write.ob 0xA000 0x3A  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);  
	  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  	  
  
	//dp.write.ob 0xC200 0x01		# manual_pwron_trig = 1  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);  	  
  
	//dp.write.ob 0xC300 0x55		# Auto_PWR_ON = 0x55  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC3, 0x00, 0x00, 0x55);  	  

	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  	  
  
	//power.on vpp #SPI_WPB=6V  
	//## Seq1 Double page Buffer Seting ##  
	//dp.write.ob 0xC000 0x32  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x32);  	  
  
	//dp.write.ob 0xC004 0x0F 0xF1 0x00	# Barcode in flash Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x0F, 0xF1, 0x00);    
  
	//dp.write.ob 0xC001 0x00 0x00 0x20	# Write Size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x20);    
  
	//dp.write.ob 0xC00A 0x21  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x21);    
  
	//## Seq2 Write double page buffer ##  
	//dp.write.ob 0xC0C2 0x00	# AUX page Sel = 0 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x00);    

	//## uFlex info Data 22 byte - test value  
	for (addr = 0; addr < 0x20; addr += 0x10)
	{
		DP_Write(0x31, 24, 0x00, 0x20, 0x0A, 0x0F, addr, 0xC1, 0x00, 0x00, 
				           uFlex_Data[addr + 0], uFlex_Data[addr + 1], uFlex_Data[addr + 2], uFlex_Data[addr + 3], uFlex_Data[addr + 4], uFlex_Data[addr + 5], uFlex_Data[addr + 6], uFlex_Data[addr + 7], 
				           uFlex_Data[addr + 8], uFlex_Data[addr + 9], uFlex_Data[addr + 10], uFlex_Data[addr + 11], uFlex_Data[addr + 12], uFlex_Data[addr + 13], uFlex_Data[addr + 14], uFlex_Data[addr + 15]);  	
	}
   
	//dp.write.ob 0xC0C2 0x01	# AUX page Sel = 1 page  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xC2, 0xC0, 0x00, 0x00, 0x01);  
	  
	//## Seq3 Program Start ##  
	//dp.write.ob 0xC00B 0x10	# Program Start  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x10);  
	  
	//dp.read.ob 0xC0AC 0x01	# Status Read  
	DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 1,	0xAC, 0xC0, 0x00, 0x00); 
	delay_m(10);
	
	DPM7K_Read_Fun(0x33, 0xFA, 1);
	
	if(read_table[0] == 0x00)		ERROR_FLAG = 0; 
	else							ERROR_FLAG = 1;

	return ERROR_FLAG;

}

unsigned char D99X_EEP_uFlex_Read(unsigned char *Result)
{
	unsigned char index = 0;
	unsigned char addr = 0;// i = 0;
	unsigned char ReadError = 0;


    printf("\n\rMathon D-IC uFlex READ\n\r");
    //### Flash Read ###
    //power.on vpp  
	//## Seq1 Unlock ##  	//dp.write.ob 0xA000 0x5B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x5B);    
  
	//dp.write.ob 0xF100 0xF1 0xA2  
	DP_Write(0x31, 10, 0x00, 0x20, 0x0A, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);  
	  
	//dp.write 0x0451 0x81  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x51, 0x04, 0x00, 0x00, 0x81);  
	  
	//dp.write.ob 0xC0E9 0x00   # code ì¶”ê? ?? 
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x00);  
	
	//## Seq2 flash load setting ##  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  

	//dp.write.ob 0xC004 0x1F 0xF1 0x00 # UFlex Address  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x1F, 0xF1, 0x00);  
	  
	//dp.write.ob 0xC000 0x6B  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);  
	  
	//dp.write.ob 0xC001 0x00 0x00 0x20 # Read size  
	DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x20);  
	  
	//dp.write.ob 0xC017 0x01  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x17, 0xC0, 0x00, 0x00, 0x01);  
	  
	//dp.write.ob 0xC0E9 0x00
	//DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0xE9, 0xC0, 0x00, 0x00, 0x00);  
	  
	//dp.write.ob 0xC00B 0x08  
	DP_Write(0x31, 9, 0x00, 0x20, 0x0A, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x08);  
	  
	//## Seq3 read flash data ##  
	//dp.read.ob 0xC100 16      	//dp.read.ob 0xC110 16      	//dp.read.ob 0xC120 16      	//dp.read.ob 0xC130 16   
	//dp.read.ob 0xC140 16       	//dp.read.ob 0xC150 16      	//dp.read.ob 0xC160 16      	//dp.read.ob 0xC170 16    
	//dp.read.ob 0xC180 16      	//dp.read.ob 0xC190 16       	//dp.read.ob 0xC1A0 16  
	for (addr = 0; addr < 0x20; addr += 0x10)
	{
		DP_Write(0x31, 8, 0x00, 0x20, 0x0B, 16,  addr, 0xC1, 0x00, 0x00);
		  
		delay_m(10);
		DPM7K_Read_Fun(0x33, 0xFA, 16);

		//printf("************ addr : 0x%02X ************\n\r", addr); 
		for (index = 0; index < 16; index++)
		{
			Result[index + addr] = read_table[index];
			//printf("Result[%d], read_table[%d], ", (index + addr), index); 
		} 
		//printf("\n\r"); 
	}
	
	printf("uFlex_Read\n\r");
	for (index = 0; index < 22; index++)
	{
		/*if(Result[index] == 0xCD && ReadError == 0)
		{
			ReadError = 1; 
			printf("[%d] Read Data = %c , ReadError : 1\n\r", index, Result[index]); 
			continue;
		}*/
		if(Result[index] == 0xFF)	printf("0x%02X, ", Result[index]); 
		else                        printf("%c",Result[index]);
	}
	printf("\n\r");
		
	return ReadError;
}
#endif

#if 0
void TSP_Display_Off(void)
{
	//dp.write 0x0600 0x02 # POWER_STATE OFF  
	DP_Write(0x31, 9, 0x00, 0x20, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x02);
	
	delay_m(50);	
		//dp.video.disable 04h  10h 01h 00h
    DP_Write(0x31, 4, 0x04, 0x10, 0x01, 0x00);

    
    //dp.link.disable
    DP_Write(0x31, 4, 0x04, 0x10, 0x03, 0x00);

    //dp.lane.disable //         06h   10h   01h   00h   LANE0 LANE1 LANE2 LANE3
    DP_Write(0x31, 8, 0x06, 0x10, 0x01, 0x00, 0x01, 0x01, 0x01, 0x01);

    //dp.alpm.disable // 08h    10h 01h 00h
    DP_Write(0x31, 4, 0x08, 0x10, 0x01, 0x00);
}
#endif

#if 1
void FLASH_Write_Ack(void)
{
	unsigned short ncnt=0;
	unsigned char Status;

	DPM7K_SPI_CLK_LOW; //SPI_CLK_Init 	
	DPM7K_SPI_CS_LOW;	//CS_Enable	
	//delay_u(2);	
	Write_Command_SPI(0x30);
	Write_Data_SPI(0x01);
	//delay_u(2);
	DPM7K_SPI_CS_HIGH;	 //CS_Disable 	

    if(B_TimeOut == 0)
    {
		while(ncnt < 100)
		{
			delay_u(DP_Time);
			Status = 1;
			Status = DpReadForPNCStatus();//DPM_Status_read();
			if(Status)	ncnt++;
			else
			{
				//printf("Flash_DPAck OK : %d\r\n", ncnt);
				ncnt=0;
				break;
			}
			if(ncnt == 99)
			{
			    B_TimeOut = 1;
				ncnt=0; 
				printf("Flash_DPAck NG \r\n");
				break;
			}
		}
   	}
}


char OC_DATA_Write(unsigned char* pBuff, unsigned int nSize)
{
	unsigned int i = 0;
	unsigned int j = 0;
	
	lpOC_FR_WE_PACKET pPacket = (lpOC_FR_WE_PACKET) pBuff;

	printf("\r\nPacketType : %d, pPacket->ParaLength = %d, pPacket->flag = %d, Addr : 0x%08X,  MODE = %d \r\n",  pPacket->PacketType, pPacket->ParaLength, pPacket->flag, pPacket->Addr, pPacket->mode);

	if(pPacket->flag == 1)
	{
		Total_Length = 0;
	}
	Total_Length = Total_Length + pPacket->ParaLength;	

    // SDP WRITE MODE
	// NLA : 1584 byte , PUCC : 626,652 byte(60,160(235 * 32 * 8) * 10 + 25,052) , PUCT1 : 24,192 byte , PUCT3 : 46,080 byte 
	unsigned int count = 0;
	unsigned int etc = 0;

	if(pPacket->ParaLength < 32)
	{
		DPM7K_SPI_CLK_LOW; //SPI_CLK_Init 	
		DPM7K_SPI_CS_LOW; //CS_Enable		
		//delay_u(5);
		Write_Command_SPI(0x31);
		Write_Data_SPI(0x00); //dp.sdp.md.write CMD ID0
		Write_Data_SPI(0x20); //dp.sdp.md.write CMD ID1
		Write_Data_SPI(0x07); //dp.sdp.md.write CMD ID2
		Write_Data_SPI(0x1F); //dp.sdp.md.write CMD ID3, Length 32Byte

		if(PocbSetting.gm_MODEL_NAME == D970_OB)
		{
			Write_Data_SPI(0x00); //(pPacket->Addr >> 24) & 0xFF);
			Write_Data_SPI(0x2C); //(pPacket->Addr >> 16) & 0xFF);
			Write_Data_SPI(0x1F); //(pPacket->Addr >> 8) & 0xFF);
			Write_Data_SPI(0x00); //(pPacket->Addr) & 0xFF);
		}
		else if(PocbSetting.gm_MODEL_NAME == D970_SB)
		{
			if(pPacket->mode == 0) //LUT Data Write to SRAM
			{
				Write_Data_SPI(0x6C); //HB0, 6Ch Fixed 
				Write_Data_SPI(0x04); //HB1, 04h Fixed
				Write_Data_SPI(0x1F); //HB2, Payload Length(N-1)
				Write_Data_SPI(0x00); //HB3, 00h Fixed
			}
			else if(pPacket->mode == 1) //LUT Data Write to Page Buffer
			{
				Write_Data_SPI(0x2C); //HB0, 2Ch(Memory Write Start)
				Write_Data_SPI(0x04); //HB1, 04h Fixed
				Write_Data_SPI(0x1F); //HB2, Payload Length(N-1)
				Write_Data_SPI(0x00); //HB3, 00h Fixed
			}
		}

		for(j = 0 ; j < pPacket->ParaLength ; j++)
		{
			Write_Data_SPI(pBuff[Data_Header + j]);
		}
		for(j=pPacket->ParaLength; j<32; j++)	Write_Data_SPI(0x00);	
		//delay_u(5);
		DPM7K_SPI_CS_HIGH;	 	//CS_Disable 	

		FLASH_Write_Ack();

	}
	else
	{
		//////////////////////////////////////////////////////////////
		// First Line Transmission
		//////////////////////////////////////////////////////////////
		DPM7K_SPI_CLK_LOW; //SPI_CLK_Init 	
		DPM7K_SPI_CS_LOW; //CS_Enable			
		//delay_u(5);
		Write_Command_SPI(0x31);
		Write_Data_SPI(0x00); //dp.sdp.md.write CMD ID0
		Write_Data_SPI(0x20); //dp.sdp.md.write CMD ID1
		Write_Data_SPI(0x07); //dp.sdp.md.write CMD ID2
		Write_Data_SPI(0x1F); //dp.sdp.md.write CMD ID3, Length 32Byte 
		
		if(PocbSetting.gm_MODEL_NAME == D970_OB)
		{
			Write_Data_SPI(0x00); //(pPacket->Addr >> 24) & 0xFF);
			Write_Data_SPI(0x2C); //(pPacket->Addr >> 16) & 0xFF);
			Write_Data_SPI(0x1F); //(pPacket->Addr >> 8) & 0xFF);
			Write_Data_SPI(0x00); //(pPacket->Addr) & 0xFF);
		}
		else if(PocbSetting.gm_MODEL_NAME == D970_SB)
		{			
			if(pPacket->mode == 0) //LUT Data Write to Page Buffer
			{
				Write_Data_SPI(0x6C); //HB0, 6Ch Fixed
				Write_Data_SPI(0x04); //HB1, 04h Fixed
				Write_Data_SPI(0x1F); //HB2, Payload Length(N-1)
				Write_Data_SPI(0x00); //HB3, 00h Fixed
			}
			else if(pPacket->mode == 1) //LUT Data Write to SRAM
			{
				Write_Data_SPI(0x2C); //HB0, 2Ch(Memory Write Start)
				Write_Data_SPI(0x04); //HB1, 04h Fixed
				Write_Data_SPI(0x1F); //HB2, Payload Length(N-1)
				Write_Data_SPI(0x00); //HB3, 00h Fixed
			}
		}

		for(j = 0 ; j < 32 ; j++)
		{
			Write_Data_SPI(pBuff[Data_Header + j]);
		}
		//delay_u(5);
		//printf("0x%02X, 0x%02X, 0x%02X, 0x%02X\r\n", pBuff[12], pBuff[13], pBuff[14], pBuff[15]);
		DPM7K_SPI_CS_HIGH; //CS_Disable 	

		FLASH_Write_Ack();

		//////////////////////////////////////////////////////////////
		// Other Line Transmission
		//////////////////////////////////////////////////////////////
		etc = pPacket->ParaLength%32;
		count = pPacket->ParaLength/32;
		printf("etc : %d,count : %d\r\n", etc,count);
		
		for(i = 2 ; i < count + 1 ; i++) 
		{	
			if(PocbSetting.gm_MODEL_NAME == D970_SB)
			{
				if(pPacket->mode == 0) //LUT Data Write to Page Buffer
				{
					if((i % 9) == 0) //After Transmission of (8*n)th Line(256Byte) is Completed 
					{
						DPM7K_SPI_CLK_LOW; //SPI_CLK_Init 	
						DPM7K_SPI_CS_LOW; //CS_Enable
						//delay_u(5);
						Write_Command_SPI(0x31);
						Write_Data_SPI(0x00); //dp.sdp.md.write CMD ID0
						Write_Data_SPI(0x20); //dp.sdp.md.write CMD ID1
						Write_Data_SPI(0x07); //dp.sdp.md.write CMD ID2
						Write_Data_SPI(0x1F); //dp.sdp.md.write CMD ID3, Length 32Byte 
			
						Write_Data_SPI(0xC0); //HB0, C0h(256Byte Transmission Completed)
						Write_Data_SPI(0x04); //HB1, 04h Fixed
						Write_Data_SPI(0x00); //HB2, 00h Fixed
						Write_Data_SPI(0x00); //HB3, 00h Fixed

						Write_Data_SPI(0x03);

						DPM7K_SPI_CS_HIGH; //CS_Disable
				
						FLASH_Write_Ack();
					}
				}
			}

			DPM7K_SPI_CLK_LOW; //SPI_CLK_Init 	
			DPM7K_SPI_CS_LOW; //CS_Enable
			//delay_u(5);
			Write_Command_SPI(0x31);
			Write_Data_SPI(0x00); //dp.sdp.md.write CMD ID0
			Write_Data_SPI(0x20); //dp.sdp.md.write CMD ID1
			Write_Data_SPI(0x07); //dp.sdp.md.write CMD ID2
			Write_Data_SPI(0x1F); //dp.sdp.md.write CMD ID3, Length 32Byte 

			if(PocbSetting.gm_MODEL_NAME == D970_OB)
			{				
				Write_Data_SPI(0x00); //(pPacket->Addr >> 24) & 0xFF);
				Write_Data_SPI(0x2C); //(pPacket->Addr >> 16) & 0xFF);
				Write_Data_SPI(0x1F); //(pPacket->Addr >> 8) & 0xFF);
				Write_Data_SPI(0x00); //(pPacket->Addr) & 0xFF);
			}
			else if(PocbSetting.gm_MODEL_NAME == D970_SB)
			{
				if(pPacket->mode == 0) //LUT Data Write to Page Buffer
				{
					Write_Data_SPI(0x6C); //HB0, 6Ch Fixed
					Write_Data_SPI(0x04); //HB1, 04h Fixed
					Write_Data_SPI(0x1F); //HB2, Payload Length(N-1)
					Write_Data_SPI(0x00); //HB3, 00h Fixed
				}
				else if(pPacket->mode == 1) //LUT Data Write to SRAM
				{
					Write_Data_SPI(0x3C); //HB0, 3Ch(Memory Write Continue)
					Write_Data_SPI(0x04); //HB1, 04h Fixed
					Write_Data_SPI(0x1F); //HB2, Payload Length(N-1)
					Write_Data_SPI(0x00); //HB3, 00h Fixed
				}
			}

			for(j=0 ; j < 32 ; j++)
			{
				Write_Data_SPI(pBuff[(32*(i-1)) + j + Data_Header]); 				
			}
			//delay_u(5);																		

			DPM7K_SPI_CS_HIGH; //CS_Disable
				
			FLASH_Write_Ack();
		}
		//printf("r: 0x%02X, 0x%02X, 0x%02X, 0x%02X\r\n", pBuff[(32*(count-1)) + 28 + Data_Header], pBuff[(32*(count-1)) + 29 + Data_Header], pBuff[(32*(count-1)) + 30 + Data_Header], pBuff[(32*(count-1)) + 31 + Data_Header]);

		//////////////////////////////////////////////////////////////
		// Incomplete line transmission
		//////////////////////////////////////////////////////////////
		if(etc != 0)
		{
			DPM7K_SPI_CLK_LOW; //SPI_CLK_Init 	
			DPM7K_SPI_CS_LOW; //CS_Enable		
			//delay_u(5);
			Write_Command_SPI(0x31);
			Write_Data_SPI(0x00); //dp.sdp.md.write CMD ID0
			Write_Data_SPI(0x20); //dp.sdp.md.write CMD ID1
			Write_Data_SPI(0x07); //dp.sdp.md.write CMD ID2
			Write_Data_SPI(0x1F); //dp.sdp.md.write CMD ID3, Length 32Byte 
			
			if(PocbSetting.gm_MODEL_NAME == D970_OB)
			{
				Write_Data_SPI(0x00); //(pPacket->Addr >> 24) & 0xFF);
				Write_Data_SPI(0x2C); //(pPacket->Addr >> 16) & 0xFF);
				Write_Data_SPI(0x1F); //(pPacket->Addr >> 8) & 0xFF);
				Write_Data_SPI(0x00); //(pPacket->Addr) & 0xFF);
			}
			else if(PocbSetting.gm_MODEL_NAME == D970_SB)
			{
				if(pPacket->mode == 0) //LUT Data Write to Page Buffer
				{
					Write_Data_SPI(0x6C); //HB0, 6Ch Fixed
					Write_Data_SPI(0x04); //HB1, 04h Fixed
					Write_Data_SPI(etc - 1); //HB2, Remaining Payload Length(N-1)
					Write_Data_SPI(0x00); //HB3, 00h Fixed
				}
				else if(pPacket->mode == 1) //LUT Data Write to SRAM
				{
					Write_Data_SPI(0x3C); //HB0, 3Ch(Memory Write Continue)
					Write_Data_SPI(0x04); //HB1, 04h Fixed
					Write_Data_SPI(etc - 1); //HB2, Remaining Payload Length(N-1)
					Write_Data_SPI(0x00); //HB3, 00h Fixed
				}
			}
			
			for(j=0 ; j < etc ; j++)
			{				
				Write_Data_SPI(pBuff[(32*count) + j + Data_Header]);						
			}
			for(j=etc; j<32; j++)	Write_Data_SPI(0x00); // Very important
			//delay_u(5);
			DPM7K_SPI_CS_HIGH; //CS_Disable
	
		    FLASH_Write_Ack();

			/*for(i = 0 ; i < 16 ; i++) 
			{	
				DPM7K_SPI_CLK_LOW; //SPI_CLK_Init 	
				DPM7K_SPI_CS_LOW;	//CS_Enable
				//delay_u(5);
				Write_Command_SPI(0x31);
				Write_Data_SPI(0x00);
				Write_Data_SPI(0x20);
				Write_Data_SPI(0x07);
				Write_Data_SPI(0x1F); //32 - 1
				
				Write_Data_SPI(0x00); //(pPacket->Addr >> 24) & 0xFF);
				Write_Data_SPI(0x2C);//(pPacket->Addr >> 16) & 0xFF);
				Write_Data_SPI(0x1F);//(pPacket->Addr >> 8) & 0xFF);
				Write_Data_SPI(0x00);//(pPacket->Addr) & 0xFF);


				for(j=0 ; j < 32 ; j++)
				{
					Write_Data_SPI(0x00); 				
				}
				//delay_u(5);
				DPM7K_SPI_CS_HIGH;	 //CS_Disable
					
				FLASH_Write_Ack();
			}*/		
		}
	}
	//delay_m(10);

	printf(" Data Send - Total_Length = %d \r\n",Total_Length);	
	SendOCAckPack(0);
	return 0;	
}

#endif


#if 0
#endif

void ALPM_Enable(void)
{
    DP_Write(0x31, 4, 0x08, 0x10, 0x00, 0x00);  
}
void ALPM_Disable(void) 
{
	DP_Write(0x31, 4, 0x08, 0x10, 0x01, 0x00);	
}

void IDLE_Enable(void)
{
	DP_Write(0x31, 4, 0x04, 0x10, 0x04, 0x00);  
}

void IDLE_Disable(void)
{
	DP_Write(0x31, 4, 0x04, 0x10, 0x05, 0x00);  
}

void IDLE_Interval(unsigned char *pData)
{
	unsigned char higherByte = pData[0];
	unsigned char lowerByte = pData[1];
	
	DP_Write(0x31, 6, 0x14, 0x10, 0x00, 0x00, lowerByte, higherByte);  
}

void DP_DBV_Change(int DBV)
{
	int h_DBV_D = 0;
	int l_DBV_D = 0;
	
	h_DBV_D = (DBV >> 8) & 0xFF;
	l_DBV_D	= (DBV & 0xFF);

	if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == D970_SB)
	{
		//x2846.spi.write  0x0004  0x049E 
		DP_Write(0x31, 12, 0x10, 0xA0, 0x00, 0x00, 
		                   0x08, 0x00, 0x00, 0x00, 
						   l_DBV_D, h_DBV_D, 0x00, 0x00);  
	}
    //if(1)
    //{
		//# 			#HB0 #HB1 #HB2 #HB3  #D0  #D1  #D2	#D3  #D4  #D5  #D6	#D7  #D8  #D9  #D10 #D11 #D13 #D14 #D15 #D16 #D17 #D18 #D19 #D20 #D21 #D22 #D23 #D24 #D25 #D26 #D27 #D28 #D29 #D30 #D31 #D32  
		//dp.sdp.md.write 0x00 0x08 0x1F 0x00 0x00 0x00 0x00 0x00 0xFF 0x9E 0x04 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00  
		DP_Write(0x31, 40, 0x00, 0x20, 0x07, 0x1F, 0x00, 0x08, 0x1F, 0x00,	
					   0x00, 0x00, 0x00, 0x00, 0xFF, l_DBV_D, h_DBV_D, 0x00, 0x00, 0x00,  
					   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,	
					   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,	
					   0x00, 0x00);  
    //}
	//else
	//{
		//dp.write.ob 0x5104 0xFF 0x9E 0x04  
		//DP_Write(0x31, 11, 0x00, 0x20, 0x0A, 0x02, 0x04, 0x51, 0x00, 0x00, 0xFF, l_DBV_D, h_DBV_D);  
	//}

}
void DP_VVB(int Hz)
{
	if(Hz == 120)	GlobalSetting1.Hz_Flag = 0;
	else			GlobalSetting1.Hz_Flag = 1;
	//dp.vvb 10  
	DP_Write(0x31, 10, 0x0A, 0x10, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, Hz);  
}

void DP_XSYNC_EN(void)
{
	//Sync type : [xsync=0, tsc=1, be=2, bs=3, v480=4, tps=5] [vsync=8, sync0=10, sync1=11, bsync0=12, bsync1= 13]
	//dp.tsc 0 250 0 0 # VSYNC wave set
	//gpio3.sync.enable tsc # GPIO3 output set	//GPIO0/GPIO2/GPIO7 disable

	//dp.tsc 0 250 0 0  
	//0x09  0x10  0x01  0x00  0x00  0xFA  0x00  0x00  0x00  0x00  0x00  0x00  
	DP_Write(0x31, 12, 0x09, 0x10, 0x01, 0x00, 0x00, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);  

	//gpio3.sync.enable xsync  
	//0x0F  0x20  0x03  0x00   
	DP_Write(0x31, 4, 0x0F, 0x20, 0x03, 0x00);  
}

void SDPLineMode_En(void)
{
	//SDPLine Mode(HBlank) : dp.mwrite 0x11101038 0x4 
	//dp.mwrite	00h 50h 00h 00h "addr[7:0]"	"addr[15:8]" "addr[23:16]"	"addr[31:24]"	wdata0	wdata1	wdata2	wdata3	... wdataN
	DP_Write(0x31, 9, 0x00, 0x50, 0x00, 0x00, 0x38, 0x10, 0x10, 0x11, 0x04);  

}
void SDPFrameMode_En(void)
{
	//SDPFrame Mode(VBlank) : dp.mwrite 0x11101038 0x0 
	//dp.mwrite	00h 50h 00h 00h "addr[7:0]"	"addr[15:8]" "addr[23:16]"	"addr[31:24]"	wdata0	wdata1	wdata2	wdata3	... wdataN
	DP_Write(0x31, 9, 0x00, 0x50, 0x00, 0x00, 0x38, 0x10, 0x10, 0x11, 0x00);  
}

void FWrite_Init(void)
{
	//dp.write.ob256 0x5104 0xFF 0x01 0x00	
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0x51, 0x00, 0x00, 0xFF, 0x01, 0x00); 
	
	//dp.write.ob256 0x7400 0x00 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0x74, 0x00, 0x00, 0x00);
	
	//dp.write.ob256 0x6F01 0x01 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x01, 0x6F, 0x00, 0x00, 0x01);
	
	//dp.write.ob256 0x2A00 0x83 0x00 0x02 0xBA 0xE8 	
	DP_Write(0x31, 13, 0x00, 0x20, 0x0C, 0x04, 0x00, 0x2A, 0x00, 0x00, 0x83, 0x00, 0x02, 0xBA, 0xE8);
	
	//dp.write.ob256 0xBFF7 0x01 	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0xF7, 0xBF, 0x00, 0x00, 0x01);

	delay_m(100);

	//SDPLine Mode(HBlank) : dp.mwrite 0x11101038 0x4 
	DP_Write(0x31, 9, 0x00, 0x50, 0x00, 0x00, 0x38, 0x10, 0x10, 0x11, 0x04);  
}

void FWrite_CheckSum(void)
{
	//dp.write.ob256 0xC0E4 0x00 0x00 0x02	
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0xE4, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x02);
	
	//dp.write.ob256 0xC01E 0x00 0x10 0x00	
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x1E, 0xC0, 0x00, 0x00, 0x00, 0x10, 0x00); 
	
	//dp.write.ob256 0xC021 0x02 0xBA 0xE8	
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x21, 0xC0, 0x00, 0x00, 0x02, 0xBA, 0xE8); 

	//dp.write.ob256 0xC0E7 0xAA	
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0xE7, 0xC0, 0x00, 0x00, 0xAA); 
	
	//dp.write.ob256 0xC098 0x81	 
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x98, 0xC0, 0x00, 0x00, 0x81); 
	delay_m(500); // very import
	
	//dp.read.ob256 0xC099 0x08 	
	//m DP_READ[8] : 0xBB 0xC5 0xBB 0xC3 0x4C 0x25 0x51 0x98 
	DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 0x08, 0x99, 0xC0, 0x00, 0x00); 
	delay_m(200);
	DPM7K_Read_Fun(0x33, 0xFA, 0x08);

	//dp.read.ob256 0xBFF8 0x08 
	//m DP_READ[8] : 0xBB 0xC5 0xBB 0xC3 0x4C 0x25 0x51 0x98 
	DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 0x08, 0xF8, 0xBF, 0x00, 0x00); 
	delay_m(200);
	DPM7K_Read_Fun(0x33, 0xFA, 0x08);

	//SDPFrame Mode(VBlank) : dp.mwrite 0x11101038 0x0 
	DP_Write(0x31, 9, 0x00, 0x50, 0x00, 0x00, 0x38, 0x10, 0x10, 0x11, 0x00);  
}

void D970_Flash_Erase(void)
{
    unsigned char cnt;
	
	//dp.write.ob256 => Addr : 0x0000A000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);

	//dp.write.ob256 => Addr : 0x0000F100
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);
	
	//dp.write.ob256 => Addr : 0x0000C200
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC2, 0x00, 0x00, 0x01);
	
	//dp.write.ob256 => Addr : 0x0000C000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x01);
	
	//dp.write.ob256 => Addr : 0x0000C00A
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x20);
	
	//dp.write.ob256 => Addr : 0x0000C008
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0x08, 0xC0, 0x00, 0x00, 0x02, 0x00);
	
	//dp.write.ob256 => Addr : 0x0000C00B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x02);
	
	//dp.write.ob256 => Addr : 0x0000C000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x35);
	
	//dp.write.ob256 => Addr : 0x0000C00A
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);
	
	//dp.write.ob256 => Addr : 0x0000C00B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);
	
	//dp.read.ob256 => Addr : 0x0000C016, Length : 1
	//DP_Write(0x31, 9, 0x00 0x20 0x0D 0x00 0x16 0xC0 0x00 0x00);	
	//Read : 0x06,
	while(1)
	{
		delay_m(20);
		//dp.read.ob256 0xC016 0x01 	
		//m DP_READ[1] : 0x00 
		DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 1,  0x16, 0xC0, 0x00, 0x00); 
		delay_m(50);	
		DPM7K_Read_Fun(0x33, 0xFA, 1);
	   
		if(read_table[0] == 0x02)
		{
			printf("Erase Status : OK\r\n"); 
			break;
		}
		else
		{
			printf("Erase Status : NG\r\n"); 
		}
		if(cnt == 99) break;
		cnt++;
	}
	
	//dp.write.ob256 => Addr : 0x0000C000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);
	
	//dp.write.ob256 => Addr : 0x0000C004
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x12, 0x40, 0x00);
	
	//dp.write.ob256 => Addr : 0x0000C00B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);
///////////////////////////////////////////////////////////////////////////////////////////////	
	//dp.write.ob256 => Addr : 0x0000C000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x20);
	
	//dp.write.ob256 => Addr : 0x0000C004
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0xC0, 0x00, 0x00, 0x12, 0x50, 0x00);
	
	//dp.write.ob256 => Addr : 0x0000C00B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x20);
///////////////////////////////////////////////////////////////////////////////////////////////		
	//dp.write.ob256 => Addr : 0x0000C000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x05);
	
	//dp.write.ob256 => Addr : 0x0000C00A
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0A, 0xC0, 0x00, 0x00, 0x10);
	
	//dp.write.ob256 => Addr : 0x0000C00B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x04);
	
	//dp.read.ob256 => Addr : 0x0000C016, Length : 1
	//DP_Write(0x31, 9, 0x00 0x20 0x0D 0x00 0x16 0xC0 0x00 0x00);	
	//Read : 0x00,

	while(1)
	{
		delay_m(20);
		//dp.read.ob256 0xC016 0x01 	
		//m DP_READ[1] : 0x00 
		DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 1,  0x16, 0xC0, 0x00, 0x00); 
		delay_m(20);	
		DPM7K_Read_Fun(0x33, 0xFA, 1);
	   
		if(read_table[0] == 0x00)
		{
			printf("Erase Status : OK\r\n"); 
			break;
		}
		else
		{
			printf("Erase Status : NG\r\n"); 
		}
		if(cnt == 99) break;
		cnt++;
	}
	printf("Erase Status : 0x%02X\r\n", read_table[0]); 

	//dp.write.ob256 => Addr : 0x0000A000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x3A);
	
	//dp.write.ob256 => Addr : 0x0000F100
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0x00, 0xF1, 0x00, 0x00, 0xF1, 0xA2);
	
	//dp.write.ob256 => Addr : 0x00005104
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x04, 0x51, 0x00, 0x00, 0xFF, 0x01, 0x00);
	
	//dp.write.ob256 => Addr : 0x00006F00
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0x00, 0x6F, 0x00, 0x00, 0x00, 0x02);
	
	//dp.write.ob256 => Addr : 0x00002A00 
	DP_Write(0x31, 13, 0x00, 0x20, 0x0C, 0x04, 0x00, 0x2A, 0x00, 0x00, 0x8D, 0x00, 0x00, 0x17, 0x40);// very important
	
	//pPacket->FunName = SDPLine_Mode
	delay_m(100);

	//SDPLine Mode(HBlank) : dp.mwrite 0x11101038 0x4 
	DP_Write(0x31, 9, 0x00, 0x50, 0x00, 0x00, 0x38, 0x10, 0x10, 0x11, 0x04);  
	
}

void D970_Flash_Write_Check(void)
{
	//dp.write.ob256 => Addr : 0x0000C0BE
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0xBE, 0xC0, 0x00, 0x00, 0x00, 0x80);
	
	//dp.write.ob256 => Addr : 0x0000C042
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x42, 0xC0, 0x00, 0x00, 0x12, 0x40, 0x00);
	
	//dp.write.ob256 => Addr : 0x0000C045
	DP_Write(0x31, 11, 0x00, 0x20, 0x0C, 0x02, 0x45, 0xC0, 0x00, 0x00, 0x00, 0x17, 0x40);
	
	//dp.write.ob256 => Addr : 0x0000C0C0
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0xC0, 0xC0, 0x00, 0x00, 0xAA);
	
	//dp.write.ob256 => Addr : 0x0000C078
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x78, 0xC0, 0x00, 0x00, 0x87);
	
	//dp.read.ob256 => Addr : 0x0000C079, Length : 8
	DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 0x07, 0x79, 0xC0, 0x00, 0x00);
	delay_m(200);
	DPM7K_Read_Fun(0x33, 0xFA, 0x08);
	//Read : 0x32, 0xA9, 0xA3, 0x0D, 0x71, 0xA0, 0x26, 0xFA,

	//dp.write.ob256 => Addr : 0x0000C000
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x6B);
	
	//dp.write.ob256 => Addr : 0x0000C001
	DP_Write(0x31, 14, 0x00, 0x20, 0x0C, 0x05, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x10, 0x12, 0x00, 0x00);
	
	//dp.write.ob256 => Addr : 0x0000C017
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x17, 0xC0, 0x00, 0x00, 0x01);
	
	//dp.write.ob256 => Addr : 0x0000C00B
	DP_Write(0x31, 9, 0x00, 0x20, 0x0C, 0x00, 0x0B, 0xC0, 0x00, 0x00, 0x08);
	
	//dp.read.ob256 => Addr : 0x0000C100, Length : 16
	DP_Write(0x31, 8, 0x00, 0x20, 0x0D, 0x0F, 0x00, 0xC1, 0x00, 0x00);
	delay_m(200);
	DPM7K_Read_Fun(0x33, 0xFA, 0x10);
	//Read : 0x02, 0xFE, 0x00, 0x00, 0x00, 0xFF, 0x01, 0x01, 0x00, 0xFE, 0x01, 0xFF, 0x00, 0x00, 0x01, 0xFF,
		
	//dp.write.ob256 => Addr : 0x0000C0BA
	DP_Write(0x31, 10, 0x00, 0x20, 0x0C, 0x01, 0xBA, 0xC0, 0x00, 0x00, 0x1B, 0xFF);
	
	//pPacket->FunName = ALPM_Disable
	
	//dp.write => Addr : 0x00000451
	//DP_Write(0x31, 9, 0x00 0x20 0x00 0x00 0x51 0x04 0x00 0x00 0x81);
	
}


void CIRCLE3_W511_BGR131(void)
{
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));              //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                     //spi.write 0xE3   (r0>>2));      
	DP_Write(0xD0, 2,((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD0, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //spi.write 0xDB   b1 << 2           
	DP_Write(0xDC, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //Spi.write 0xDC   g1<<2
	DP_Write(0xDD, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));        //spi.write 0xDD	  r1 <<2

	DP_Write(0xDE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8)); 	//spi.write 0xDE	 b2 << 2
	DP_Write(0xFE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xFE	 g2<<2	
	DP_Write(0xFF, 2, ((0<< 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));   //spi.write 0xFF	 r2 <<2 
	
	DP_Write(0xFA, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (0>>2), 0x00);                                      //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, ((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD2, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (262>>2), (((262<<6) & 0xFF00) >> 8));                  //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (262>>2), 0x00);                                       //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, ((262 & 0x03)<<4), (((262 & 0x03)<<4) | (262 & 0x03)));
	//DP_Write(0xD3, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (84 & 0xFF), ((84 & 0xFF00) >> 8));                 //spi.write 0xF4    rx0   # radius X0 
	DP_Write(0xF5, 2, (84 & 0xFF), ((84 & 0xFF00) >> 8));                 //spi.write 0xF5    ry0   # radius Y0	
	DP_Write(0xF6, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));                 //spi.write 0xF6    x0    # Center X0 : 101
	DP_Write(0xF7, 2, (280 & 0xFF), ((280 & 0xFF00) >> 8));                 //spi.write 0xF7    y0    # Center Y0 : 201
	DP_Write(0xE8, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE8    rx1   # radius X1
	DP_Write(0xE9, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE9    ry1   # radius Y1
	DP_Write(0xEA, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEA    x1    # Center X1
	DP_Write(0xEB, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEB    y1    # Center Y1 
	DP_Write(0xF0, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF0    x2       # X2(OK)
	DP_Write(0xF1, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF1    y2(NG)   # X3(OK) 
	DP_Write(0xF2, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF2    x3(NG)   # Y2(OK)
	DP_Write(0xF3, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF3    y3       # Y3(OK)
	DP_Write(0xF8, 2, (860 & 0xFF), ((860 & 0xFF00) >> 8));           //spi.write 0xF8    y4    # Y4
	DP_Write(0xF9, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));                   //spi.write 0xF9    w     # W
	
	DP_Write(0xE7, 2, 0x01, 0x00);    
	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
}

void CIRCLE3_W511_BGR373(void)
{
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));              //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                     //spi.write 0xE3   (r0>>2));      
	DP_Write(0xD0, 2,((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD0, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //spi.write 0xDB   b1 << 2    // 0xF8, 0x0F       
	DP_Write(0xDC, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //Spi.write 0xDC   g1<<2      // 0xF8, 0x0F 
	DP_Write(0xDD, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));        //spi.write 0xDD	  r1 <<2 // 0xF8, 0x0F 

	DP_Write(0xDE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8)); 	//spi.write 0xDE	 b2 << 2
	DP_Write(0xFE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xFE	 g2<<2	
	DP_Write(0xFF, 2, ((0<< 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));   //spi.write 0xFF	 r2 <<2 
	
	DP_Write(0xFA, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (0>>2), 0x00);                                      //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, ((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD2, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (746>>2), (((746<<6) & 0xFF00) >> 8));                  //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (746>>2), 0x00);                                       //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, ((746 & 0x03)<<4), (((746 & 0x03)<<4) | (746 & 0x03)));
	//DP_Write(0xD3, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (84 & 0xFF), ((84 & 0xFF00) >> 8));                 //spi.write 0xF4    rx0   # radius X0 
	DP_Write(0xF5, 2, (84 & 0xFF), ((84 & 0xFF00) >> 8));                 //spi.write 0xF5    ry0   # radius Y0	
	DP_Write(0xF6, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));                 //spi.write 0xF6    x0    # Center X0 : 101
	DP_Write(0xF7, 2, (280 & 0xFF), ((280 & 0xFF00) >> 8));                 //spi.write 0xF7    y0    # Center Y0 : 201
	DP_Write(0xE8, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE8    rx1   # radius X1
	DP_Write(0xE9, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE9    ry1   # radius Y1
	DP_Write(0xEA, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEA    x1    # Center X1
	DP_Write(0xEB, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEB    y1    # Center Y1 
	DP_Write(0xF0, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF0    x2       # X2(OK)
	DP_Write(0xF1, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF1    y2(NG)   # X3(OK) 
	DP_Write(0xF2, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF2    x3(NG)   # Y2(OK)
	DP_Write(0xF3, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF3    y3       # Y3(OK)
	DP_Write(0xF8, 2, (860 & 0xFF), ((860 & 0xFF00) >> 8));           //spi.write 0xF8    y4    # Y4
	DP_Write(0xF9, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));                   //spi.write 0xF9    w     # W
	
	DP_Write(0xE7, 2, 0x01, 0x00);    
	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
}

void CIRCLE3_W511_BGR200(void)
{
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT  

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));              //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                     //spi.write 0xE3   (r0>>2));      
	DP_Write(0xD0, 2,((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD0, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //spi.write 0xDB   b1 << 2    // 0xF8, 0x0F       
	DP_Write(0xDC, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //Spi.write 0xDC   g1<<2      // 0xF8, 0x0F 
	DP_Write(0xDD, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));        //spi.write 0xDD	  r1 <<2 // 0xF8, 0x0F 

	DP_Write(0xDE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8)); 	//spi.write 0xDE	 b2 << 2
	DP_Write(0xFE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xFE	 g2<<2	
	DP_Write(0xFF, 2, ((0<< 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));   //spi.write 0xFF	 r2 <<2 
	
	DP_Write(0xFA, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (0>>2), 0x00);                                      //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, ((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD2, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (400>>2), (((400<<6) & 0xFF00) >> 8));                  //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (400>>2), 0x00);                                       //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, ((400 & 0x03)<<4), (((400 & 0x03)<<4) | (400 & 0x03)));
	//DP_Write(0xD3, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (84 & 0xFF), ((84 & 0xFF00) >> 8));                 //spi.write 0xF4    rx0   # radius X0 
	DP_Write(0xF5, 2, (84 & 0xFF), ((84 & 0xFF00) >> 8));                 //spi.write 0xF5    ry0   # radius Y0	
	DP_Write(0xF6, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));                 //spi.write 0xF6    x0    # Center X0 : 101
	DP_Write(0xF7, 2, (280 & 0xFF), ((280 & 0xFF00) >> 8));                 //spi.write 0xF7    y0    # Center Y0 : 201
	DP_Write(0xE8, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE8    rx1   # radius X1
	DP_Write(0xE9, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE9    ry1   # radius Y1
	DP_Write(0xEA, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEA    x1    # Center X1
	DP_Write(0xEB, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEB    y1    # Center Y1 
	DP_Write(0xF0, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF0    x2       # X2(OK)
	DP_Write(0xF1, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF1    y2(NG)   # X3(OK) 
	DP_Write(0xF2, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF2    x3(NG)   # Y2(OK)
	DP_Write(0xF3, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF3    y3       # Y3(OK)
	DP_Write(0xF8, 2, (860 & 0xFF), ((860 & 0xFF00) >> 8));           //spi.write 0xF8    y4    # Y4
	DP_Write(0xF9, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));                   //spi.write 0xF9    w     # W
	
	DP_Write(0xE7, 2, 0x01, 0x00);    
	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
}

void CIRCLE3_W374(char hv)
{	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));              //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                     //spi.write 0xE3   (r0>>2));      
	DP_Write(0xD0, 2,((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD0, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((768 << 2)  & 0xFF), (((768<<2)& 0xFF00) >> 8));  //spi.write 0xDB   b1 << 2           
	DP_Write(0xDC, 2, ((768 << 2)  & 0xFF), (((768<<2)& 0xFF00) >> 8));  //Spi.write 0xDC   g1<<2
	DP_Write(0xDD, 2, ((768 << 2)  & 0xFF), (((768<<2)& 0xFF00) >> 8));        //spi.write 0xDD	  r1 <<2

	DP_Write(0xDE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8)); 	//spi.write 0xDE	 b2 << 2
	DP_Write(0xFE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xFE	 g2<<2	
	DP_Write(0xFF, 2, ((0<< 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));   //spi.write 0xFF	 r2 <<2 
	
	DP_Write(0xFA, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (0>>2), 0x00);                                      //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, ((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD2, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (746>>2), (((746<<6) & 0xFF00) >> 8));                  //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (746>>2), 0x00);                                       //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, ((746 & 0x03)<<4), (((746 & 0x03)<<4) | (746 & 0x03)));
	//DP_Write(0xD3, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (200 & 0xFF), ((200 & 0xFF00) >> 8));                 //spi.write 0xF4    rx0   # radius X0 
	DP_Write(0xF5, 2, (200 & 0xFF), ((200 & 0xFF00) >> 8));                 //spi.write 0xF5    ry0   # radius Y0	
	DP_Write(0xF6, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));                 //spi.write 0xF6    x0    # Center X0 : 101
	DP_Write(0xF7, 2, (273 & 0xFF), ((273 & 0xFF00) >> 8));                 //spi.write 0xF7    y0    # Center Y0 : 201
	DP_Write(0xE8, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE8    rx1   # radius X1
	DP_Write(0xE9, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE9    ry1   # radius Y1
	DP_Write(0xEA, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEA    x1    # Center X1
	DP_Write(0xEB, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEB    y1    # Center Y1 
	DP_Write(0xF0, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF0    x2       # X2(OK)
	DP_Write(0xF1, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF1    y2(NG)   # X3(OK) 
	DP_Write(0xF2, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF2    x3(NG)   # Y2(OK)
	DP_Write(0xF3, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF3    y3       # Y3(OK)
	DP_Write(0xF8, 2, (877 & 0xFF), ((877 & 0xFF00) >> 8));           //spi.write 0xF8    y4    # Y4
	DP_Write(0xF9, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));                   //spi.write 0xF9    w     # W

	if(hv == 0)	DP_Write(0xE7, 2, 0x01, 0x00); 
	else        DP_Write(0xE7, 2, 0x00, 0x00); 
	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
}

void CIRCLE3_W511(char hv)
{
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));              //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                     //spi.write 0xE3   (r0>>2));      
	DP_Write(0xD0, 2,((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD0, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //spi.write 0xDB   b1 << 2    // 0xF8, 0x0F       
	DP_Write(0xDC, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));  //Spi.write 0xDC   g1<<2      // 0xF8, 0x0F 
	DP_Write(0xDD, 2, ((1022 << 2)  & 0xFF), (((1022<<2)& 0xFF00) >> 8));        //spi.write 0xDD	  r1 <<2 // 0xF8, 0x0F 

	DP_Write(0xDE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8)); 	//spi.write 0xDE	 b2 << 2
	DP_Write(0xFE, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xFE	 g2<<2	
	DP_Write(0xFF, 2, ((0<< 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));   //spi.write 0xFF	 r2 <<2 
	
	DP_Write(0xFA, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (0>>2), 0x00);                                      //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, ((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));
	//DP_Write(0xD2, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (746>>2), (((746<<6) & 0xFF00) >> 8));                  //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (746>>2), 0x00);                                       //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, ((746 & 0x03)<<4), (((746 & 0x03)<<4) | (746 & 0x03)));
	//DP_Write(0xD3, 2, 0x30, 0x33);    //spi.write 0xD0 0x2220               //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (200 & 0xFF), ((200 & 0xFF00) >> 8));                 //spi.write 0xF4    rx0   # radius X0 
	DP_Write(0xF5, 2, (200 & 0xFF), ((200 & 0xFF00) >> 8));                 //spi.write 0xF5    ry0   # radius Y0	
	DP_Write(0xF6, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));                 //spi.write 0xF6    x0    # Center X0 : 101
	DP_Write(0xF7, 2, (273 & 0xFF), ((273 & 0xFF00) >> 8));                 //spi.write 0xF7    y0    # Center Y0 : 201
	DP_Write(0xE8, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE8    rx1   # radius X1
	DP_Write(0xE9, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xE9    ry1   # radius Y1
	DP_Write(0xEA, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEA    x1    # Center X1
	DP_Write(0xEB, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                 //spi.write 0xEB    y1    # Center Y1 
	DP_Write(0xF0, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF0    x2       # X2(OK)
	DP_Write(0xF1, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF1    y2(NG)   # X3(OK) 
	DP_Write(0xF2, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF2    x3(NG)   # Y2(OK)
	DP_Write(0xF3, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));              //spi.write 0xF3    y3       # Y3(OK)
	DP_Write(0xF8, 2, (877 & 0xFF), ((877 & 0xFF00) >> 8));           //spi.write 0xF8    y4    # Y4
	DP_Write(0xF9, 2, (10 & 0xFF), ((10 & 0xFF00) >> 8));                   //spi.write 0xF9    w     # W
	
	if(hv == 0)	DP_Write(0xE7, 2, 0x01, 0x00); 
	else        DP_Write(0xE7, 2, 0x00, 0x00); 

	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
}


void DPM7K_CIRCLE6(char h0, char h1, char w0, char w1, char w2, char w3)
{
	char type;
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

	DP_Write(0xE2, 2, (1014>>2), (((1014<<6) & 0xFF00) >> 8));              //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (1014>>2), 0x00);                                     //spi.write 0xE3   (r0>>2));   
	DP_Write(0xD0, 2,((1014 & 0x03)<<4), (((1014 & 0x03)<<4) | (1014 & 0x03)));
	//DP_Write(0xD0, 2, 0x30, 0x33);                 //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //spi.write 0xDB   b1 << 2           
	DP_Write(0xDC, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));  //Spi.write 0xDC   g1<<2
	DP_Write(0xDD, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));        //spi.write 0xDD	  r1 <<2

	DP_Write(0xFA, 2, (736>>2), (((736<<6) & 0xFF00) >> 8));                //spi.write 0xFA   ((g2 << 6) & 0xFF00) | (b2 >> 2)
	DP_Write(0xFB, 2, (736>>2), 0x00);                                      //spi.write 0xFB   (r2 >> 2)
	DP_Write(0xD2, 2,((736 & 0x03)<<4), (((736 & 0x03)<<4) | (736 & 0x03)));
	//DP_Write(0xD2, 2, 0x30, 0x33);                   //spi.write 0xD2   ((r2 & 0x3) << 12) | ((g2 & 0x3) << 8) | ((b2 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                  //spi.write 0xFC   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFD, 2, (0>>2), 0x00);                                       //spi.write 0xFD   (r3 >> 2)
	DP_Write(0xD3, 2, ((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03))); 
	//DP_Write(0xD3, 2, 0x30, 0x33);                  //spi.write 0xD3   (r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((376 << 2)  & 0xFF), (((376<<2)& 0xFF00) >> 8));  //spi.write 0xD8   b4 << 2
	DP_Write(0xD9, 2, ((376 << 2)  & 0xFF), (((376<<2)& 0xFF00) >> 8));  //spi.write 0xD9   g4 << 2
	DP_Write(0xDA, 2, ((376 << 2)  & 0xFF), (((376<<2)& 0xFF00) >> 8));  //spi.write 0xDA   r4 << 2
	
	DP_Write(0xF4, 2, (250 & 0xFF), ((250 & 0xFF00) >> 8));                 //spi.write 0xF4    rx0   # radius X0 
	DP_Write(0xF5, 2, (250 & 0xFF), ((250 & 0xFF00) >> 8));                 //spi.write 0xF5    ry0   # radius Y0	
	DP_Write(0xF6, 2, (300 & 0xFF), ((300 & 0xFF00) >> 8));                 //spi.write 0xF6    x0    # Center X0 : 101
	DP_Write(0xF7, 2, (400 & 0xFF), ((400 & 0xFF00) >> 8));                 //spi.write 0xF7    y0    # Center Y0 : 201
	DP_Write(0xF8, 2, (2500 & 0xFF), ((2500 & 0xFF00) >> 8));              //spi.write 0xF8     y1    # Y1

	//spi.write 0x31 0x00 0x38 0x00 0x00 0xXX 0xXX 0xXX # w00 w01 h/v w10 w11 h/v 
	//Spi.write 0x30 0x01

	//CIRCLE_HV[2] "h" 1 ,	"v"  0 
	if(h0 == 0 && h1 == 0)		type = 0x03; // (v,v)
	else if(h0 == 1 && h1 == 0)	type = 0x02; // (h,v)
	else if(h0 == 0 && h1 == 1)	type = 0x01; // (v,h)
	else						type = 0x00; // (h,h)
	
	char w00 = w0 + (16*w1);
	char w11 = w2 + (16*w3);
		
	DP_Write(0x31, 7, 0x00, 0x38, 0x00, 0x00, type, w00, w11);	

	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x37, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
}

void DPM7K_ALIGN_X(void)
{   
    //              r0     r1     r2     r3           r4     r5     x0 y0 rx0 ry0 x1  y1 rx1 rx2  x2  y2  x3  y3   y4   w
    //image.circle3 0 0 0  0 0 0  0 0 0  746 746 746  0 0 0  0 0 0  0  0  0   0   207 96 34  34   206 0   274 2868 2868 1 # D994 UDIR 3pi X
    //image.circle3 0 0 0  0 0 0  0 0 0  746 746 746  0 0 0  0 0 0  0  0  0   0   207 96 34  34   206 500 207 2868 2868 1 # D994 UDIR 3pi
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 
    
    DP_Write(0xE2, 2, 0x00, 0x00); //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2))                 
    DP_Write(0xE3, 2, 0x00, 0x00); //spi.write 0xE3   (r0>>2));            
    DP_Write(0xD0, 2, 0x30, 0x33); //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4)); 
    DP_Write(0xDB, 2, 0x00, 0x00); //spi.write 0xDB   b1 << 2           
    DP_Write(0xDC, 2, 0x00, 0x00); //Spi.write 0xDC   g1<<2
    DP_Write(0xDD, 2, 0x00, 0x00); //spi.write 0xDD   r1 <<2
    DP_Write(0xDE, 2, 0x00, 0x00); //spi.write 0xDE   b2 << 2
    DP_Write(0xFE, 2, 0x00, 0x00); //spi.write 0xFE   g2<<2    
    DP_Write(0xFF, 2, 0x00, 0x00); //spi.write 0xFF   r2 <<2 
    DP_Write(0xFA, 2, 0xBA, 0xBA); //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
    DP_Write(0xFB, 2, 0xBA, 0x00); //spi.write 0xFB   (r3 >> 2)
    DP_Write(0xD2, 2, 0x30, 0x33); //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
    DP_Write(0xFC, 2, 0x00, 0x00); //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
    DP_Write(0xFD, 2, 0x00, 0x00); //spi.write 0xFD   (r4 >> 2)
    DP_Write(0xD3, 2, 0x30, 0x33); //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
    DP_Write(0xD8, 2, 0x00, 0x00); //spi.write 0xD8   b5 << 2
    DP_Write(0xD9, 2, 0x00, 0x00); //spi.write 0xD9   g5 << 2
    DP_Write(0xDA, 2, 0x00, 0x00); //spi.write 0xDA   r5 << 2
    
    DP_Write(0xF4, 2, 0x00, 0x00); //spi.write 0xF4    rx0   //radius X0 
    DP_Write(0xF5, 2, 0x00, 0x00); //spi.write 0xF5    ry0   // radius Y0    
    DP_Write(0xF6, 2, 0x00, 0x00); //spi.write 0xF6    x0    // Center X0
    DP_Write(0xF7, 2, 0x00, 0x00); //spi.write 0xF7    y0    // Center Y0 
    
    DP_Write(0xE8, 2, 0x22, 0x00); //spi.write 0xE8    rx1   // radius X1 // 34
    DP_Write(0xE9, 2, 0x22, 0x00); //spi.write 0xE9    ry1   // radius Y1 // 34
    DP_Write(0xEA, 2, 0xCF, 0x00); //spi.write 0xEA    x1    // Center X1 // 207
    DP_Write(0xEB, 2, 0x60, 0x00); //spi.write 0xEB    y1    // Center Y1 // 96
    
    DP_Write(0xF0, 2, 0xCE, 0x00); //spi.write 0xF0    x2       // X2(OK) // 206 174
    DP_Write(0xF1, 2, 0xCF, 0x00); //spi.write 0xF1    y2(NG)   // X3(OK) // 207 240
    DP_Write(0xF2, 2, 0x00, 0x00); //spi.write 0xF2    x3(NG)   // Y2(OK) // 0
    DP_Write(0xF3, 2, 0x34, 0x0B); //spi.write 0xF3    y3       // Y3(OK) // 2868
    
    DP_Write(0xF8, 2, 0x34, 0x0B); //spi.write 0xF8    y4    // Y4
    DP_Write(0xF9, 2, 0x01, 0x00); //spi.write 0xF9    w     // W
    
    DP_Write(0xE7, 2, 0x01, 0x00);    
    DP_Write(0xE0, 2, 0x01, 0x00);     
    DP_Write(0xE1, 2, 0x34, 0x00);   
    DP_Write(0x90, 2, 0x00, 0x00); //spi.write 0x90 0x0000
}

void DPM7K_ALIGN_Y(void)
{
    //              r0     r1     r2           r3     r4     r5     x0 y0 rx0 ry0 x1  y1 rx1 rx2  x2  y2  x3  y3   y4   w
    //image.circle3 0 0 0  0 0 0  746 746 746  0 0 0  0 0 0  0 0 0  0  0  0   0   207 96 34  34   0   0   0   0    2868 1 # D994 UDIR 3pi Y
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 
    
    DP_Write(0xE2, 2, 0x00, 0x00); //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2))                 
    DP_Write(0xE3, 2, 0x00, 0x00); //spi.write 0xE3   (r0>>2));            
    DP_Write(0xD0, 2, 0x30, 0x33); //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4)); 
    DP_Write(0xDB, 2, 0x00, 0x00); //spi.write 0xDB   b1 << 2           
    DP_Write(0xDC, 2, 0x00, 0x00); //Spi.write 0xDC   g1<<2
    DP_Write(0xDD, 2, 0x00, 0x00); //spi.write 0xDD   r1 <<2
    DP_Write(0xDE, 2, 0x00, 0x00); //spi.write 0xDE   b2 << 2
    DP_Write(0xFE, 2, 0x00, 0x00); //spi.write 0xFE   g2<<2    
    DP_Write(0xFF, 2, 0x00, 0x00); //spi.write 0xFF   r2 <<2 
    DP_Write(0xFA, 2, 0xBA, 0xBA); //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
    DP_Write(0xFB, 2, 0xBA, 0x00); //spi.write 0xFB   (r3 >> 2)
    DP_Write(0xD2, 2, 0x30, 0x33); //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
    DP_Write(0xFC, 2, 0xBA, 0xBA); //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
    DP_Write(0xFD, 2, 0xBA, 0x00); //spi.write 0xFD   (r4 >> 2)
    DP_Write(0xD3, 2, 0x30, 0x33); //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
    DP_Write(0xD8, 2, 0xA8, 0x0B); //spi.write 0xD8   b5 << 2
    DP_Write(0xD9, 2, 0xA8, 0x0B); //spi.write 0xD9   g5 << 2
    DP_Write(0xDA, 2, 0xA8, 0x0B); //spi.write 0xDA   r5 << 2
    
    DP_Write(0xF4, 2, 0x00, 0x00); //spi.write 0xF4    rx0   //radius X0 
    DP_Write(0xF5, 2, 0x00, 0x00); //spi.write 0xF5    ry0   // radius Y0    
    DP_Write(0xF6, 2, 0x00, 0x00); //spi.write 0xF6    x0    // Center X0 
    DP_Write(0xF7, 2, 0x00, 0x00); //spi.write 0xF7    y0    // Center Y0
    
    DP_Write(0xE8, 2, 0x22, 0x00); //spi.write 0xE8    rx1   // radius X1 // 34
    DP_Write(0xE9, 2, 0x22, 0x00); //spi.write 0xE9    ry1   // radius Y1 // 34
    DP_Write(0xEA, 2, 0xCF, 0x00); //spi.write 0xEA    x1    // Center X1 // 207
    DP_Write(0xEB, 2, 0x60, 0x00); //spi.write 0xEB    y1    // Center Y1 // 96
    
    DP_Write(0xF0, 2, 0x00, 0x00); //spi.write 0xF0    x2       // X2(OK) // 0
    DP_Write(0xF1, 2, 0x00, 0x00); //spi.write 0xF1    y2(NG)   // X3(OK) // 0
    DP_Write(0xF2, 2, 0x00, 0x00); //spi.write 0xF2    x3(NG)   // Y2(OK) // 0
    DP_Write(0xF3, 2, 0x00, 0x00); //spi.write 0xF3    y3       // Y3(OK) // 0
    DP_Write(0xF8, 2, 0x34, 0x0B); //spi.write 0xF8    y4    // Y4
    DP_Write(0xF9, 2, 0x01, 0x00); //spi.write 0xF9    w     // W
    
    DP_Write(0xE7, 2, 0x01, 0x00);    
    DP_Write(0xE0, 2, 0x01, 0x00);     
    DP_Write(0xE1, 2, 0x34, 0x00);   
    DP_Write(0x90, 2, 0x00, 0x00); //spi.write 0x90 0x0000
    
}

void DPM7K_ALIGN_XY(void)
{
    //              r0     r1     r2             r3           r4     r5     x0 y0 rx0 ry0 x1  y1 rx1 rx2  x2  y2  x3  y3   y4   w
    //image.circle3 0 0 0  0 0 0  1022 1022 1022 746 746 746  0 0 0  0 0 0  0  0  0   0   207 96 34  34   206 500 274 2868 2868 1 # D994 UDIR 3pi XY
	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 
    
    DP_Write(0xE2, 2, 0x00, 0x00); //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2))                 
    DP_Write(0xE3, 2, 0x00, 0x00); //spi.write 0xE3   (r0>>2));            
    DP_Write(0xD0, 2, 0x30, 0x33); //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4)); 
    DP_Write(0xDB, 2, 0x00, 0x00); //spi.write 0xDB   b1 << 2           
    DP_Write(0xDC, 2, 0x00, 0x00); //Spi.write 0xDC   g1<<2
    DP_Write(0xDD, 2, 0x00, 0x00); //spi.write 0xDD   r1 <<2
    DP_Write(0xDE, 2, 0xF8, 0x0F); //spi.write 0xDE   b2 << 2 // 1022
    DP_Write(0xFE, 2, 0xF8, 0x0F); //spi.write 0xFE   g2<<2   // 1022
    DP_Write(0xFF, 2, 0xF8, 0x0F); //spi.write 0xFF   r2 <<2  // 1022
    DP_Write(0xFA, 2, 0xBA, 0xBA); //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
    DP_Write(0xFB, 2, 0xBA, 0x00); //spi.write 0xFB   (r3 >> 2)
    DP_Write(0xD2, 2, 0x30, 0x33); //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
    DP_Write(0xFC, 2, 0x00, 0x00); //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
    DP_Write(0xFD, 2, 0x00, 0x00); //spi.write 0xFD   (r4 >> 2)
    DP_Write(0xD3, 2, 0x30, 0x33); //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
    DP_Write(0xD8, 2, 0x00, 0x00); //spi.write 0xD8   b5 << 2
    DP_Write(0xD9, 2, 0x00, 0x00); //spi.write 0xD9   g5 << 2
    DP_Write(0xDA, 2, 0x00, 0x00); //spi.write 0xDA   r5 << 2
    
    DP_Write(0xF4, 2, 0x00, 0x00); //spi.write 0xF4    rx0   //radius X0 
    DP_Write(0xF5, 2, 0x00, 0x00); //spi.write 0xF5    ry0   // radius Y0    
    DP_Write(0xF6, 2, 0x00, 0x00); //spi.write 0xF6    x0    // Center X0 : 
    DP_Write(0xF7, 2, 0x00, 0x00); //spi.write 0xF7    y0    // Center Y0 : 
    
    DP_Write(0xE8, 2, 0x22, 0x00); //spi.write 0xE8    rx1   // radius X1 // 34
    DP_Write(0xE9, 2, 0x22, 0x00); //spi.write 0xE9    ry1   // radius Y1 // 34
    DP_Write(0xEA, 2, 0xCF, 0x00); //spi.write 0xEA    x1    // Center X1 // 207
    DP_Write(0xEB, 2, 0x60, 0x00); //spi.write 0xEB    y1    // Center Y1 // 96
    
    DP_Write(0xF0, 2, 0xAE, 0x00); //spi.write 0xF0    x2       // X2(OK) // 174
    DP_Write(0xF1, 2, 0xF0, 0x00); //spi.write 0xF1    y2(NG)   // X3(OK) // 240
    DP_Write(0xF2, 2, 0x85, 0x00); //spi.write 0xF2    x3(NG)   // Y2(OK) // 133
    DP_Write(0xF3, 2, 0x34, 0x0B); //spi.write 0xF3    y3       // Y3(OK) // 2868
    DP_Write(0xF8, 2, 0x34, 0x0B); //spi.write 0xF8    y4    // Y4
    DP_Write(0xF9, 2, 0x01, 0x00); //spi.write 0xF9    w     // W
    
    DP_Write(0xE7, 2, 0x01, 0x00);    
    DP_Write(0xE0, 2, 0x01, 0x00);     
    DP_Write(0xE1, 2, 0x34, 0x00);   
    DP_Write(0x90, 2, 0x00, 0x00); //spi.write 0x90 0x0000
}


void DPM7K_BOX2(void)
{
	//DP_Write(0xE5, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xE5   width	 HACT 
	//DP_Write(0xE6, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xE6   height	 VACT 
	
	DP_Write(0xE2, 2, (510>>2), (((510<<6) & 0xFF00) >> 8));		//spi.write 0xE2	 ((box_g<<6) & 0xFF00 | (box_b>>2) )				   
	DP_Write(0xE3, 2, (510>>2), 0x00);								//spi.write 0xE3	 (box_r>>2));		
	DP_Write(0xD0, 2, ((510 & 0x03)<<4), (((510 & 0x03)<<4) | (510 & 0x03)));	
	//DP_Write(0xD0, 2, 0x30, 0x33);									//spi.write 0xD0	 ((box_r&0x3)<<12) | ((box_g&0x3)<<8) | ((box_b&0x3)<<4) );

	DP_Write(0xFA, 2, (510>>2), (((510<<6) & 0xFF00) >> 8));		//spi.write 0xFA	 ((box_g << 6) & 0xFF00) | (box_b >> 2) 	
	DP_Write(0xFB, 2, (510>>2), 0x00);								//spi.write 0xFB	 (box_r >> 2)
	DP_Write(0xD2, 2, ((510 & 0x03)<<4), (((510 & 0x03)<<4) | (510 & 0x03)));	
	//DP_Write(0xD2, 2, 0x30, 0x33);									//spi.write 0xD2	 ((box_r & 0x3) << 12) | ((box_g & 0x3) << 8) | ((box_b & 0x3) << 4)
	
	DP_Write(0xFC, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));	  		//spi.write 0xFC	 ((bg_g << 6) & 0xFF00) | (bg_b >> 2)
	DP_Write(0xFD, 2, (0>>2), 0x00);								//spi.write 0xFD	 (bg_ r >> 2)	
	DP_Write(0xD3, 2, ((0 & 0x03)<<4), (((0 & 0x03)<<4) | (0 & 0x03)));	
	//DP_Write(0xD3, 2, 0x30, 0x33);									//spi.write 0xD3	 ((bg_r & 0x3) << 12) | ((bg_g & 0x3) << 8) | ((bg_b & 0x3) << 4)		
	
	DP_Write(0xF6, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));				 //spi.write 0xF6 box_x1 //# BOX1 start_x: 200
	DP_Write(0xF7, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));				 //spi.write 0xF7 box_y1 //# BOX1 end_x: 1
	DP_Write(0xF8, 2, (1320 & 0xFF), ((1320 & 0xFF00) >> 8));		 //spi.write 0xF8 box_x2 //# BOX1 start_y : 880
	DP_Write(0xF9, 2, (2008 & 0xFF), ((2008 & 0xFF00) >> 8));		 //spi.write 0xF9 box_y2 //# BOX1 end_y : 200

	DP_Write(0xE7, 2, 0x01, 0x00);	//spi.write 0xE7	 0x0001 # 0x0001  when hh / 0x0000 when vv	
    DP_Write(0xE0, 2, 0x01, 0x00); 	
	DP_Write(0xE1, 2, 0x53, 0x00);	 // spi.write 0xE1 0x0053 
	DP_Write(0x90, 2, 0x00, 0x00);		//spi.write 0x90 0x0000

}


void DPM7K_BOX_DUAL(void)
{
	//DP_Write(0xE5, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xE5   width	 HACT 
	//DP_Write(0xE6, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xE6   height	 VACT 

	DP_Write(0xE2, 2, (510>>2), (((510<<6) & 0xFF00) >> 8));		//spi.write 0xE2	 ((box_g<<6) & 0xFF00 | (box_b>>2) )				   
	DP_Write(0xE3, 2, (510>>2), 0x00);								//spi.write 0xE3	 (box_r>>2));			
	DP_Write(0xD0, 2, ((510 & 0x03)<<4), (((510 & 0x03)<<4) | (510 & 0x03)));	
	//DP_Write(0xD0, 2, 0x30, 0x33);									//spi.write 0xD0	 ((box_r&0x3)<<12) | ((box_g&0x3)<<8) | ((box_b&0x3)<<4) );
	
	DP_Write(0xFA, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));	 		//spi.write 0xFA	 ((bg_g << 6) & 0xFF00) | (bg_b >> 2)
	DP_Write(0xFB, 2, (512>>2), 0x00);								//spi.write 0xFB	 (bg_ r >> 2)	
	DP_Write(0xD3, 2, ((0 & 0x03)<<4), (((512 & 0x03)<<4) | (0 & 0x03)));	
	//DP_Write(0xD3, 2, 0x30, 0x33);									//spi.write 0xD3	 ((bg_r & 0x3) << 12) | ((bg_g & 0x3) << 8) | ((bg_b & 0x3) << 4)		

	DP_Write(0xF2, 2, (100 & 0xFF), ((100 & 0xFF00) >> 8));				 //spi.write 0xF2 box1_X1 //# BOX1 start_x: 100
	DP_Write(0xF3, 2, (100 & 0xFF), ((100 & 0xFF00) >> 8));				 //spi.write 0xF3 box1_Y1 //# BOX1 end_x: 300
	DP_Write(0xF4, 2, (400 & 0xFF), ((400 & 0xFF00) >> 8));				 //spi.write 0xF4 box1_X2 //# BOX1 start_y : 600
	DP_Write(0xF5, 2, (400 & 0xFF), ((400 & 0xFF00) >> 8));				 //spi.write 0xF5 box1_Y2 //# BOX1 end_y : 800
	
	DP_Write(0xF6, 2, (500 & 0xFF), ((500 & 0xFF00) >> 8));				 //spi.write 0xF6 box2_X1 //# BOX2 start_x: 1000
	DP_Write(0xF7, 2, (500 & 0xFF), ((500 & 0xFF00) >> 8));				 //spi.write 0xF7 box2_Y1 //# BOX2 end_x: 2000
	DP_Write(0xF8, 2, (800 & 0xFF), ((800 & 0xFF00) >> 8));				 //spi.write 0xF8 box2_X2 //# BOX2 start_y : 1200
	DP_Write(0xF9, 2, (800 & 0xFF), ((800 & 0xFF00) >> 8));				 //spi.write 0xF9 box2_Y2 //# BOX2 end_y : 2300 

	DP_Write(0xE7, 2, 0x01, 0x00);	//spi.write 0xE7	 0x0001 # 0x0001  when hh / 0x0000 when vv		
	DP_Write(0xE0, 2, 0x01, 0x00); 
	DP_Write(0xE1, 2, 0x43, 0x00);	 // spi.write 0xE1 0x0043 
	DP_Write(0x90, 2, 0x00, 0x00);	 //spi.write 0x90 0x0000

}


void DPM7K_MONO_PTN(int R, int G, int B)
{
	//DP_Write(0xE5, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xE5   width	 HACT 
	//DP_Write(0xE6, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xE6   height	 VACT 

	DP_Write(0xE2, 2, (B>>2), (((G<<6) & 0xFF00) >> 8)); //spi.write 0xE2	 ((box_g<<6) & 0xFF00 | (box_b>>2) )				   
	DP_Write(0xE3, 2, (R>>2), 0x00); 						//spi.write 0xE3	 (box_r>>2));			
	DP_Write(0xD0, 2, ((B & 0x03)<<4), (((R & 0x03)<<4) | (G & 0x03)));	
	//DP_Write(0xD0, 2, 0x30, 0x33);							//spi.write 0xD0	 ((box_r&0x3)<<12) | ((box_g&0x3)<<8) | ((box_b&0x3)<<4) );

	DP_Write(0xE7, 2, 0x01, 0x00);	//spi.write 0xE7	 0x0001 # 0x0001  when hh / 0x0000 when vv		
	DP_Write(0xE0, 2, 0x01, 0x00); 
	DP_Write(0xE1, 2, 0x01, 0x00);	 // spi.write 0xE1 0x0043 
	DP_Write(0x90, 2, 0x00, 0x00);	 //spi.write 0x90 0x0000		
}


#if 0
void DPM7K_ALIGN_X(void)
{   
    //              r0     r1     r2     r3           r4     r5     x0 y0 rx0 ry0 x1  y1 rx1 rx2  x2  y2  x3  y3   y4   w
	//image.circle3 0 0 0  0 0 0  0 0 0  746 746 746  0 0 0  0 0 0  0  0  0   0   207 96 34  34   206 0   274 2868 2868 1 # D994 UDIR 3pi X
	DP_Write(0xED, 2, 0x28, 0x05);	//spi.write 0XED HACT // 1320
	DP_Write(0xEE, 2, 0x34, 0x0B); 	//spi.write 0XEE VACT // 2868

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                  //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                      //spi.write 0xE3   (r0>>2));            
	DP_Write(0xD0, 2, 0x30, 0x33);                                        //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));    //spi.write 0xDB   b1 << 2           
	DP_Write(0xDC, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));    //Spi.write 0xDC   g1<<2
	DP_Write(0xDD, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));    //spi.write 0xDD	  r1 <<2
	
	DP_Write(0xDE, 2, ((0 << 2)  & 0xFF), (((0 << 2)& 0xFF00) >> 8)); 	//spi.write 0xDE   b2 << 2
	DP_Write(0xFE, 2, ((0 << 2)  & 0xFF), (((0 << 2)& 0xFF00) >> 8));  //spi.write 0xFE	  g2<<2	
	DP_Write(0xFF, 2, ((0 << 2)  & 0xFF), (((0 << 2)& 0xFF00) >> 8));  //spi.write 0xFF	  r2 <<2 
	
	DP_Write(0xFA, 2, (746>>2), (((746<<6) & 0xFF00) >> 8));              //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (746>>2), 0x00);                                    //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, 0x30, 0x33);                                        //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                  //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (0>>2), 0x00);                                      //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, 0x30, 0x33);                                        //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));    //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));    //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));    //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                   //spi.write 0xF4   rx0   # radius X0 
	DP_Write(0xF5, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                   //spi.write 0xF5   ry0   # radius Y0	
	DP_Write(0xF6, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                   //spi.write 0xF6   x0    # Center X0 
	DP_Write(0xF7, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                   //spi.write 0xF7   y0    # Center Y0 
	
	DP_Write(0xE8, 2, (34 & 0xFF), ((34 & 0xFF00) >> 8));                 //spi.write 0xE8   rx1   # radius X1 // 34
	DP_Write(0xE9, 2, (34 & 0xFF), ((34 & 0xFF00) >> 8));                 //spi.write 0xE9   ry1   # radius Y1 // 34
	DP_Write(0xEA, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));              //spi.write 0xEA   x1    # Center X1 // 207
	DP_Write(0xEB, 2, (96 & 0xFF), ((96 & 0xFF00) >> 8));                 //spi.write 0xEB   y1    # Center Y1 // 96
	
	DP_Write(0xF0, 2, (206 & 0xFF), ((206 & 0xFF00) >> 8));              //spi.write 0xF0   x2       # X2(OK) // 206
	DP_Write(0xF1, 2, (274 & 0xFF), ((274 & 0xFF00) >> 8));              //spi.write 0xF1   y2(NG)   # X3(OK) // 274
	DP_Write(0xF2, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                   //spi.write 0xF2   x3(NG)   # Y2(OK) // 0
	DP_Write(0xF3, 2, (2868 & 0xFF), ((2868 & 0xFF00) >> 8));            //spi.write 0xF3   y3       # Y3(OK) // 2868
	
	DP_Write(0xF8, 2, (2868 & 0xFF), ((2868 & 0xFF00) >> 8));            //spi.write 0xF8   y4    # Y4
	DP_Write(0xF9, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));                   //spi.write 0xF9   w     # W
	
	DP_Write(0xE7, 2, 0x01, 0x00);    
	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
}


void DPM7K_ALIGN_Y(void)
{
    //              r0     r1     r2           r3     r4     r5     x0 y0 rx0 ry0 x1  y1 rx1 rx2  x2  y2  x3  y3   y4   w
	//image.circle3 0 0 0  0 0 0  746 746 746  0 0 0  0 0 0  0 0 0  0  0  0   0   207 96 34  34   0   0   0   0    2868 1 # D994 UDIR 3pi Y
	DP_Write(0xED, 2, 0x28, 0x05);	//spi.write 0XED HACT // 1320
	DP_Write(0xEE, 2, 0x34, 0x0B); 	//spi.write 0XEE VACT // 2868

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                     //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                         //spi.write 0xE3   (r0>>2));            
	DP_Write(0xD0, 2, 0x30, 0x33);                                           //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) );
	
	DP_Write(0xDB, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));       //spi.write 0xDB   b1 << 2           
	DP_Write(0xDC, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));       //Spi.write 0xDC   g1<<2
	DP_Write(0xDD, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));       //spi.write 0xDD	  r1 <<2
	
	DP_Write(0xDE, 2, ((746 << 2)  & 0xFF), (((746 << 2)& 0xFF00) >> 8)); //spi.write 0xDE   b2 << 2
	DP_Write(0xFE, 2, ((746 << 2)  & 0xFF), (((746 << 2)& 0xFF00) >> 8)); //spi.write 0xFE	  g2<<2	
	DP_Write(0xFF, 2, ((746 << 2)  & 0xFF), (((746 << 2)& 0xFF00) >> 8)); //spi.write 0xFF	  r2 <<2 
	
	DP_Write(0xFA, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                     //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (0>>2), 0x00);                                         //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, 0x30, 0x33);                                           //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                     //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (0>>2), 0x00);                                         //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, 0x30, 0x33);                                           //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));       //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));       //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));       //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF4   rx0   # radius X0 
	DP_Write(0xF5, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF5   ry0   # radius Y0	
	DP_Write(0xF6, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF6   x0    # Center X0 
	DP_Write(0xF7, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF7   y0    # Center Y0 
	
	DP_Write(0xE8, 2, (34 & 0xFF), ((34 & 0xFF00) >> 8));                    //spi.write 0xE8   rx1   # radius X1 // 34
	DP_Write(0xE9, 2, (34 & 0xFF), ((34 & 0xFF00) >> 8));                    //spi.write 0xE9   ry1   # radius Y1 // 34
	DP_Write(0xEA, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));                  //spi.write 0xEA   x1    # Center X1 // 207
	DP_Write(0xEB, 2, (96 & 0xFF), ((96 & 0xFF00) >> 8));                    //spi.write 0xEB   y1    # Center Y1 // 96
	
	DP_Write(0xF0, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF0   x2       # X2(OK) // 0
	DP_Write(0xF1, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF1   y2(NG)   # X3(OK) // 0
	DP_Write(0xF2, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF2   x3(NG)   # Y2(OK) // 0
	DP_Write(0xF3, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                      //spi.write 0xF3   y3       # Y3(OK) // 0
	
	DP_Write(0xF8, 2, (2868 & 0xFF), ((2868 & 0xFF00) >> 8));                //spi.write 0xF8   y4    # Y4
	DP_Write(0xF9, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));                      //spi.write 0xF9   w     # W
	
	DP_Write(0xE7, 2, 0x01, 0x00);    
	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
	
}

void DPM7K_ALIGN_XY(void)
{   
    //              r0     r1     r2             r3           r4     r5     x0 y0 rx0 ry0 x1  y1 rx1 rx2  x2  y2  x3  y3   y4   w
	//image.circle3 0 0 0  0 0 0  1022 1022 1022 746 746 746  0 0 0  0 0 0  0  0  0   0   207 96 34  34   206 500 274 2868 2868 1 # D994 UDIR 3pi XY

	DP_Write(0xED, 2, 0x28, 0x05);	//spi.write 0XED HACT // 1320
	DP_Write(0xEE, 2, 0x34, 0x0B); 	//spi.write 0XEE VACT // 2868

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                        //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (0>>2), 0x00);                                            //spi.write 0xE3   (r0>>2));            
	DP_Write(0xD0, 2, 0x30, 0x33);                                              //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDB, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //spi.write 0xDB   b1 << 2           
	DP_Write(0xDC, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //Spi.write 0xDC   g1<<2
	DP_Write(0xDD, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //spi.write 0xDD	   r1 <<2
	
	DP_Write(0xDE, 2, ((1022 << 2)  & 0xFF), (((1022 << 2)& 0xFF00) >> 8)); 	//spi.write 0xDE   b2 << 2
	DP_Write(0xFE, 2, ((1022 << 2)  & 0xFF), (((1022 << 2)& 0xFF00) >> 8));  //spi.write 0xFE	   g2<<2	
	DP_Write(0xFF, 2, ((1022 << 2)  & 0xFF), (((1022 << 2)& 0xFF00) >> 8));  //spi.write 0xFF	   r2 <<2 
	
	DP_Write(0xFA, 2, (746>>2), (((746<<6) & 0xFF00) >> 8));                    //spi.write 0xFA   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFB, 2, (746>>2), 0x00);                                          //spi.write 0xFB   (r3 >> 2)
	DP_Write(0xD2, 2, 0x30, 0x33);                                              //spi.write 0xD2   ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                        //spi.write 0xFC   ((g4 << 6) & 0xFF00) | (b4 >> 2)
	DP_Write(0xFD, 2, (0>>2), 0x00);                                            //spi.write 0xFD   (r4 >> 2)
	DP_Write(0xD3, 2, 0x30, 0x33);                                              //spi.write 0xD3   (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //spi.write 0xD8   b5 << 2
	DP_Write(0xD9, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //spi.write 0xD9   g5 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                         //spi.write 0xF4   rx0   # radius X0 
	DP_Write(0xF5, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                         //spi.write 0xF5   ry0   # radius Y0	
	DP_Write(0xF6, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                         //spi.write 0xF6   x0    # Center X0 
	DP_Write(0xF7, 2, (0 & 0xFF), ((0 & 0xFF00) >> 8));                         //spi.write 0xF7   y0    # Center Y0 
	
	DP_Write(0xE8, 2, (34 & 0xFF), ((34 & 0xFF00) >> 8));                       //spi.write 0xE8   rx1   # radius X1 // 34
	DP_Write(0xE9, 2, (34 & 0xFF), ((34 & 0xFF00) >> 8));                       //spi.write 0xE9   ry1   # radius Y1 // 34
	DP_Write(0xEA, 2, (207 & 0xFF), ((207 & 0xFF00) >> 8));                     //spi.write 0xEA   x1    # Center X1 // 207
	DP_Write(0xEB, 2, (96 & 0xFF), ((96 & 0xFF00) >> 8));                       //spi.write 0xEB   y1    # Center Y1 // 96
	
	DP_Write(0xF0, 2, (206 & 0xFF), ((206 & 0xFF00) >> 8));                     //spi.write 0xF0   x2       # X2(OK) // 206
	DP_Write(0xF1, 2, (274 & 0xFF), ((274 & 0xFF00) >> 8));                     //spi.write 0xF1   y2(NG)   # X3(OK) // 274
	DP_Write(0xF2, 2, (500 & 0xFF), ((500 & 0xFF00) >> 8));                     //spi.write 0xF2   x3(NG)   # Y2(OK) // 500
	DP_Write(0xF3, 2, (2868 & 0xFF), ((2868 & 0xFF00) >> 8));                   //spi.write 0xF3   y3       # Y3(OK) // 2868
	
	DP_Write(0xF8, 2, (2868 & 0xFF), ((2868 & 0xFF00) >> 8));                   //spi.write 0xF8   y4    # Y4
	DP_Write(0xF9, 2, (1 & 0xFF), ((1 & 0xFF00) >> 8));                         //spi.write 0xF9   w     # W
	
	DP_Write(0xE7, 2, 0x01, 0x00);    
	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x34, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
	
}
#endif

void DPM7K_CIRCLE7(void)
{   
    //image.circle7 r0       r1       r2       r3         r4         r5         x0  y0  rx0 ry0 y1
	//image.circle7 255 0 0  0 255 0  0 0 255  255 255 0  0 255 255  255 0 255  200 300 400 500 1500

	//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
	//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

	DP_Write(0xE2, 2, (0>>2), (((0<<6) & 0xFF00) >> 8));                        //spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
	DP_Write(0xE3, 2, (255>>2), 0x00);                                            //spi.write 0xE3   (r0>>2));         
	DP_Write(0xD0, 2, 0x30, 0x33);                                              //spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
	
	DP_Write(0xDE, 2, ((0 << 2)  & 0xFF), (((0 << 2)& 0xFF00) >> 8)); 	//spi.write 0xDE   b1 <<2
	DP_Write(0xFE, 2, ((255 << 2)  & 0xFF), (((255 << 2)& 0xFF00) >> 8));  //spi.write 0xFE	   g1 <<2	
	DP_Write(0xFF, 2, ((0 << 2)  & 0xFF), (((0 << 2)& 0xFF00) >> 8));  //spi.write 0xFF	   r1 <<2 
	
	DP_Write(0xFA, 2, (255>>2), (((0<<6) & 0xFF00) >> 8));                    //spi.write 0xFA   ((g2 << 6) & 0xFF00) | (b2 >> 2)
	DP_Write(0xFB, 2, (0>>2), 0x00);                                          //spi.write 0xFB   (r2 >> 2)
	DP_Write(0xD2, 2, 0x30, 0x33);                                              //spi.write 0xD2   ((r2 & 0x3) << 12) | ((g2 & 0x3) << 8) | ((b2 & 0x3) << 4)
	
	DP_Write(0xFC, 2, (0>>2), (((255<<6) & 0xFF00) >> 8));                        //spi.write 0xFC   ((g3 << 6) & 0xFF00) | (b3 >> 2)
	DP_Write(0xFD, 2, (255>>2), 0x00);                                            //spi.write 0xFD   (r3 >> 2)
	DP_Write(0xD3, 2, 0x30, 0x33);                                              //spi.write 0xD3   (r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
	
	DP_Write(0xD8, 2, ((255 << 2)  & 0xFF), (((255<<2)& 0xFF00) >> 8));          //spi.write 0xD8   b4 << 2
	DP_Write(0xD9, 2, ((255 << 2)  & 0xFF), (((255<<2)& 0xFF00) >> 8));          //spi.write 0xD9   g4 << 2
	DP_Write(0xDA, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //spi.write 0xDA   r4 << 2

	DP_Write(0xDB, 2, ((255 << 2)  & 0xFF), (((255<<2)& 0xFF00) >> 8));          //spi.write 0xD8   b5 << 2
	DP_Write(0xDC, 2, ((0 << 2)  & 0xFF), (((0<<2)& 0xFF00) >> 8));          //spi.write 0xD9   g5 << 2
	DP_Write(0xDD, 2, ((255 << 2)  & 0xFF), (((255<<2)& 0xFF00) >> 8));          //spi.write 0xDA   r5 << 2
	
	DP_Write(0xF4, 2, (500 & 0xFF), ((200 & 0xFF00) >> 8));                         //spi.write 0xF4   rx0   # radius X0 
	DP_Write(0xF5, 2, (500 & 0xFF), ((200 & 0xFF00) >> 8));                         //spi.write 0xF5   ry0   # radius Y0	
	DP_Write(0xF6, 2, (200 & 0xFF), ((500 & 0xFF00) >> 8));                         //spi.write 0xF6   x0    # Center X0 
	DP_Write(0xF7, 2, (200 & 0xFF), ((500 & 0xFF00) >> 8));                         //spi.write 0xF7   y0    # Center Y0 
	DP_Write(0xF8, 2, (1500 & 0xFF), ((1500 & 0xFF00) >> 8));                   //spi.write 0xF8   y1    # Y1

	DP_Write(0xE0, 2, 0x01, 0x00);     
	DP_Write(0xE1, 2, 0x38, 0x00);   

	DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000
	
}


void CIRCLE7_INIT(void)
{   
	if(GlobalSetting1.DPM7K_Init_Flag == 1){
		DP_Write(0x90, 2, 0x01, 0x00);   	//spi.write 0x90 0x0000
	}
	else{;;}
}
