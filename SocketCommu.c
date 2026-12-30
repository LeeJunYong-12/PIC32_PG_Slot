/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.c

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */
#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include <string.h>
#include "SocketCommu.h"
#include "app.h"
#include "io_define.h"
#include "ExternalControl.h"
#include "Delay_control.h"
#include "DPM7K_SPI.h"
#include "I2C.h"
//#include "D994_Init.h"
//#include "D970_Init.h"



APP_DATA appData;
DRV_HANDLE  myHandle2;

unsigned char ET_CAL_SENS_STATUS;
unsigned char I_VDDEL_RANGE;
unsigned char I_DVDDH_RANGE;
unsigned char I_VSSEL_RANGE;
unsigned char I_VDDD_RANGE;

unsigned int Current_measure_On = 0;
unsigned int Temp_meas_On = 0;

unsigned int Current_measure_Type;
unsigned int TP_measure_On = 0;

//unsigned int Total_Length = 0;
unsigned char PocbDownloadStart = 0;

extern float VI_Value[26];
extern float Single_V_Val;
extern float Single_I_Val;


extern unsigned char CylinderFlag;
extern unsigned char CylinderDownFlag;
extern unsigned char CylinderUpFlag;
extern unsigned char VacuumSensFlag;
unsigned char Voltage_Range;

#define one_time_write	1440

extern unsigned char read_table[500];
extern unsigned char DP_Status[4];

extern unsigned char B_TimeOut;


//unsigned char Read_GammaData[PUC_READ_SIZE];
extern unsigned char Sensing_model;
extern unsigned char Sensing_type;

unsigned char PUC_PARA;
unsigned char DIC_TYPE;

#if 0
unsigned char QR_Data_string[] = "GH1234789ABCDEFGHIJKLMNOQRSTUVWXYZabcdefghijklmnopqrstuvwxyz123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopq";
unsigned char CARR_Data_string[] = "294101080FB4";//"VHD96XE120240104";
unsigned char UFLEX_Data_string[] = "UFLEX_TEMP_ABCDEFGHIJK";

//unsigned char UFLEX_Data_string[] = "VHD96XE120240104UFLEXD";
#else
unsigned char QR_Data_string[] = "SN_TEMP_abcdefghijklmnopqrstuvwxyg1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890abcdefghijklmnopqrstuvwxyz1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890abcdefghijklmnopqrstu";
unsigned char CARR_Data_string[] = "CARRIERID_TEMP_1";
unsigned char UFLEX_Data_string[] = "UFLEX_TEMP_ABCDEFGHIJK";
#endif

void SLOT_PWR_OFF(void)
{
	 M_GPIO1_LOW; 
	 M_GPIO2_LOW; 
	 M_GPIO3_LOW; 
	 M_GPIO4_LOW; 
	 M_GPIO5_LOW; 
	 M_GPIO6_LOW; 

	 S_EXTP1_LOW; 
	 S_EXTP2_LOW; 
}

void SLOT_PWR_ON(void)
{
	 M_GPIO1_HIGH; 
	 M_GPIO2_HIGH; 
	 M_GPIO3_HIGH; 
	 M_GPIO4_HIGH; 
	 M_GPIO5_HIGH; 
	 M_GPIO6_HIGH; 

	 S_EXTP1_HIGH; 
	 S_EXTP2_HIGH; 
}


void __attribute__((noreturn)) SoftReset(void)
{
    printf("\n\rsoft reset!!\n\r");

    if (appData.socket != INVALID_SOCKET)
    {
        TCPIP_TCP_Close(appData.socket);
        appData.socket = INVALID_SOCKET;
    }

    SYS_INT_Disable();

    /* Stop RTOS/app timers and Ethernet MAC/DMA cleanly before soft reset */
    T1CONbits.ON = 0;
    T2CONbits.ON = 0;
    T3CONbits.ON = 0;
    ETHCON1bits.ON = 0;

    SYSKEY = 0x00000000;
    SYSKEY = 0xAA996655;
    SYSKEY = 0x556699AA;

    RSWRSTSET = 1;

    uint32_t dummy;
    dummy = RSWRST;

    while(1);
}

extern unsigned int  FlashWrite_T;
extern unsigned int  FlashErase_T;

static unsigned char DP_WaitAck(unsigned int timeout)
{
    unsigned int ncnt = 0;

    while (ncnt < timeout)
    {
        delay_u(DP_Time);

        if (!DpReadForPNCStatus())
            return 1;   // OK

        if ((ncnt % 50) == 0)
        {
            TCPIP_STACK_Task(sysObj.tcpip);
        }
        ncnt++;
    }
    return 0;           // Timeout
}

static void DP_Trigger(void)
{
    DPM7K_SPI_start();
    Write_Command_SPI(0x30);
    Write_Data_SPI(0x01);
    DPM7K_SPI_end();
}


void ExeScriptCommand(BYTE* pBuff, unsigned int nLen)
{
    uint8_t TempSocket[sizeof(RD_PACKE)];

	lpHEADER_PACKET pHeader;
	pHeader = (lpHEADER_PACKET)pBuff;
	//printf("ExeScriptCommand pHeader->PacketType %d\r\n",pHeader->PacketType);
    if ((nLen >= 9) && (!strncmp((const char *)pBuff, "SoftReset", 9)))
    {
        SoftReset();
    }

	if (pHeader->PacketType == E_FW_FUN_PACKET)
	{
		lpFUN_PACKET pPacket = (lpFUN_PACKET) pBuff;

		//printf("PacketType : %d, pPacket->FunName = %s \r\n", pHeader->PacketType, pPacket->FunName );

		if(!strcmp( pPacket->FunName , "m_VIDEO_MODE" ))
		{
			printf("m_VIDEO_MODE  Para1=%d \r\n",  pPacket->Para1 );
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "m_IO_VOLT_LEVEL" ))
		{
			printf("m_IO_VOLT_LEVEL  Para1=%d \r\n",  pPacket->Para1 );
			IOSET_spi_write(pPacket->Para1);
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "m_DPM7K_H_SIZE" ))
		{
			printf("m_DPM7K_H_SIZE  Para1=%d \r\n",  pPacket->Para1 );

			ModeInfo.gm_HSize_hbyte = (pPacket->Para1 >> 8) & 0xFF; // 상위 바이트
    		ModeInfo.gm_HSize_lbyte = pPacket->Para1 & 0xFF;       // 하위 바이트

			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "m_DPM7K_V_SIZE" ))
		{
			printf("m_DPM7K_V_SIZE  Para1=%d \r\n",  pPacket->Para1 );
			
			ModeInfo.gm_VSize_hbyte = (pPacket->Para1 >> 8) & 0xFF; // 상위 바이트
    		ModeInfo.gm_VSize_lbyte = pPacket->Para1 & 0xFF;       // 하위 바이트

			SendAckPack(1);
		}
		else if(!strncmp( pPacket->FunName , "m_SLOT_BIT_DEPTH", 16))
		{
			printf("m_SLOT_BIT_DEPTH = %dbit \r\n", pPacket->Para1);
		    ModeInfo.gm_BIT_DEPTH = pPacket->Para1;
			SendAckPack(1);
		}
		else if(!strncmp( pPacket->FunName , "f_PORT_GPO",10))
		{
			printf("f_PORT_GPO : port= 0x%02X , control=%d \r\n" , pPacket->FunName[10], pPacket->Para2);
		    SGPIO_SEL(pPacket->FunName[10],  pPacket->Para2);
			SendAckPack(1);
		}
		else if(!strncmp(pPacket->FunName,"f_PORT_EXT", 10))
		{
			printf("f_PORT_EXT : port= 0x%02X , control=%d \r\n" , pPacket->FunName[10], pPacket->Para2);
			SEXTP_SEL(pPacket->FunName[10],pPacket->Para2);
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_TEMP_MEAS" ))
		{
			printf("f_TEMP_MEAS  Para1=%d \r\n",  pPacket->Para1 );
			Temp_meas_On = pPacket->Para1;
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_FAN_MODE" ))
		{
			printf("f_FAN_MODE  Para1=%d \r\n",  pPacket->Para1 );
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_TOUCH_PWR_EN" ))
		{
			printf("f_LEVEL_3V3_EN = %d \r\n",  pPacket->Para2);
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_TOUCH_32K_EN" ))
		{
			printf("f_OSC_CHK_EN = %d \r\n",  pPacket->Para2);
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_PID_VOLT_CHK" )) // D96X ADD // 23.04.18 PTY
		{
			printf("f_PID_VOLT_CHK = 1 \r\n");
		    unsigned int para_adc[1];
			unsigned int Result;
			unsigned int ADC_VAL[2];

			Result = PID_ADC_SCAN(para_adc);

            ADC_VAL[0] = para_adc[0];
			ADC_VAL[1] = Result;

			DIC_TYPE = (unsigned char)Result;

			printf("f_PID_VOLT_CHK : val %d, Result %d \r\n",  ADC_VAL[0], ADC_VAL[1]);
			SendRDPack32(ADC_VAL, 2);
		}
		else if(!strcmp( pPacket->FunName , "f_UTIL_PWR_EN" ))
		{
			printf("f_UTIL_PWR_EN = %d \r\n",  pPacket->Para2);

			if(pPacket->Para2 == _ON)
			{	
				//UTIL_3V3_GPIO2_HIGH; 
				//UTIL_3V3_GPIO5_HIGH; 
				PP12V0_5V0_UTIL_EN_HIGH; //	PP12V0_UTIL_ON_LOW; VCC_PWR_5V0_EN_LOW;
				PP16V0_UTIL_EN_HIGH;     //	PN16V0_UTIL_EN_LOW;	PP16V0_UTIL_EN_LOW; 
			    UTIL_PWR_EN_ON;          //PP3V3_UTIL_EN_LOW; PP1V8_UTIL_EN_LOW; //VCC_5V_ON   == PWR_16V_EN_LOW;
			}
			else
			{
				UTIL_3V3_GPIO2_LOW; 
				UTIL_3V3_GPIO5_LOW; 
				PP12V0_5V0_UTIL_EN_LOW; //	PP12V0_UTIL_ON_LOW; VCC_PWR_5V0_EN_LOW;
				PP16V0_UTIL_EN_LOW;     //	PN16V0_UTIL_EN_LOW;	PP16V0_UTIL_EN_LOW; 
			    UTIL_PWR_EN_OFF;          //PP3V3_UTIL_EN_LOW; PP1V8_UTIL_EN_LOW; //VCC_5V_ON   == PWR_16V_EN_LOW;
			}
			GlobalSetting1.DPM7K_Init_Flag = 0;
			GlobalSetting1.Hz_Flag = 0;

			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_DP_PWR_EN" ))
		{
			printf("f_DP_PWR_EN = %d \r\n",  pPacket->Para2);

			if(pPacket->Para2 == _ON)	DPM_POWER_EN_HIGH;  // RA6
			else						DPM_POWER_EN_LOW;

			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VLEVEL_EN" ))
		{
			printf("f_VLEVEL_EN = %d \r\n",  pPacket->Para2);

			if(pPacket->Para2 == _ON){
				VLEVEL_EN_HIGH;
				delay_m(10);

				ET_RDV_I2C_SCL_HIGH;
				ET_RDV_I2C_SDA_HIGH;

				REDRIVER_I2C_SCL_HIGH;
	            REDRIVER_I2C_SDA_HIGH;
				
				Send_DPRedirveEn();
				delay_m(1);
				ET_DPRedirveEn();
			}
			else{
				ET_RDV_I2C_SCL_LOW;
				ET_RDV_I2C_SDA_LOW;

				REDRIVER_I2C_SCL_LOW;
				REDRIVER_I2C_SDA_LOW;
				delay_m(10);

				VLEVEL_EN_LOW;
			}

			GlobalSetting1.DPM7K_Init_Flag = 0;
			GlobalSetting1.Hz_Flag = 0;
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_PID_SEL_EN" ))
		{
			printf("f_PID_SEL_EN = %d \r\n",  pPacket->Para2);

			if(pPacket->Para2 == _ON)
			{
				PID_SEL_EN_HIGH;
			    DIC_TYPE = 1; // 230915 PTY
			}
			else
			{
				PID_SEL_EN_LOW;
				DIC_TYPE = 0; // 230915 PTY
			}
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_PMIC_VDDEL" ))
		{
			printf("f_PMIC_VDDEL : %d \r\n", pPacket->Para2);	

			if(pPacket->Para1 == 1) //ON
			{
			    TCA9555_INIT();
				TCA9555_CONTROL(pPacket->Para2);
				delay_m(1);
				
				BUBO_WRITE(pPacket->Para2);
			}
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_PMIC_VDDEL_GPIO" ))
		{
			printf("f_PMIC_VDDEL_GPIO : %d \r\n", pPacket->Para2);	

			if(pPacket->Para1 == 1) //ON
			{
			    TCA9555_INIT();
				TCA9555_CONTROL_CUSTOM(pPacket->Para2);
				delay_m(1);
			}
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_PMIC_VDDEL_BUBO" ))
		{
			printf("f_PMIC_VDDEL_BUBO : %d \r\n", pPacket->Para2);	

			if(pPacket->Para1 == 1) //ON
			{
				BUBO_WRITE_CUSTOM(pPacket->Para2);
			}
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_NEW_LOADER" ))
		{
			unsigned char Data[1];
	
			printf("f_NEW_LOADER : 0x%02X,  0x%02X \r\n", pPacket->Para1, pPacket->Para2);
			Data[0]=0x00;
			UTIL_SeqWrite(0x42,Config_PORT0, Data, 1);
			UTIL_SeqWrite(0x42,Config_PORT1, Data, 1);

			Data[0] = (unsigned char)pPacket->Para1;
			UTIL_SeqWrite(0x42,TCA_Port0_OUT, Data, 1);
			Data[0] = (unsigned char)pPacket->Para2;
			UTIL_SeqWrite(0x42,TCA_Port1_OUT, Data, 1);

			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IVSSEL_RANGE" ))  ///Para1 -> 1 ; mA, 2 : uA
		{
            /****************************************************************/
			//P03 : ELVSS2    (0: mA, 1: uA) //P02 : AVDDH_EN  (0: OFF,1: ON)
			//P01 : ELVSS1    (0: OFF,1: ON) //P00 : VGL_EN    (0: ON ,1: OFF)
			/****************************************************************/	
			//P07 : ELVSS2    (0: mA, 1: uA) //P06 : ELVSS1	   (0: OFF,1: ON) 
			//P05 : NC    	                 //P04 : VGL_MUX1  10 : 3(VGLL)
			//P03 : VGL_MUX0  01 : 2(VGLO)   //P02 : AVDDH_EN  (0: OFF,1: ON) 
			//P01 : VGLL_EN   (0: OFF,1: ON) //P00 : VGLO_EN   (0: OFF,1: ON)		
			/****************************************************************/
			unsigned char Data[4];
			Data[0]=0x00;
			UTIL_SeqWrite(0x46,Config_PORT0, Data, 1);

			printf("f_IVSSEL_RANGE = %d \r\n",  pPacket->Para1);
			I_VSSEL_RANGE = pPacket->Para1;

			if(I_VSSEL_RANGE == _OFF)
			{
				//ET_ELVSS_Range_uA_LOW;  // RD1
				Data[0]=0x01; // 0b 0000 0001	    
			}
			else if(I_VSSEL_RANGE == _mA_Rg)
			{
				//ET_ELVSS_Range_uA_LOW;  // RD1
				if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022)
					Data[0]=0x04; // 0b 0000 0100
				else
					Data[0]=0x57; // 0b 0101 0111 // VGLO_EN // VSSEL_mA
			}
			else
			{
				//ET_ELVSS_Range_uA_HIGH;
				if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022)
					Data[0]=0x0E; // 0b 0000 1110
				else
					Data[0]=0xD7; // 0b 1101 0111 // VGLO_EN // VSSEL_uA
			}
			UTIL_SeqWrite(0x46,Output_PORT0, Data, 1);
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_POWER_SENS_MODEL" ))
		{
			printf("f_POWER_SENS_MODEL = %d \r\n",  pPacket->Para1);
			Sensing_model =  pPacket->Para1;
			PocbSetting.gm_MODEL_NAME = 0;
			PocbSetting.gm_MODEL_NAME = pPacket->Para1;
			printf("PocbSetting.gm_MODEL_NAME = %d \r\n",PocbSetting.gm_MODEL_NAME);
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VPVBAT_LIMIT" )) 
		{
		#if	Limit_Debug
			printf("f_VPVBAT_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.VlimitValue[0][1] = pPacket->Para3;
			gSetPower.VlimitValue[0][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VP1VX_LIMIT" )) 
		{
		#if	Limit_Debug
			printf("f_VP1VX_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.VlimitValue[2][1] = pPacket->Para3;
			gSetPower.VlimitValue[2][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VP1V2_LIMIT" ))  
		{
		#if	Limit_Debug
			printf("f_VP1V2_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.VlimitValue[4][1] = pPacket->Para3;
			gSetPower.VlimitValue[4][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VP1V24_LIMIT" ))  
		{
		#if	Limit_Debug
			printf("f_VP1V24_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.VlimitValue[6][1] = pPacket->Para3; // MAX LIMIT
			gSetPower.VlimitValue[6][0] = pPacket->Para4; // MIN LIMIT			
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VPVSSEL_LIMIT" ))  
		{
			//printf("f_VPVSSEL_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.VlimitValue[8][1] = pPacket->Para3; // MAX LIMIT
			gSetPower.VlimitValue[8][0] = pPacket->Para4; // MIN LIMIT				
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VPAVDDH_LIMIT" ))  
		{
			//printf("f_VPAVDDH_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.VlimitValue[10][1] = pPacket->Para3;
			gSetPower.VlimitValue[10][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VPVGL_LIMIT" )) 
		{
			//printf("f_VPVGL_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.VlimitValue[12][1] = pPacket->Para3;
			gSetPower.VlimitValue[12][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VPVDDEL_LIMIT" )) 
		{
			//printf("f_VPVDDEL_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.VlimitValue[14][1] = pPacket->Para3;
			gSetPower.VlimitValue[14][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_VPVGLO_LIMIT" )) 
		{
			//printf("f_VPVDDEL_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.VlimitValue[16][1] = pPacket->Para3;
			gSetPower.VlimitValue[16][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IPVBAT_LIMIT" )) 
		{
		#if	Limit_Debug
			printf("f_IPVBAT_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.IlimitValue[1][1] = pPacket->Para3;
			gSetPower.IlimitValue[1][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IP1VX_LIMIT" )) 
		{
		#if	Limit_Debug
			printf("f_IP1VX_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.IlimitValue[3][1] = pPacket->Para3;
			gSetPower.IlimitValue[3][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IP1V2_LIMIT" ))  
		{
		#if	Limit_Debug
			printf("f_IP1V2_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.IlimitValue[5][1] = pPacket->Para3;
			gSetPower.IlimitValue[5][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IP1V24_LIMIT" ))  
		{
		#if	Limit_Debug
			printf("f_IP1V24_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
		#endif
			gSetPower.IlimitValue[7][1] = pPacket->Para3; // MAX LIMIT
			gSetPower.IlimitValue[7][0] = pPacket->Para4; // MIN LIMIT					
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IPVSSEL_LIMIT" ))  
		{
			//printf("f_IPVSSEL_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.IlimitValue[9][1] = pPacket->Para3; // MAX LIMIT
			gSetPower.IlimitValue[9][0] = pPacket->Para4; // MIN LIMIT					
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IPAVDDH_LIMIT" ))  
		{
			//printf("f_IPAVDDH_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.IlimitValue[11][1] = pPacket->Para3;
			gSetPower.IlimitValue[11][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IPVGL_LIMIT" )) 
		{
			//printf("f_IPVGL_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.IlimitValue[13][1] = pPacket->Para3;
			gSetPower.IlimitValue[13][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_IPVGLO_LIMIT" )) 
		{
			//printf("f_IPVGL_LIMIT : %d, %d, %d\r\n",  pPacket->Para2, pPacket->Para3, pPacket->Para4);
			gSetPower.IlimitValue[15][1] = pPacket->Para3;
			gSetPower.IlimitValue[15][0] = pPacket->Para4;		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_SLOT_LMT_MEAS" ))
		{
			printf("f_SLOT_POWER_MEAS = %d \r\n",  pPacket->Para2);
			Current_measure_On = pPacket->Para2;
			if(pPacket->Para2 == POWER_OFF)
			{
				SLOT_OVER_LOW;
				gSetPower.h_err = ERR_NONE;
				gSetPower.l_err = ERR_NONE;
			}
			else
			{
				delay_u(2);			
				ET_INFO_SEQ_READ();
			}
			Current_measure_Type = 0;
			ET_CAL_SENS_STATUS = NG;
			SendAckPack(1);
		}
		/*else if(!strcmp( pPacket->FunName , "f_SLOT_LMT_CHK" ))
		{
			printf("f_SLOT_LMT_CHK \r\n");
			sendLimitAckPack();
			//SendAckPack(1);
		}*/
		else if(!strcmp( pPacket->FunName , "f_CURRENT_MEASURE_2" ))
		{
			printf("f_CURRENT_MEASURE_2 = %d \r\n",  pPacket->Para2);
			Current_measure_Type = 1;
			Current_measure_On = pPacket->Para2;
			if(Current_measure_On == 2)
			{
				Zero_cal_Func(1);
			}
			else if(Current_measure_On == 1)
			{
				delay_u(2);
				ET_INFO_SEQ_READ();
				delay_u(2);
			}
			else{ET_CAL_SENS_STATUS = NG;}
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_SLOT_SHUT_EN" ))
		{	
			SendAckPack(1);
		    unsigned char i;
			printf("f_PWR_SHUT_EN : %d \r\n", pPacket->Para2);
			if (pPacket->Para2 == 1)
			{
				//PWR_SHUT_DN_HIGH;
				for (i = 0; i < CH_POS_MAX; i++) {
				gSetPower.IlimitValue[i][0] = 0;
				gSetPower.IlimitValue[i][1] = 9999999;
				gSetPower.VlimitValue[i][0] = 0;
				gSetPower.VlimitValue[i][1] = 9999999;
   				}
				//TI_ADC_RESET_HIGH;
				//IOSET_spi_write(330);
			}
			else
			{
				SLOT_PWR_OFF();
				//PWR_SHUT_DN_LOW;
			}
		}
		else if(!strcmp( pPacket->FunName , "f_VSYSTEM_EN" ))
		{
			printf("f_VSYSTEM_EN : %d \r\n", pPacket->Para2);
			if (pPacket->Para2 == _ON)
			{
				VSYSTEM_ON_HIGH;
				ET_TEMP_I2C_ONOFF(_ON);
				ET_EEPROM_I2C_ONOFF(_ON);
				TI_ADC_SPI_ONOFF(_ON);
				REDRIVER_I2C_ONOFF(_ON);
			}
			else
			{
				VSYSTEM_OFF_LOW;
				ET_TEMP_I2C_ONOFF(_OFF);
				ET_EEPROM_I2C_ONOFF(_OFF);
				TI_ADC_SPI_ONOFF(_OFF);
				REDRIVER_I2C_ONOFF(_OFF);
			}
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_MODEL_TYPE" ))
		{
			PocbSetting.gm_MODEL_TYPE = pPacket->Para1;
			PocbSetting.gm_TEMP_CHANNEL = pPacket->Para2;
			printf("gm_MODEL_TYPE = %d, gm_TEMP_CHANNEL = %d\r\n", pPacket->Para1, pPacket->Para2);
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_TI_ADC_RST" ))
		{
			printf("f_TI_ADC_RST = %d \r\n",  pPacket->Para1);
			B_TimeOut = 0; // 250514

			if(pPacket->Para1 == _ON)	TI_ADC_RESET_HIGH;  // RA6
			else						TI_ADC_RESET_LOW;

			SendAckPack(1);
		}
        else if(!strcmp( pPacket->FunName , "f_TP_MEASURE" ))
		{
		    unsigned char   result;
			unsigned char   rData[255] = {0, };
			printf("f_TP_MEASURE = %d %d %d\r\n",  pPacket->Para1, pPacket->Para2, pPacket->Para3);

			/*if(pPacket->Para2 == 0) 		MLX90614_emissivity_Read();
			else if(pPacket->Para2 == 1) 	MLX90614_Factory_Reset();
			else 							MLX90614_emissivity(pPacket->Para3);*/

			//DPM7K_MONO_PTN(pPacket->Para1, pPacket->Para2, pPacket->Para3);
			
			//PocbSetting.gm_Sen_Type = pPacket->Para2;
			if(pPacket->Para1 == 5)
			{
				DP_Write(0xE5, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xE5   width	 HACT 
				DP_Write(0xE6, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xE6   height	 VACT 
			}
			else if(pPacket->Para1 == 6)
			{
				DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
				DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 
			}
			else{}
		
			if(pPacket->Para2 == 10) 
			{
				CIRCLE7_INIT();
				DPM7K_MONO_PTN(511,0,0);
			}
			else if(pPacket->Para2 == 2) 
			{
				CIRCLE7_INIT();
				DPM7K_MONO_PTN(0,511,0);
			}
			else if(pPacket->Para2 == 3) 
			{
				CIRCLE7_INIT();
				DPM7K_MONO_PTN(0,0,511);
			}
			else if(pPacket->Para2 == 4) 
			{
				CIRCLE7_INIT();
				DPM7K_BOX2();
			}
			else if(pPacket->Para2 == 5) 
			{
				CIRCLE7_INIT();
				DPM7K_BOX_DUAL();
			}
			else if(pPacket->Para2 == 6) 
			{
				CIRCLE7_INIT();
				CIRCLE3_W374(pPacket->Para1);
			}
			else if(pPacket->Para2 == 7) 
			{
				CIRCLE7_INIT();
				CIRCLE3_W511(pPacket->Para1);
			}
			else if(pPacket->Para2 == 8) 
			{
				CIRCLE7_INIT();
				DPM7K_CIRCLE6(pPacket->Para1, pPacket->Para3, 4, 4, 4, 4);
			}
			else if(pPacket->Para2 == 9) 
			{
				CIRCLE7_INIT();
				DPM7K_CIRCLE8(pPacket->Para1, pPacket->Para3, 4, 4, 4, 4);
			}
			else if(pPacket->Para2 == 11) 
			{
				CIRCLE7_INIT();
				DPM7K_BOXES();
			}
			else if(pPacket->Para2 == 12) 
			{
				CIRCLE7_INIT();
				DPM7K_FFR(255, 255, 255, 0, 0, 0, 100, 100, pPacket->Para3, pPacket->Para1);
			}
		
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_LCM_INIT"))
		{
		    B_TimeOut = 0; 
			
			printf("f_LCM_INIT %d \r\n", pPacket->Para1);
			if(pPacket->Para1 == 994)
			{
				printf("D994_LCM_INIT\r\n");
				//D994_DPM7K_Module_INIT_Mathon();
				//D994_LinkTraining_DisplayOn();
				printf("D994_LCM_INIT END\r\n");
			}
			else if(pPacket->Para1 == 970)
			{
				printf("D970_LCM_INIT\r\n");
				//D970_DPM7K_Module_INIT_Mathon();
				//D970_LinkTraining_DisplayOn();
				printf("D970_LCM_INIT END\r\n");
			}
			else {;;}
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_I2C_REDRIVER" ))
		{
			if(pPacket->Para2 == 0)  
			{
				GlobalSetting1.Re_Temp[0] = pPacket->Para3;
				printf("Re_Temp[0]= 0x%2X\r\n", GlobalSetting1.Re_Temp[0]);
			}
			else if(pPacket->Para2 == 1)
			{
				GlobalSetting1.Re_Temp[1] = pPacket->Para3;
				printf("Re_Temp[1]= 0x%2X\r\n", GlobalSetting1.Re_Temp[1]);
			}
			else if(pPacket->Para2 == 2)  // Carrier Write/Read
			{
				GlobalSetting1.Re_Temp[2] = pPacket->Para3;
				printf("Re_Temp[2]= 0x%2X\r\n", GlobalSetting1.Re_Temp[2]);
			}
			else if(pPacket->Para2 == 3)
			{
				GlobalSetting1.Re_Temp[3] = pPacket->Para3;
				printf("Re_Temp[3]= 0x%2X\r\n", GlobalSetting1.Re_Temp[3]);
			}	
			SendAckPack(1);
		}
		else if(!strcmp( pPacket->FunName , "f_RE_CURR_VBAT" ))
		{
			if(pPacket->Para2 == 1)
			{
				GlobalSetting1.Re_VBAT = 1;
				//UART1_printf("f_RE_CURR_VBAT = %d \r\n",  pPacket->Para2);
			}
			else
			{
				GlobalSetting1.Re_VBAT = 0;
				//UART1_printf("f_RE_CURR_VBAT = %d \r\n",  pPacket->Para2);
			}
			SendAckPack(1);
		}
		///////////////////////////////////////////////////////////////////////////////////// CARRIER BCR READ
		else if(!strcmp( pPacket->FunName , "f_CARRIER_READ" ))
		{
			unsigned char CARRIER_POCB[255] = {0, };
			unsigned char	CARRIER_COUNT = 0;

			printf("f_CARRIER_READ %d \r\n", pPacket->Para1);
			if(pPacket->Para1 == 1)
			{
				CARRIER_COUNT = 12;
				rm24AA025_SequensRead(NY1EEPROM_ADDRESS, Start_Addr, CARRIER_POCB, CARRIER_COUNT);
			}
			else if(pPacket->Para1 == 2)
			{
				CARRIER_COUNT = 17;
				D99X_EEP_CarrierJig_Read(CARRIER_POCB);
			}			
			SendCarrierReadPack(CARRIER_POCB, CARRIER_COUNT);
		}
		else if (!strcmp( pPacket->FunName , "f_READ_E2PROM_VENTU" ))
		{
			unsigned char VenturaID_BUFF[20] = {0, };
			unsigned char VenturaID_COUNT = 0;
			unsigned char OKNGResult = 0;

			VenturaID_COUNT = 6;
			UTIL_SeqRead(VenturaID_ADDRESS, VD_Start_Addr, VenturaID_BUFF, VenturaID_COUNT);
					
			SendBCRLONGPACKE(VenturaID_BUFF, 6, OKNGResult);
		}
		else if (!strcmp( pPacket->FunName , "f_READ_E2PROM_BCR" ))
		{                                     
			unsigned char Read_EEP_RESULT[250] ={0, };
			unsigned char OKNGResult = 0;

			if(PocbSetting.gm_MODEL_NAME == D970_OB)
			{
				printf("D970_OB_E2PROM_BCR:Start..\n\r");
				OKNGResult = D99X_EEP_QRCode_Read(Read_EEP_RESULT);
				printf("D970_OB_E2PROM_BCR:End %d\n\r",OKNGResult);
			}
			else if(PocbSetting.gm_MODEL_NAME == X4022)
			{
				printf("X4022_E2PROM_BCR:Start..\n\r");
				OKNGResult = X4022_EEP_QRCode_Read(Read_EEP_RESULT);
				printf("X4022_E2PROM_BCR:End %d\n\r",OKNGResult);			
			}
			else
			{
				printf("D99X_E2PROM_BCR:Start..\n\r");
				OKNGResult = D99X_EEP_QRCode_Read(Read_EEP_RESULT);
				printf("D99X_E2PROM_BCR:End %d\n\r",OKNGResult);
			}
			//memcpy(Read_EEP_RESULT, QR_Data_string, sizeof(QR_Data_string));

			SendBCRLONGPACKE(Read_EEP_RESULT, 173, OKNGResult);
		}
		else if (!strcmp( pPacket->FunName , "f_READ_E2PROM_UFLEX" ))
		{
			unsigned char Read_EEP_RESULT[40] ={0, };
			unsigned char OKNGResult = 0;

			if(PocbSetting.gm_MODEL_NAME == X4022)
			{
				printf("X4022_E2PROM_UFLEX:Start..\n\r");
				OKNGResult = X4022_FLASH_UFLEX_READ(Read_EEP_RESULT);
				printf("X4022_E2PROM_UFLEX:End %d\n\r",OKNGResult);			
			}
			
			SendBCRLONGPACKE(Read_EEP_RESULT, 23, OKNGResult);
		}
		else if (!strcmp( pPacket->FunName , "f_READ_E2PROM_CARR" ))
		{
			unsigned char Read_EEP_RESULT[40] ={0, };
			unsigned char OKNGResult = 0;

			if(PocbSetting.gm_MODEL_NAME == X4022)
			{
				printf("X4022_E2PROM_CARRIER_READ:Start..\n\r");
				OKNGResult = X4022_FLASH_CARRIER_READ(Read_EEP_RESULT);					
				printf("X4022_E2PROM_CARRIER_READ:End %d\n\r",OKNGResult);			
			}
			
			SendBCRLONGPACKE(Read_EEP_RESULT, 16, OKNGResult);
		}
		else if (!strcmp( pPacket->FunName , "f_VARIABLE_PAT" ))
		{	   		
			GlobalSetting1.DPM7K_Init_Flag = 1; // slot into pattern initial

			if(ModeInfo.gm_BIT_DEPTH == 8)
			{
				GlobalSetting1.gmVARGRed	=	pPacket->Para2 << BIT_SHIFT_2;
				GlobalSetting1.gmVARGGreen	=	pPacket->Para3 << BIT_SHIFT_2;
				GlobalSetting1.gmVARGBlue	=	pPacket->Para4 << BIT_SHIFT_2;
			}
			else if(ModeInfo.gm_BIT_DEPTH == 9)
			{	
				GlobalSetting1.gmVARGRed	=	pPacket->Para2 << BIT_SHIFT_1;
				GlobalSetting1.gmVARGGreen	=	pPacket->Para3 << BIT_SHIFT_1;
				GlobalSetting1.gmVARGBlue	=	pPacket->Para4 << BIT_SHIFT_1;
			}
			else	// Default 10 bit
			{
				GlobalSetting1.gmVARGRed	=	pPacket->Para2;	
				GlobalSetting1.gmVARGGreen	=	pPacket->Para3;
				GlobalSetting1.gmVARGBlue	=	pPacket->Para4;
			}
			
			printf("f_VARIABLE_PAT : R(%d), G(%d), B(%d)\r\n", GlobalSetting1.gmVARGRed, GlobalSetting1.gmVARGGreen, GlobalSetting1.gmVARGBlue);

			//DP_Write(0xE5, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xE5   width	 HACT 
			//DP_Write(0xE6, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xE6   height	 VACT 

			DP_Write(0xE2, 2, (GlobalSetting1.gmVARGBlue>>2), (((GlobalSetting1.gmVARGGreen<<6) & 0xFF00) >> 8));                   
			DP_Write(0xE3, 2, (GlobalSetting1.gmVARGRed>>2), 0x00);                                            		                                              							
			DP_Write(0xD0, 2, ((GlobalSetting1.gmVARGBlue & 0x03)<<4), (((GlobalSetting1.gmVARGRed & 0x03)<<4) | (GlobalSetting1.gmVARGGreen & 0x03)));     

			DP_Write(0xE1, 2, 0x01, 0x00);	 //	spi.write 0xE1 0x0001
			DP_Write(0xE0, 2, 0x01, 0x00); 
			DP_Write(0x90, 2, 0x00, 0x00);	 // spi.write 0x90 0x0000		
			SendAckPack(1);
		}	
		else if(!strcmp( pPacket->FunName , "f_RESX_TOGGLE" ))
		{
			SEXTP_SEL(1, 0); //Reset off
			delay_m(5);
			SEXTP_SEL(1, 1); //Reset on
			SendAckPack(1);
		}	
	}
	///////////////////////////////////////////////////////////////////////////////////// POCB DATA DOWNLOAD
	else if (pHeader->PacketType == E_DP_WR_PACKET) //21
	{
	    unsigned char Status;
		lpDP_WR_PACKET pPacket = (lpDP_WR_PACKET) pBuff;

		if(!strcmp(pPacket->FunName, "f_DP_READ"))
		{
			//printf("pPacket->Addr : 0x%02X, pPacket->Data : 0x%02X, RE_Length : %d, mode : %d \r\n",	pPacket->Addr, pPacket->Data[0], pPacket->Data[1], pPacket->Data[2]);
			DP_RE_Seq_Register(pPacket->Addr, pPacket->Data);
			SendDPRDPack(read_table, pPacket->Data[1]);
		}
		else if(!strcmp( pPacket->FunName, "f_ALPM_OFF"))
    	{
    	    //dp.alpm.disable // 08h    10h 01h 00h
			DP_Write(0x31, 4, 0x08, 0x10, 0x01, 0x00);  
			SendDPAckPack(1);
     	}	
	
		else if (!strcmp(pPacket->FunName, "f_DP_WRITE"))
		{
			DP_WR_Seq_Register(pPacket->Addr, pPacket->Data, pPacket->ParaLength);
		
			if(pPacket->Addr == 0x31)
			{
				SendDPAckPack(1);
			}
			else
			{
				if (DP_WaitAck(3000))
					SendDPAckPack(1);
				else
				{
					SendDPAckPack(0);
					printf("DPW_SPI_STATUS SW NG \r\n");
				}
			}
		}
		else if (!strcmp(pPacket->FunName, "f_EOM_WR"))
		{
			if (pPacket->Addr == 0x31)
			{
				DP_WR_Seq_Register(pPacket->Addr, pPacket->Data, pPacket->ParaLength);
				DP_Trigger();
		
				if (DP_WaitAck(2000))
					SendDPAckPack(1);
				else
				{
					SendDPAckPack(0);
					printf("DPW_SPI_STATUS SW NG \r\n");
				}
			}
			else
			{
				SendDPAckPack(1);
			}
		}
		else if (!strcmp(pPacket->FunName, "f_EOM_RD"))
		{
			int i;
		
			if (pPacket->Addr == 0x31)
			{
				DP_WR_Seq_Register(pPacket->Addr, pPacket->Data, pPacket->ParaLength);
				DP_Trigger();
				DP_WaitAck(2000);	// 결과와 무관
			}
		
			/* Read Data */
			DPM7K_SPI_start();
			Write_Command_SPI(0x33);
			Write_Command_SPI(0xFA);
		
			for (i = 0; i < pPacket->Data[3]; i++)
			{
				read_table[i] = spi8_read();
			}
			DPM7K_SPI_end();
		
			SendDPRDPack(read_table, pPacket->Data[3]);
		}
		else if(!strcmp(pPacket->FunName, "f_DP_STACT_CHK"))
		{
			printf("f_DP_STACT_CHK \r\n");
			SendAckPack(DpReadForPNCStatus());
		}
		else
		{
			printf("wrong command received. please check command. \r\n");
			SendAckPack(1);
		}
	}
	else if (pHeader->PacketType == E_DIRECT_LONG_PACKET)
	{
		lpCMD_LONG_PACKET pPacket = (lpCMD_LONG_PACKET) pBuff;
		if(!strcmp( pPacket->FunName, "f_DIRECT_DP_SLOT"))
		{
			B_TimeOut = 0;
			DP_DirectControl(0, (unsigned char *)pPacket);
			SendDPAckPack(GlobalSetting1.DpAck);
		}
	}
	else if (pHeader->PacketType == E_CPU_WR_PACKET) //21
 	{
 		lpCPU_WR_PACKET pPacket = (lpCPU_WR_PACKET) pBuff;
		printf("pPacket->FunName =%s \r\n",  pPacket->FunName );
		SendAckPack(1);
 	}
	else if(pHeader->PacketType == E_FLASH_WR_PACKET)
	{
		unsigned char SN_rData[200] = {0, };
		unsigned char Carr_rData[40] = {0, };
		unsigned char uFlex_rData[40] = {0, };
	
	    lpFLASH_WR_PACKE pPacket = (lpFLASH_WR_PACKE) pBuff;
		SendFLASHLONGPACKE(SN_rData, Carr_rData, uFlex_rData, 280, 0);
	}
	else if (pHeader->PacketType == E_POWER_CAL_PACKET)
	{
		lpCALINFO_PACKET pPacket = (lpCALINFO_PACKET) pBuff;
		SendAckPack(1);
	}
	else if (pHeader->PacketType == E_PNC_RE_PACKET)
	{
		lpPNC_RE_PACKET pPacket = (lpPNC_RE_PACKET) pBuff;

		if(!strcmp(pPacket->FunName, "f_PNC_REDRIVER"))
		{
			if(pPacket->Para1 == 1) // Mode ON
			{
				GlobalSetting1.PNC_Value[0] = pPacket->Para2;
				GlobalSetting1.PNC_Value[1] = pPacket->Para3;
				GlobalSetting1.PNC_Value[2] = pPacket->Para4;
				GlobalSetting1.PNC_Value[3] = pPacket->Para5;

				DP_Write(0x31, 8, 0x0D, 0x10, 0x40, 0x00, GlobalSetting1.PNC_Value[0], GlobalSetting1.PNC_Value[1], GlobalSetting1.PNC_Value[2], GlobalSetting1.PNC_Value[3]); 
			}
			else
			{
				GlobalSetting1.PNC_Value[0] = pPacket->Para2;
				GlobalSetting1.PNC_Value[1] = pPacket->Para3;
				GlobalSetting1.PNC_Value[2] = pPacket->Para4;
				GlobalSetting1.PNC_Value[3] = pPacket->Para5;
			}
		}
		printf("PNC Value : %d, %d, %d, %d\r\n", GlobalSetting1.PNC_Value[0], GlobalSetting1.PNC_Value[1], GlobalSetting1.PNC_Value[2], GlobalSetting1.PNC_Value[3]);
		//UART1_printf("dp.swing : 0x%02X\r\n", GlobalSetting1.PNC_Value[3]);

		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_OC_WR_PACKET)
	{
		unsigned char  data[512];
		lpOC_WR_PACKET pPacket = (lpOC_WR_PACKET) pBuff;
		//printf("PacketType : %d, pPacket->FunName = %s \r\n", pHeader->PacketType, pPacket->FunName);
		if (strncmp(pPacket->FunName, "dp.write", 8) == 0) 
		{
			//printf("%s => Addr : 0x%08X, Length : %d \r\n", pPacket->FunName, pPacket->Addr, pPacket->ParaLength);
			
			data[0] = 0x00;	data[1] = 0x20;
			if(!strcmp( pPacket->FunName , "dp.write" )){
				//WriteData_DPCD(byte UpperByteAddress, byte LowerByteAddress, byte[] parameters, int channel_num)
				//	dp.write	00h 20h 00h "(num-1)"	"addr[7:0]"	"addr[15:8]" "addr[23:16]"	00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x00;	              //dp.write 0x00102                                    0x82 
			}
			else if(!strcmp( pPacket->FunName , "dp.write.cl" )){
				//WriteData_DP(byte address, byte[] parameters, DPMode dpmode, int channel_num)
				//dp.write.cl 00h 20h 02h "(num-1)"	addr0	addr1	00h 00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x02;       //dp.write.cl 0x21                    0x31    0x10    0x11    0x12        0x13   
			}
			else if(!strcmp( pPacket->FunName , "dp.write.md" )){
				//WriteData_DP(byte address, byte[] parameters, DPMode dpmode, int channel_num)
				//dp.write.md 00h 20h 04h "(num-1)"	addr0	addr1	00h 00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x04;      //dp.write.md  0x21                    0x31    0x00    0x01    0x02        0x03 
			}
			else if(!strcmp( pPacket->FunName , "dp.write.mx" )){
				//dp.write.mx 00h 20h 08h "(num-1)"	"addr[7:0]"	"addr[15:8]" region	00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x08;        //dp.write.mx 0x3100                  0x02       0x10    0x11    0x12    0x13        0x14 
			}
			else if(!strcmp( pPacket->FunName , "dp.write.ob" )){
				//WriteData_DP_OB(byte UpperByteAddress, byte LowerByteAddress, byte[] parameters, int channel_num)
				//dp.write.ob 00h 20h 0Ah "(num-1)"	"addr[7:0]"	"addr[15:8]" 00h 00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x0A;	       //dp.write.ob 0x3150                          0x10   0x11    0x12    0x13        0x14
			}
			else if(!strcmp( pPacket->FunName , "dp.write.ob256" )){
				//WriteData_DP_OB256(byte UpperByteAddress, byte LowerByteAddress, byte[] parameters, int channel_num)
				//dp.write.ob256	00h 20h 0Ch "(num-1)"	"addr[7:0]"	"addr[15:8]" 00h 00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x0C;                                                       //dp.write.ob256 0x6900 0xF0 0x03 0x0B 0x0B 0x1D
			}

			data[3] = (pPacket->ParaLength - 1); 
			data[4] = (pPacket->Addr) & 0xFF;	    
			data[5] = (pPacket->Addr >> 8) & 0xFF;  
			data[6] = (pPacket->Addr >> 16) & 0xFF;
			data[7] = (pPacket->Addr >> 24) & 0xFF;
			memcpy(&data[8], pPacket->Data, pPacket->ParaLength);
			if(DP_Write_Pointer(0x31, (pPacket->ParaLength + 8), data))		SendOCAckPack(pPacket->flag);
			else 															SendOCAckPack(_NG);
			/////////////////////////////////
		}
		else if(strncmp(pPacket->FunName, "dp.write.off", 12) == 0) 
		{
			//printf("%s => Addr : 0x%08X, Offset : 0x%02X, region : 0x%02X\r\n", pPacket->FunName, pPacket->Addr, pPacket->Offset, pPacket->region);
			
			data[0] = 0x00;	data[1] = 0x20;
			if(!strcmp( pPacket->FunName , "dp.write.off.cl" )){
				//WriteData_DP(byte address, byte offset, byte[] parameters, DPMode dpmode, int channel_num)
				//dp.write.cl 00h 20h 02h "(num-1)"	addr0	addr1	00h 00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x02;       //dp.write.cl 0x21    0x31            0x10    0x11    0x12    0x13        0x14                           
				data[3] = (pPacket->ParaLength - 1); 
				data[4] = (pPacket->Addr) & 0xFF;	    
				data[5] =  pPacket->Offset;  
				data[6] = (pPacket->Addr >> 16) & 0xFF;
				data[7] = (pPacket->Addr >> 24) & 0xFF;
			}
			else if(!strcmp( pPacket->FunName , "dp.write.off.md" )){   
				//WriteData_DP(byte address, byte offset, byte[] parameters, DPMode dpmode, int channel_num)
				//dp.write.md 00h 20h 04h "(num-1)"	addr0	addr1	00h 00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x04;      //dp.write.md  0x21    0x31            0x00    0x01    0x02    0x03        0x04  
				data[3] = (pPacket->ParaLength - 1); 
				data[4] = (pPacket->Addr) & 0xFF;	    
				data[5] =  pPacket->Offset;   
				data[6] = (pPacket->Addr >> 16) & 0xFF;
				data[7] = (pPacket->Addr >> 24) & 0xFF;
			}
			else if(!strcmp( pPacket->FunName , "dp.write.off.mx" )){
				//WriteData_DP_MxMode(byte address, byte region, byte offset, byte[] parameters, int channel_num) 
				//dp.write.mx 00h 20h 08h "(num-1)"	"addr[7:0]"	"addr[15:8]" region	00h wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x08;        //dp.write.mx 0x3100                  0x02       0x10    0x11    0x12    0x13        0x14 
				data[3] = (pPacket->ParaLength - 1); 
				data[4] = (pPacket->Addr) & 0xFF;	    
				data[5] =  pPacket->Offset;   
				data[6] =  pPacket->region;
				data[7] = (pPacket->Addr >> 24) & 0xFF;
			}
			memcpy(&data[8], pPacket->Data, pPacket->ParaLength);
			if(DP_Write_Pointer(0x31, (pPacket->ParaLength + 8), data))		SendOCAckPack(pPacket->flag);
			else 															SendOCAckPack(_NG);
		}
		else if (strncmp(pPacket->FunName, "dp.read", 7) == 0) 
		{
			//printf("%s => Addr : 0x%08X, Length : %d \r\n", pPacket->FunName, pPacket->Addr, pPacket->ParaLength);
			
			data[0] = 0x00;	data[1] = 0x20;
			if(!strcmp( pPacket->FunName , "dp.read" )){
			    //[] ReadData_DPCD(byte UpperByteAddress, byte LowerByteAddress, int length, int channel_num) 
			    //dp.read 00h 20h 01h "(num-1)"	"addr[7:0]"	"addr[15:8]" "addr[23:16]"	00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x01;        //dp.read 0x0203 10
			}			
			else if(!strcmp( pPacket->FunName , "dp.read.cl" )){
				//[] ReadData_DP(byte address, int length, DPMode dpmode, int channel_num)
				//dp.read.cl	00h 20h 03h "(num-1)"	addr0	addr1	00h 00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x03;            //dp.read.cl 0x3A 1		
			}
			else if(!strcmp( pPacket->FunName , "dp.read.md" )){
				//[] ReadData_DP(byte address, int length, DPMode dpmode, int channel_num)
				//dp.read.md	00h 20h 05h "(num-1)"	addr0	addr1	00h 00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x05;            //dp.read.md 0x21 16
			}
			else if(!strcmp( pPacket->FunName , "dp.read.mx" )){
				//[] Read_DP_MxMode(byte address, byte region, int length, int channel_num) 
				//dp.read.mx	00h 20h 09h "(num-1)"	"addr[7:0]"	"addr[15:8]" region	00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x09;             //dp.read.mx 0x31                    0x04 2
			}
			else if(!strcmp( pPacket->FunName , "dp.read.ob" )){
				//[] Read_DP_OB(byte UpperByteAddress, byte LowerByteAddress, int length, int channel_num)
				//dp.read.ob	00h 20h 0Bh "(num-1)"	"addr[7:0]"	"addr[15:8]" 00h 00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x0B;             //dp.read.ob 0x3151 5
			}
			else if(!strcmp( pPacket->FunName , "dp.read.ob256" )){
				//[] Read_DP_OB256(byte UpperByteAddress, byte LowerByteAddress, int length, int channel_num) 
				//dp.read.ob256	00h 20h 0Dh "(num-1)"	"addr[7:0]"	"addr[15:8]" 00h 00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x0D;          //dp.read.ob256 0x3151 5

			    //if(pPacket->ParaLength == 256)	Current_measure_On = 0;  // Tact_time Test
				//else								Current_measure_On = 1;  // Tact_time Test
			}
			data[3] = (pPacket->ParaLength - 1); 
			data[4] = (pPacket->Addr) & 0xFF;	    
			data[5] = (pPacket->Addr >> 8) & 0xFF;  
			data[6] = (pPacket->Addr >> 16) & 0xFF;
			data[7] = (pPacket->Addr >> 24) & 0xFF;
			DP_Read_Pointer(0x31, 8, data);

			if(!strcmp( pPacket->FunName , "dp.read.ob" )){
				delay_m(2);
			}

			delay_u(5);
			DPM7K_Read_Fun(0x33, 0xFA, pPacket->ParaLength);
			
			SendOCRDPack(read_table, pPacket->ParaLength);

		}
		else if(strncmp(pPacket->FunName, "dp.read.off", 11) == 0) 
		{	
			//printf("%s => Addr : 0x%08X, Offset : 0x%02X, region : 0x%02X\r\n", pPacket->FunName, pPacket->Addr, pPacket->Offset, pPacket->region);
			
			data[0] = 0x00;	data[1] = 0x20;
			if(!strcmp( pPacket->FunName , "dp.read.off.cl" )){
				//[] ReadData_DP(byte address, byte offset, int length, DPMode dpmode, int channel_num)
				//dp.read.cl	00h 20h 03h "(num-1)"	addr0	addr1	00h 00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x03;                                                                   //dp.read.cl 0x3A 0x03 1		
				data[3] = (pPacket->ParaLength - 1); 
				data[4] = (pPacket->Addr) & 0xFF;	    
				data[5] =  pPacket->Offset;   
				data[6] = (pPacket->Addr >> 16) & 0xFF;
				data[7] = (pPacket->Addr >> 24) & 0xFF;																			 	
			}
			else if(!strcmp( pPacket->FunName , "dp.read.off.md" )){
				//[] ReadData_DP(byte address, byte offset, int length, DPMode dpmode, int channel_num)
				//dp.read.md	00h 20h 05h "(num-1)"	addr0	addr1	00h 00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x05;                                                                  //dp.read.md 0x21 0x31 16                                      	
				data[3] = (pPacket->ParaLength - 1); 
				data[4] = (pPacket->Addr) & 0xFF;	    
				data[5] =  pPacket->Offset;    
				data[6] = (pPacket->Addr >> 16) & 0xFF;
				data[7] = (pPacket->Addr >> 24) & 0xFF;
			}
			else if(!strcmp( pPacket->FunName , "dp.read.off.mx" )){
				//[] Read_DP_MxMode(byte address, byte region, byte offset, int length, int channel_num) 
				//dp.read.mx	00h 20h 09h "(num-1)"	"addr[7:0]"	"addr[15:8]" region	00h rdata0	rdata0	rdata1	rdata2	... rdataN
				data[2] = 0x09;                                                                             //dp.read.mx 0x3100 0x04 2                                               
				data[3] = (pPacket->ParaLength - 1); 
				data[4] = (pPacket->Addr) & 0xFF;	    
				data[5] =  pPacket->Offset;   
				data[6] =  pPacket->region;
				data[7] = (pPacket->Addr >> 24) & 0xFF;
			}
			DP_Read_Pointer(0x31, 8, data);
			delay_m(1);
			DPM7K_Read_Fun(0x33, 0xFA, pPacket->ParaLength);	
			SendOCRDPack(read_table, pPacket->ParaLength);
		}
		else if(strncmp(pPacket->FunName, "dp.sdp", 6) == 0) 
		{
			printf("%s => Addr : 0x%08X \r\n", pPacket->FunName, pPacket->Addr);
			
			data[0] = 0x00;	data[1] = 0x20;
			if(!strcmp( pPacket->FunName , "dp.sdp.write" ))
			{
				//WriteData_SPI(byte address, byte UpperByte, byte LowerByte, int channel_num) 
				//dp.sdp.write	00h 20h 06h "(num-1)"	n0	h1	h2	h3	wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x06;                                                       
			}
			else if(!strcmp( pPacket->FunName , "dp.sdp.md.write" )){
				//WriteData_SDP_MD(byte UpperByteHeader, byte LowerByteHeader, byte[] dataArr, byte sendSize)
				//dp.sdp.md.write 00h 20h 07h "(num-1)"	h0	 h1	  h2   h4	 wdata0	wdata1	wdata2	wdata3	... wdataN
				//dp.sdp.md.write                       0x00 0x08 0x1F 0x00  0x10   0x11    0x12      0x13  ... 0x2F
				data[2] = 0x07;                                                       
			}
			/*else if(!strcmp( pPacket->FunName , "dp.sdp.md.h4.write" )){
				//WriteData_SDP_MD(byte HB0, byte HB1, byte HB2, byte HB3, byte[] dataArr, int channel_num)
				//dp.sdp.md.write 00h 20h 07h "(num-1)"	h0	h1	h2	h4	wdata0	wdata1	wdata2	wdata3	... wdataN
				data[2] = 0x07;                                                       
			}
			else if(!strcmp( pPacket->FunName , "dp.sdp.md.write32" )){
				//FlashWrite(int Header1, int Header2, int packetSize, int WriteDataSize, string filePath, int channel_num)
				//dp.sdp.md.write32	00h 20h 0Ah "N(num-1)"	h0	h1	h2	h4	wdata0	wdata1	wdata2	wdata3	... wdata32*N
				data[2] = 0x0A;                                                       
			}*/

#if 0
			data[3] = (pPacket->ParaLength - 1); 
			data[4] = (pPacket->Addr) & 0xFF;
			data[5] = (pPacket->Addr >> 8) & 0xFF;
			data[6] = 0x1F;
			data[7] = 0x00;
#endif
			data[3] = (pPacket->ParaLength - 1); 
			data[4] = (pPacket->Addr >> 24) & 0xFF;
			data[5] = (pPacket->Addr >> 16) & 0xFF;
			data[6] = (pPacket->Addr >> 8) & 0xFF;
			data[7] = (pPacket->Addr) & 0xFF;

			memcpy(&data[8], pPacket->Data, pPacket->ParaLength);
			if(DP_Write_Pointer(0x31, (pPacket->ParaLength + 8), data))		SendOCAckPack(pPacket->flag);
			else 															SendOCAckPack(_NG);
		}
		else if(strncmp(pPacket->FunName, "dp.idle", 7) == 0) 
		{
			if(!strcmp( pPacket->FunName , "dp.idle.enable" )){
				IDLE_Enable();
			}
			else if(!strcmp( pPacket->FunName , "dp.idle.disable" )){				
				IDLE_Disable();
			}
			else if(!strcmp( pPacket->FunName , "dp.idle.interval" )){
				IDLE_Interval(pPacket->Data);
			}			
			
			SendOCAckPack(pPacket->flag);
		}
		else if(strncmp(pPacket->FunName, "x2846.spi.write", 15) == 0) 
		{
			//x2846.spi.write	10h	A0h	00h	00h	addr [7:0]	addr [15:8]	00h	00h	wdata [7:0]	wdata [15:8] 00h 00h
			//FPGA_Write(0x000A, new byte[] { 0x12, 0x34 }, 0);
			//"x2846.spi.write 0x000A 0x12 0x34"
			printf("%s => Addr : 0x%08X \r\n", pPacket->FunName, pPacket->Addr);
			
			data[0] = 0x10;	data[1] = 0xA0;	data[2] = 0x00;  data[3] = 0x00;                                                         

			data[4] = (pPacket->Addr * 2) & 0xFF; 
			data[5] = ((pPacket->Addr * 2) >> 8) & 0xFF;  		
			data[6] = 0x00;  
			data[7] = 0x00;  

			data[8] = pPacket->Data[0];  
			data[9] = pPacket->Data[1];   		
			data[10] = 0x00;  
			data[11] = 0x00;  

			DP_Write_Pointer(0x31, 12, data);
			SendOCAckPack(pPacket->flag);
		}
		else if(strncmp(pPacket->FunName, "x2846.spi.read", 14) == 0) 
		{
			//x2846.spi.read	11h	A0h	00h	00h	addr [7:0]	addr [15:8]	00h	00h	rdata [7:0]	rdata [15:8] 00h 00h
			//"ipc.x2846.spi.read 0x000A 0x01"
			//"OK: 0x1234 0xABCD 0x5678"	
			printf("%s => Addr : 0x%08X , Length : %d\r\n", pPacket->FunName, pPacket->Addr,pPacket->ParaLength);
			
			data[0] = 0x11;	data[1] = 0xA0;	data[2] = 0x00;  data[3] = 0x00;                                                         

			data[4] = (pPacket->Addr * 2) & 0xFF; 
			data[5] = ((pPacket->Addr * 2) >> 8) & 0xFF;  	   		
			data[6] = 0x00;  
			data[7] = 0x00;  

			DP_Read_Pointer(0x31, 8, data);
			
			delay_u(5);
			DPM7K_Read_Fun(0x33, 0xFA, 2);	
			SendOCRDPack(read_table, 2);
		}
		else if(strncmp(pPacket->FunName, "aux.write", 9) == 0) 
		{
			printf("%s => Addr : 0x%08X \r\n", pPacket->FunName, pPacket->Addr);
			
			data[0] = 0x00;	data[1] = 0x20;
			if(!strcmp( pPacket->FunName , "aux.write.sb" )){
				data[2] = 0x10;                                                       
			}
			else if(!strcmp( pPacket->FunName , "aux.write.sb256" )){
				data[2] = 0x12;                                                       
			}

			data[3] = (pPacket->ParaLength - 1); 
			data[4] = (pPacket->Addr >> 16) & 0xFF;	 
			data[5] = (pPacket->Addr >> 24) & 0xFF;
			data[6] = (pPacket->Addr) & 0xFF;
			data[7] = (pPacket->Addr >> 8) & 0xFF;
			
			memcpy(&data[8], pPacket->Data, pPacket->ParaLength);
			if(DP_Write_Pointer(0x31, (pPacket->ParaLength + 8), data))		SendOCAckPack(pPacket->flag);
			else 															SendOCAckPack(_NG);
		}
		else if(strncmp(pPacket->FunName, "aux.read", 8) == 0) 
		{
			printf("%s => Addr : 0x%08X \r\n", pPacket->FunName, pPacket->Addr);
			
			data[0] = 0x00;	data[1] = 0x20;
			if(!strcmp( pPacket->FunName , "aux.read.sb" )){
				data[2] = 0x11;                                                       
			}
			else if(!strcmp( pPacket->FunName , "aux.read.sb256" )){
				data[2] = 0x13;                                                       
			}

			data[3] = (pPacket->ParaLength - 1); 
			data[4] = (pPacket->Addr >> 16) & 0xFF;	 
			data[5] = (pPacket->Addr >> 24) & 0xFF;
			data[6] = (pPacket->Addr) & 0xFF;
			data[7] = (pPacket->Addr >> 8) & 0xFF;

			DP_Read_Pointer(0x31, 8, data);

			delay_m(2);
			DPM7K_Read_Fun(0x33, 0xFA, pPacket->ParaLength);

			SendOCRDPack(read_table, pPacket->ParaLength); 
		}
		else
		{
			//printf("pPacket->FunName = %s : %d \r\n", pPacket->FunName, pPacket->Addr);
			
		    if(!strcmp( pPacket->FunName , "ALPM_Enable" ))				ALPM_Enable();
			else if(!strcmp( pPacket->FunName , "ALPM_Disable" ))  		ALPM_Disable();
			else if(!strcmp( pPacket->FunName , "DP_DBV_Change" ))  	DP_DBV_Change(pPacket->Addr);
			else if(!strcmp( pPacket->FunName , "DP_VVB" )) 			DP_VVB(pPacket->Addr);
			else if(!strcmp( pPacket->FunName , "SDPLine_Mode" )) 		SDPLineMode_En();
			else if(!strcmp( pPacket->FunName , "SDPFrame_Mode" )) 		SDPFrameMode_En();
			else if(!strcmp( pPacket->FunName , "f_Chip_Erase" )) 		pPacket->flag = D99X_CHIP_ERASE();
			else if(!strcmp( pPacket->FunName , "DP_XSYNC_EN" )) 		DP_XSYNC_EN();
			else if(!strcmp( pPacket->FunName , "PROBE_ALIGN_X" )) 		DPM7K_ALIGN_X();
			else if(!strcmp( pPacket->FunName , "PROBE_ALIGN_Y" )) 		DPM7K_ALIGN_Y();
			else if(!strcmp( pPacket->FunName , "PROBE_ALIGN_XY" )) 	DPM7K_ALIGN_XY();
			else if(!strcmp( pPacket->FunName , "CIRCLE7_INIT" )) 		CIRCLE7_INIT();
			SendOCAckPack(pPacket->flag);
		}
	}
	else if(pHeader->PacketType == E_WRDATA_BULK_PACKET)
	{ 	
		lpWR_DATA_BULK_PACKE pPacket = (lpWR_DATA_BULK_PACKE) pBuff;
		
		unsigned char result = 0;
		unsigned char cmd_count = 0;
		unsigned short cmd_length = 0;
		unsigned short next_pos = 0;
		unsigned int address = 0;
		unsigned char *p;
		
		while(cmd_count < pPacket->cmdCount)
		{
			p = (char *)malloc(sizeof(char) * 512);
			
			cmd_length |= pPacket->Para1[next_pos + 1] << 8;
			cmd_length |= pPacket->Para1[next_pos + 2];

			address |= pPacket->Para1[next_pos + 3] << 24;
			address |= pPacket->Para1[next_pos + 4] << 16;
			address |= pPacket->Para1[next_pos + 5] << 8;
			address |= pPacket->Para1[next_pos + 6];
			
			p[0] = 0x00;
			p[1] = 0x20; 

			switch(pPacket->Para1[next_pos])
			{
				case 0: //sb  aux.write.sb(D-IC)	
					//printf("WRITE DATA BULK SB\r\n");
					p[2] = 0x10;    
					p[3] = (cmd_length - 1); 
					p[4] = (address >> 16) & 0xFF;	 
					p[5] = (address >> 24) & 0xFF;
					p[6] = (address) & 0xFF;
					p[7] = (address >> 8) & 0xFF;
					break;
					
				case 1: //sb256	 aux.write.sb256(D-IC)		
					//printf("WRITE DATA BULK SB256\r\n");
					p[2] = 0x12;
					p[3] = (cmd_length - 1); 
					p[4] = (address >> 16) & 0xFF;	 
					p[5] = (address >> 24) & 0xFF;
					p[6] = (address) & 0xFF;
					p[7] = (address >> 8) & 0xFF;
					break;
					
				case 2: //sdp.md				
					//printf("WRITE DATA BULK SDP_MD\r\n");
					p[2] = 0x07;   
					p[3] = (cmd_length - 1); 
					p[4] = (address >> 24) & 0xFF;
					p[5] = (address >> 16) & 0xFF;
					p[6] = (address >> 8) & 0xFF;
					p[7] = (address) & 0xFF;	
					break;
					
				case 3: //dpcd
					//printf("WRITE DATA BULK DPCD\r\n");
					p[2] = 0x00;   
					p[3] = (cmd_length - 1); 
					p[4] = (address) & 0xFF;	    
					p[5] = (address >> 8) & 0xFF;  
					p[6] = (address >> 16) & 0xFF;
					p[7] = (address >> 24) & 0xFF;
					break;	
			}

			memcpy(&p[8], &pPacket->Para1[next_pos + 7], cmd_length);
			
			result = DP_Write_Pointer(0x31, (cmd_length + 8), p);

			next_pos += cmd_length + 3;
			cmd_count++;

			cmd_length = 0;
			address = 0;

			memset(p, 0, sizeof(p));

			free(p);

			if(result == FALSE)		break;
		}

		if(result == FALSE)		SendAckPack(0);
		else					SendAckPack(1);
	}
	else if(pHeader->PacketType == E_OC_VI_PACKET) //f_OC_VI_CHK->(ALL, 1, Mode, Type); 
	{ 	
		lpSYNC_VI_PACKE pPacket = (lpSYNC_VI_PACKE) pBuff;
		//printf("f_OC_VI_CHK = %d, %d \r\n",  pPacket->Mode, pPacket->Type);
		PocbSetting.gm_Sen_Mode = pPacket->Mode;
		PocbSetting.gm_Sen_Type = pPacket->Type;
		
		if(pPacket->Mode == 0) 		Current_measure_Type = 3; // Single
		else if(pPacket->Mode == 1)	Current_measure_Type = 4; // Continue
		
		AD_measure_SINGLE(8, pPacket->Type);
		//delay_m(2);
		sendSingeVIPack();
	}
	else if(pHeader->PacketType == E_OC_LIMITPACKET) //f_OC_VI_CHK->(ALL, 1, Mode, Type); 
	{ 
		if(1)//!strcmp( pPacket->FunName , "f_SLOT_LMT_CHK" ))
		{
			printf("f_SLOT_LMT_CHK \r\n");
			sendLimitAckPack();
			//SendAckPack(1);
		}
	}
	else if(pHeader->PacketType == E_DUAL_BOX_PACKET)
	{ 
		GlobalSetting1.DPM7K_Init_Flag = 1;
		lpOC_BOX_PACKET pPacket = (lpOC_BOX_PACKET)pBuff;

		int box_color_r, box_color_g, box_color_b;
		int bg_color_r, bg_color_g, bg_color_b;

		if(ModeInfo.gm_BIT_DEPTH == 8)
		{			
			box_color_r = pPacket->DUAL_BOX_COLOR_R << BIT_SHIFT_2;
			box_color_g = pPacket->DUAL_BOX_COLOR_G << BIT_SHIFT_2;
			box_color_b = pPacket->DUAL_BOX_COLOR_B << BIT_SHIFT_2;

			bg_color_r = pPacket->DUAL_BACK_COLOR_R << BIT_SHIFT_2;
			bg_color_g = pPacket->DUAL_BACK_COLOR_G << BIT_SHIFT_2;
			bg_color_b = pPacket->DUAL_BACK_COLOR_B << BIT_SHIFT_2;
		}
		else if(ModeInfo.gm_BIT_DEPTH == 9)
		{	
			box_color_r = pPacket->DUAL_BOX_COLOR_R << BIT_SHIFT_1;
			box_color_g = pPacket->DUAL_BOX_COLOR_G << BIT_SHIFT_1;
			box_color_b = pPacket->DUAL_BOX_COLOR_B << BIT_SHIFT_1;

			bg_color_r = pPacket->DUAL_BACK_COLOR_R << BIT_SHIFT_1;
			bg_color_g = pPacket->DUAL_BACK_COLOR_G << BIT_SHIFT_1;
			bg_color_b = pPacket->DUAL_BACK_COLOR_B << BIT_SHIFT_1;
		}
		else
		{
			box_color_r = pPacket->DUAL_BOX_COLOR_R;
			box_color_g = pPacket->DUAL_BOX_COLOR_G;
			box_color_b = pPacket->DUAL_BOX_COLOR_B;

			bg_color_r = pPacket->DUAL_BACK_COLOR_R;
			bg_color_g = pPacket->DUAL_BACK_COLOR_G;
			bg_color_b = pPacket->DUAL_BACK_COLOR_B;
		}
		
		if(strcmp(pPacket->FunName, "image.box2") == 0)
		{
		    //printf("image.box2 : box_x1(%d), box_Y1(%d), box_color(%d,%d,%d)\r\n",pPacket->DUAL_BOX_X[0],pPacket->DUAL_BOX_Y[0],pPacket->DUAL_BOX_COLOR_R,pPacket->DUAL_BOX_COLOR_G,pPacket->DUAL_BOX_COLOR_B); 
			//printf("image.box2 : box_x2(%d), box_Y2(%d), back_color(%d,%d,%d)\r\n",pPacket->DUAL_BOX_X[1],pPacket->DUAL_BOX_Y[1],pPacket->DUAL_BACK_COLOR_R,pPacket->DUAL_BACK_COLOR_G,pPacket->DUAL_BACK_COLOR_B); 

			//DP_Write(0xE5, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xE5   width	 HACT 
			//DP_Write(0xE6, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xE6   height	 VACT 

			DP_Write(0xE2, 2, (box_color_b >> 2), (((box_color_g << 6) & 0xFF00) >> 8));   		//spi.write 0xE2	 ((box_g<<6) & 0xFF00 | (box_b>>2) )                   
			DP_Write(0xE3, 2, (box_color_r >> 2), 0x00);                                        //spi.write 0xE3	 (box_r>>2));            
			DP_Write(0xD0, 2, ((box_color_b & 0x03) << 4), (((box_color_r & 0x03) << 4) | (box_color_g & 0x03)));   //spi.write 0xD0	 ((box_r&0x3)<<12) | ((box_g&0x3)<<8) | ((box_b&0x3)<<4) );

			DP_Write(0xFA, 2, (box_color_b >> 2), (((box_color_g << 6) & 0xFF00) >> 8));   		//spi.write 0xFA	 ((box_g << 6) & 0xFF00) | (box_b >> 2)		
			DP_Write(0xFB, 2, (box_color_r >> 2), 0x00);								  		//spi.write 0xFB	 (box_r >> 2)
			DP_Write(0xD2, 2, ((box_color_b & 0x03) << 4), (((box_color_r & 0x03)<<4) | (box_color_g & 0x03)));  //spi.write 0xD2	 ((box_r & 0x3) << 12) | ((box_g & 0x3) << 8) | ((box_b & 0x3) << 4)

			DP_Write(0xFC, 2, (bg_color_b >> 2), (((bg_color_g << 6) & 0xFF00) >> 8));	  //spi.write 0xFC	 	 ((bg_g << 6) & 0xFF00) | (bg_b >> 2)
			DP_Write(0xFD, 2, (bg_color_r >> 2), 0x00);									  	//spi.write 0xFD	 (bg_ r >> 2)	
			DP_Write(0xD3, 2, ((bg_color_b & 0x03)<<4), (((bg_color_r & 0x03)<<4) | (bg_color_g & 0x03)));  //spi.write 0xD3	 ((bg_r & 0x3) << 12) | ((bg_g & 0x3) << 8) | ((bg_b & 0x3) << 4)		
			
			DP_Write(0xF6, 2, (pPacket->DUAL_BOX_X[0] & 0xFF), ((pPacket->DUAL_BOX_X[0] & 0xFF00) >> 8)); 				 //spi.write 0xF6 box_x1 //# BOX1 start_x: 200
			DP_Write(0xF7, 2, (pPacket->DUAL_BOX_Y[0] & 0xFF), ((pPacket->DUAL_BOX_Y[0] & 0xFF00) >> 8)); 				 //spi.write 0xF7 box_y1 //# BOX1 end_x: 1
			DP_Write(0xF8, 2, (pPacket->DUAL_BOX_X[1] & 0xFF), ((pPacket->DUAL_BOX_X[1] & 0xFF00) >> 8)); 				 //spi.write 0xF8 box_x2 //# BOX1 start_y : 880
			DP_Write(0xF9, 2, (pPacket->DUAL_BOX_Y[1] & 0xFF), ((pPacket->DUAL_BOX_Y[1] & 0xFF00) >> 8)); 				 //spi.write 0xF9 box_y2 //# BOX1 end_y : 200

			DP_Write(0xE7, 2, 0x01, 0x00);	//spi.write 0xE7	 0x0001 # 0x0001  when hh / 0x0000 when vv		
			DP_Write(0xE0, 2, 0x01, 0x00); 
			DP_Write(0xE1, 2, 0x53, 0x00);	 //	spi.write 0xE1 0x0053 
			DP_Write(0x90, 2, 0x00, 0x00);		//spi.write 0x90 0x0000
    
		}
	    else if(strcmp(pPacket->FunName, "image.box.dual") == 0)
	    {   	    
			//printf("image.box.dual : box1_x1(%d), box1_Y1(%d), box_color(%d,%d,%d)\r\n",pPacket->DUAL_BOX_X[0],pPacket->DUAL_BOX_Y[0],pPacket->DUAL_BOX_COLOR_R,pPacket->DUAL_BOX_COLOR_G,pPacket->DUAL_BOX_COLOR_B); 
			//printf("image.box.dual : box1_x2(%d), box1_Y2(%d), back_color(%d,%d,%d)\r\n",pPacket->DUAL_BOX_X[1],pPacket->DUAL_BOX_Y[1],pPacket->DUAL_BACK_COLOR_R,pPacket->DUAL_BACK_COLOR_G,pPacket->DUAL_BACK_COLOR_B); 
			//printf("image.box.dual : box2_x1(%d), box2_Y1(%d), box2_x1(%d), box2_Y1(%d)\r\n",pPacket->DUAL_BOX_X[2],pPacket->DUAL_BOX_Y[2],pPacket->DUAL_BOX_X[3],pPacket->DUAL_BOX_Y[3]); 

			//DP_Write(0xE5, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xE5   width	 HACT 
			//DP_Write(0xE6, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xE6   height	 VACT 

			DP_Write(0xE2, 2, (box_color_b >> 2), (((box_color_g << 6) & 0xFF00) >> 8));   	//spi.write 0xE2	 ((box_g<<6) & 0xFF00 | (box_b>>2) )                   
			DP_Write(0xE3, 2, (box_color_r >> 2), 0x00);                                      //spi.write 0xE3	 (box_r>>2));            
			DP_Write(0xD0, 2, ((box_color_b & 0x03) << 4), (((box_color_r & 0x03) << 4) | (box_color_g & 0x03)));                                                								//spi.write 0xD0	 ((box_r&0x3)<<12) | ((box_g&0x3)<<8) | ((box_b&0x3)<<4) );

			DP_Write(0xFA, 2, (bg_color_b >> 2), (((bg_color_g << 6) & 0xFF00) >> 8));   	//spi.write 0xFA	 ((bg_g << 6) & 0xFF00) | (bg_b >> 2)	
			DP_Write(0xFB, 2, (bg_color_r >> 2), 0x00);								  		//spi.write 0xFB	 (bg_ r >> 2)	
			DP_Write(0xD2, 2, ((bg_color_b & 0x03) << 4), (((bg_color_r & 0x03) << 4) | (bg_color_g & 0x03)));  									  										//spi.write 0xD2	 ((bg_r & 0x3) << 12) | ((bg_g & 0x3) << 8) | ((bg_b & 0x3) << 4)	

			DP_Write(0xF2, 2, (pPacket->DUAL_BOX_X[0] & 0xFF), ((pPacket->DUAL_BOX_X[0] & 0xFF00) >> 8)); 				 //spi.write 0xF2 box1_X1 //# BOX1 start_x: 100
			DP_Write(0xF3, 2, (pPacket->DUAL_BOX_Y[0] & 0xFF), ((pPacket->DUAL_BOX_Y[0] & 0xFF00) >> 8)); 				 //spi.write 0xF3 box1_Y1 //# BOX1 end_x: 300
			DP_Write(0xF4, 2, (pPacket->DUAL_BOX_X[1] & 0xFF), ((pPacket->DUAL_BOX_X[1] & 0xFF00) >> 8)); 				 //spi.write 0xF4 box1_X2 //# BOX1 start_y : 600
			DP_Write(0xF5, 2, (pPacket->DUAL_BOX_Y[1] & 0xFF), ((pPacket->DUAL_BOX_Y[1] & 0xFF00) >> 8)); 				 //spi.write 0xF5 box1_Y2 //# BOX1 end_y : 800

			DP_Write(0xF6, 2, (pPacket->DUAL_BOX_X[2] & 0xFF), ((pPacket->DUAL_BOX_X[2] & 0xFF00) >> 8)); 				 //spi.write 0xF6 box2_X1 //# BOX2 start_x: 1000
			DP_Write(0xF7, 2, (pPacket->DUAL_BOX_Y[2] & 0xFF), ((pPacket->DUAL_BOX_Y[2] & 0xFF00) >> 8)); 				 //spi.write 0xF7 box2_Y1 //# BOX2 end_x: 2000
			DP_Write(0xF8, 2, (pPacket->DUAL_BOX_X[3] & 0xFF), ((pPacket->DUAL_BOX_X[3] & 0xFF00) >> 8)); 				 //spi.write 0xF8 box2_X2 //# BOX2 start_y : 1200
			DP_Write(0xF9, 2, (pPacket->DUAL_BOX_Y[3] & 0xFF), ((pPacket->DUAL_BOX_Y[3] & 0xFF00) >> 8)); 				 //spi.write 0xF9 box2_Y2 //# BOX2 end_y : 2300 

			DP_Write(0xE7, 2, 0x01, 0x00);	//spi.write 0xE7	 0x0001 # 0x0001  when hh / 0x0000 when vv		
			DP_Write(0xE0, 2, 0x01, 0x00); 
			DP_Write(0xE1, 2, 0x43, 0x00);	 //	spi.write 0xE1 0x0043 
			DP_Write(0x90, 2, 0x00, 0x00);	 //spi.write 0x90 0x0000
			
	   	}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_CIRCLE_PTN_PACKET)
	{ 
		GlobalSetting1.DPM7K_Init_Flag = 1;		
		lpOC_CIRCLE_PACKET pPacket = (lpOC_CIRCLE_PACKET)pBuff;
		int circle_color[18];
		unsigned char i;

		if(ModeInfo.gm_BIT_DEPTH == 8)
		{			
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_2;
			}
		}
		else if(ModeInfo.gm_BIT_DEPTH == 9)
		{	
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_1;
			}
		}
		else
		{
			for(i = 0; i <(sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i];
			}
		}

		if(strcmp(pPacket->FunName, "image.circle3") == 0)
	    {   
		#if 0
	        printf("image.circle3_rgb0~5 : ");
			for(k=0; k<18; k++)
			{
				printf("%d, ",pPacket->CIRCLE_COLOR[k]); 
			}
			printf("\r\n");
			
	        printf("image.circle3_xy0~3 : ");
			for(k=0; k<12; k++)
			{
				printf("%d, ",pPacket->CIRCLE_XY[k]); 
			}
			printf("\r\n");
			
	        printf("image.circle3_Y4 : %d, W : %d\r\n",pPacket->CIRCLE_Y4, pPacket->CIRCLE_W); 
		#endif
		
			//				r0	   r1	  r2	 r3 		  r4	 r5 	x0 y0 rx0 ry0 x1  y1 rx1 rx2  x2  y2  x3  y3   y4	w
			//image.circle3 0 0 0  0 0 0  0 0 0  746 746 746  0 0 0  0 0 0	0  0  0   0   207 96 34  34   206 0   274 2868 2868 1 # D994 UDIR 3pi X
			//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
			//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 
		
			DP_Write(0xE2, 2, (circle_color[2] >> 2), (((circle_color[1] << 6) & 0xFF00) >> 8));   			//spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
			DP_Write(0xE3, 2, (circle_color[0] >> 2), 0x00);                                            	//spi.write 0xE3   (r0>>2));            
			DP_Write(0xD0, 2, ((circle_color[2] & 0x03) << 4), (((circle_color[0] & 0x03) << 4) | (circle_color[1] & 0x03)));                                              									//spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) );
			
			DP_Write(0xDB, 2, ((circle_color[5] << 2)  & 0xFF), (((circle_color[5] << 2) & 0xFF00) >> 8));   //spi.write 0xDB   b1 << 2			
			DP_Write(0xDC, 2, ((circle_color[4] << 2)  & 0xFF), (((circle_color[4] << 2) & 0xFF00) >> 8));   //Spi.write 0xDC   g1<<2
			DP_Write(0xDD, 2, ((circle_color[3] << 2)  & 0xFF), (((circle_color[3] << 2) & 0xFF00) >> 8));   //spi.write 0xDD   r1 <<2
			
			DP_Write(0xDE, 2, ((circle_color[8] << 2)  & 0xFF), (((circle_color[8] << 2) & 0xFF00) >> 8));  //spi.write 0xDE   b2 << 2
			DP_Write(0xFE, 2, ((circle_color[7] << 2)  & 0xFF), (((circle_color[7] << 2) & 0xFF00) >> 8));  //spi.write 0xFE   g2<<2 
			DP_Write(0xFF, 2, ((circle_color[6] << 2)  & 0xFF), (((circle_color[6] << 2) & 0xFF00) >> 8));  //spi.write 0xFF   r2 <<2 

			DP_Write(0xFA, 2, (circle_color[11] >> 2), (((circle_color[10]<<6) & 0xFF00) >> 8));   	//spi.write 0xFA	 ((g3 << 6) & 0xFF00) | (b3 >> 2)
			DP_Write(0xFB, 2, (circle_color[9] >> 2), 0x00);								  			//spi.write 0xFB	 (r3 >> 2)
			DP_Write(0xD2, 2, ((circle_color[11] & 0x03) << 4), (((circle_color[9] & 0x03) << 4) | (circle_color[10] & 0x03))); 										  										//spi.write 0xD2	 ((r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
			
			DP_Write(0xFC, 2, (circle_color[14] >> 2), (((circle_color[13]<<6) & 0xFF00) >> 8));	   //spi.write 0xFC	 ((g4 << 6) & 0xFF00) | (b4 >> 2)
			DP_Write(0xFD, 2, (circle_color[12] >> 2), 0x00);									  		//spi.write 0xFD	 (r4 >> 2)
			DP_Write(0xD3, 2, ((circle_color[14] & 0x03) << 4), (((circle_color[12] & 0x03) << 4) | (circle_color[13] & 0x03))); 									 										//spi.write 0xD3	 (r4 & 0x3) << 12) | ((g4 & 0x3) << 8) | ((b4 & 0x3) << 4)
			
			DP_Write(0xD8, 2, ((circle_color[17] << 2)  & 0xFF), (((circle_color[17] << 2) & 0xFF00) >> 8));    //spi.write 0xD8   b5 << 2
			DP_Write(0xD9, 2, ((circle_color[16] << 2)  & 0xFF), (((circle_color[16] << 2) & 0xFF00) >> 8));    //spi.write 0xD9   g5 << 2
			DP_Write(0xDA, 2, ((circle_color[15] << 2)  & 0xFF), (((circle_color[15] << 2) & 0xFF00) >> 8));    //spi.write 0xDA   r5 << 2

			DP_Write(0xF4, 2, (pPacket->CIRCLE_XY[2] & 0xFF), ((pPacket->CIRCLE_XY[2] & 0xFF00) >> 8));                      //spi.write 0xF4   rx0   # radius X0 
			DP_Write(0xF5, 2, (pPacket->CIRCLE_XY[3] & 0xFF), ((pPacket->CIRCLE_XY[3] & 0xFF00) >> 8));                      //spi.write 0xF5   ry0   # radius Y0	
			DP_Write(0xF6, 2, (pPacket->CIRCLE_XY[0] & 0xFF), ((pPacket->CIRCLE_XY[0] & 0xFF00) >> 8));                      //spi.write 0xF6   x0    # Center X0 
			DP_Write(0xF7, 2, (pPacket->CIRCLE_XY[1] & 0xFF), ((pPacket->CIRCLE_XY[1] & 0xFF00) >> 8));                      //spi.write 0xF7   y0    # Center Y0 
			
			DP_Write(0xE8, 2, (pPacket->CIRCLE_XY[6] & 0xFF), ((pPacket->CIRCLE_XY[6] & 0xFF00) >> 8));				  //spi.write 0xE8	 rx1   # radius X1 // 34
			DP_Write(0xE9, 2, (pPacket->CIRCLE_XY[7] & 0xFF), ((pPacket->CIRCLE_XY[7] & 0xFF00) >> 8));				  //spi.write 0xE9	 ry1   # radius Y1 // 34
			DP_Write(0xEA, 2, (pPacket->CIRCLE_XY[4] & 0xFF), ((pPacket->CIRCLE_XY[4] & 0xFF00) >> 8)); 			 //spi.write 0xEA	x1	  # Center X1 // 207
			DP_Write(0xEB, 2, (pPacket->CIRCLE_XY[5] & 0xFF), ((pPacket->CIRCLE_XY[5] & 0xFF00) >> 8));				  //spi.write 0xEB	 y1    # Center Y1 // 96
			
			DP_Write(0xF0, 2, (pPacket->CIRCLE_XY[8] & 0xFF), ((pPacket->CIRCLE_XY[8] & 0xFF00) >> 8)); 			 //spi.write 0xF0	x2		 # X2(OK) // 206
			DP_Write(0xF1, 2, (pPacket->CIRCLE_XY[10] & 0xFF), ((pPacket->CIRCLE_XY[10] & 0xFF00) >> 8)); 			 //spi.write 0xF1	y2(NG)	 # X3(OK) // 274
			DP_Write(0xF2, 2, (pPacket->CIRCLE_XY[9] & 0xFF), ((pPacket->CIRCLE_XY[9] & 0xFF00) >> 8)); 		     //spi.write 0xF2	 x3(NG)   # Y2(OK) // 0
			DP_Write(0xF3, 2, (pPacket->CIRCLE_XY[11] & 0xFF), ((pPacket->CIRCLE_XY[11] & 0xFF00) >> 8));			 //spi.write 0xF3	y3		 # Y3(OK) // 2868
			
			DP_Write(0xF8, 2, (pPacket->CIRCLE_Y4 & 0xFF), ((pPacket->CIRCLE_Y4 & 0xFF00) >> 8));				 //spi.write 0xF8	y4	  # Y4
			DP_Write(0xF9, 2, (pPacket->CIRCLE_W & 0xFF), ((pPacket->CIRCLE_W & 0xFF00) >> 8)); 				  //spi.write 0xF9	 w	   # W

			if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022)
			{
				DP_Write(0xE7, 2, 0x00, 0x00); // h	 
			}
			else
			{
				DP_Write(0xE7, 2, 0x01, 0x00); // v
			}
			
			DP_Write(0xE0, 2, 0x01, 0x00);	   
			DP_Write(0xE1, 2, 0x34, 0x00);	 
		
			DP_Write(0x90, 2, 0x00, 0x00);		//spi.write 0x90 0x0000

	   	}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_CIRCLE6_PTN_PACKET)
	{ 
		GlobalSetting1.DPM7K_Init_Flag = 1;
		unsigned char type,w0,w1;
		lpOC_CIRCLE6_PACKET pPacket = (lpOC_CIRCLE6_PACKET)pBuff;
		int circle_color[15];
		unsigned char i;

		if(ModeInfo.gm_BIT_DEPTH == 8)
		{			
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_2;
			}
		}
		else if(ModeInfo.gm_BIT_DEPTH == 9)
		{	
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_1;
			}
		}
		else
		{
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i];
			}
		}

		if(strcmp(pPacket->FunName, "image.circle6") == 0)
	    {  
			//pnc code :  image.circle6 0 0 0 1022 1022 1022 0 0 0 373 373 373 0 0 0 330 480 330 330 3 1 v 1 1 1574 v
   			//Display_UDIR_Circle6_Pattern(color:0,0,0,746,746,746,0,0,0,746,746,746,0,0,0, area:330,480,330,330, width:1,1,1,1, hv:0,0, y1:1611)
			
	        printf("image.circle6_rgb0~4 : ");
			/*for(k=0; k<15; k++) // 0x20 ~ 0x2F
			{
				printf("%d, ",pPacket->CIRCLE_COLOR[k]); 
			}
			printf("\r\n");*/		
			//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
			//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

			DP_Write(0xE2, 2, (circle_color[2] >> 2), (((circle_color[1] << 6) & 0xFF00) >> 8));				//spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )					
			DP_Write(0xE3, 2, (circle_color[0] >> 2), 0x00); 													//spi.write 0xE3   (r0>>2));			
			DP_Write(0xD0, 2, ((circle_color[2] & 0x03) << 4), (((circle_color[0] & 0x03) << 4) | (circle_color[1] & 0x03))); 		//spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) );

			DP_Write(0xDB, 2, ((circle_color[5] << 2)	& 0xFF), (((circle_color[5] << 2) & 0xFF00) >> 8));	 //spi.write 0xDB	b1 << 2 		
			DP_Write(0xDC, 2, ((circle_color[4] << 2)	& 0xFF), (((circle_color[4] << 2) & 0xFF00) >> 8));	 //Spi.write 0xDC	g1<<2
			DP_Write(0xDD, 2, ((circle_color[3] << 2)	& 0xFF), (((circle_color[3] << 2) & 0xFF00) >> 8));	 //spi.write 0xDD	r1 <<2

			DP_Write(0xFA, 2, (circle_color[8] >> 2), (((circle_color[7]<<6) & 0xFF00) >> 8));		//spi.write 0xFA	 ((g2 << 6) & 0xFF00) | (b2 >> 2)
			DP_Write(0xFB, 2, (circle_color[6] >> 2), 0x00); 									//spi.write 0xFB	 (r2 >> 2)
			DP_Write(0xD2, 2, ((circle_color[8] & 0x03) << 4), (((circle_color[6] & 0x03) << 4) | (circle_color[7] & 0x03))); 		//spi.write 0xD2	 ((r2 & 0x3) << 12) | ((g2 & 0x3) << 8) | ((b2 & 0x3) << 4)

			DP_Write(0xFC, 2, (circle_color[11] >> 2), (((circle_color[10]<<6) & 0xFF00) >> 8));		//spi.write 0xFC	 ((g3 << 6) & 0xFF00) | (b3 >> 2)
			DP_Write(0xFD, 2, (circle_color[9] >> 2), 0x00);											//spi.write 0xFD	 (r3 >> 2)
			DP_Write(0xD3, 2, ((circle_color[11] & 0x03) << 4), (((circle_color[9] & 0x03) << 4) | (circle_color[10] & 0x03)));    //spi.write 0xD3	 (r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)

			DP_Write(0xD8, 2, ((circle_color[14] << 2)  & 0xFF), (((circle_color[14] << 2) & 0xFF00) >> 8));    //spi.write 0xD8   b4 << 2
			DP_Write(0xD9, 2, ((circle_color[13] << 2)  & 0xFF), (((circle_color[13] << 2) & 0xFF00) >> 8));    //spi.write 0xD9   g4 << 2
			DP_Write(0xDA, 2, ((circle_color[12] << 2)  & 0xFF), (((circle_color[12] << 2) & 0xFF00) >> 8));    //spi.write 0xDA   r4 << 2

			DP_Write(0xF4, 2, (pPacket->CIRCLE_XY[2] & 0xFF), ((pPacket->CIRCLE_XY[2] & 0xFF00) >> 8)); 					 //spi.write 0xF4	rx0   # radius X0 
			DP_Write(0xF5, 2, (pPacket->CIRCLE_XY[3] & 0xFF), ((pPacket->CIRCLE_XY[3] & 0xFF00) >> 8)); 					 //spi.write 0xF5	ry0   # radius Y0	
			DP_Write(0xF6, 2, (pPacket->CIRCLE_XY[0] & 0xFF), ((pPacket->CIRCLE_XY[0] & 0xFF00) >> 8)); 					 //spi.write 0xF6	x0	  # Center X0 
			DP_Write(0xF7, 2, (pPacket->CIRCLE_XY[1] & 0xFF), ((pPacket->CIRCLE_XY[1] & 0xFF00) >> 8)); 					 //spi.write 0xF7	y0	  # Center Y0 

			DP_Write(0xF8, 2, (pPacket->CIRCLE_Y1 & 0xFF), ((pPacket->CIRCLE_Y1 & 0xFF00) >> 8));				 //spi.write 0xF8	y4	  # Y1

			//spi.write 0x31 0x00 0x38 0x00 0x00 0xXX 0xXX 0xXX # w00 w01 h/v w10 w11 h/v 
			//Spi.write 0x30 0x01

			//CIRCLE_HV[2] "h" 1 ,  "v"  0 
			if(pPacket->CIRCLE_HV[0] == 0 && pPacket->CIRCLE_HV[1] == 0)		type = 0x03;
			else if(pPacket->CIRCLE_HV[0] == 1 && pPacket->CIRCLE_HV[1] == 0)	type = 0x02;
			else if(pPacket->CIRCLE_HV[0] == 0 && pPacket->CIRCLE_HV[1] == 1)	type = 0x01;
			else																type = 0x00;

			w0 = pPacket->CIRCLE_W[0]+ (16*pPacket->CIRCLE_W[1]);
			w1 = pPacket->CIRCLE_W[2]+ (16*pPacket->CIRCLE_W[3]);
				
			DP_Write(0x31, 7, 0x00, 0x38, 0x00, 0x00, type, w0, w1);	

			DP_Write(0xE0, 2, 0x01, 0x00);	   
			DP_Write(0xE1, 2, 0x37, 0x00);	 

			DP_Write(0x90, 2, 0x00, 0x00);		//spi.write 0x90 0x0000

#if 0			
	        printf("image.circle6_x0y0rx0ry0 : ");
			for(k=0; k<4; k++)
			{
				printf("(CIRCLE_XY)%d",pPacket->CIRCLE_XY[k]); 
			}
			printf("\r\n");

			printf("image.circle6_w00~11 : ");
			for(k=0; k<4; k++)
			{
				printf("(CIRCLE_W)%d",pPacket->CIRCLE_W[k]); 
			}
			printf("\r\n");	
			printf("image.circle6 : (CIRCLE_HV)%d %d\r\n",pPacket->CIRCLE_HV[0],pPacket->CIRCLE_HV[1]); 
			printf("image.circle6 : (CIRCLE_Y1)%d\r\n",pPacket->CIRCLE_Y1); 
#endif
	   	}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_CIRCLE7_PTN_PACKET)
	{ 
		GlobalSetting1.DPM7K_Init_Flag = 1;
		lpOC_CIRCLE7_PACKET pPacket = (lpOC_CIRCLE7_PACKET)pBuff;
		int circle_color[18];
		unsigned char i;
		
		if(ModeInfo.gm_BIT_DEPTH == 8)
		{			
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_2;
			}
		}
		else if(ModeInfo.gm_BIT_DEPTH == 9)
		{	
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_1;
			}
		}
		else
		{
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i];
			}
		}

		printf("pPacket->FunName = %s \r\n", pPacket->FunName);

		if(strcmp(pPacket->FunName, "image.circle7") == 0)
	    {  
		    //image.circle7 r0       r1       r2       r3         r4         r5         x0  y0  rx0 ry0 y1
			//image.circle7 255 0 0  0 255 0  0 0 255  255 255 0  0 255 255  255 0 255  200 300 400 500 1500
#if 0
			printf("image.circle7_rgb0~5 : ");
			for(k=0; k<18; k++) // 0x20 ~ 0x2F
			{
				printf("%d, ",pPacket->CIRCLE_COLOR[k]); 
			}
			printf("\r\n");

			printf("image.circle7_x0y0rx0ry0 : ");
			for(k=0; k<4; k++)
			{
				printf("(CIRCLE_XY)%d",pPacket->CIRCLE_XY[k]); 
			}
			printf("\r\n");
			printf("image.circle7 : (CIRCLE_Y1)%d\r\n",pPacket->CIRCLE_Y1); 
#endif
			//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
			//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

			DP_Write(0xE2, 2, (circle_color[2] >> 2), (((circle_color[1]<<6) & 0xFF00) >> 8));   	//spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )                    
			DP_Write(0xE3, 2, (circle_color[0] >> 2), 0x00);                                      //spi.write 0xE3   (r0>>2));            
			DP_Write(0xD0, 2, ((circle_color[2] & 0x03) << 4), (((circle_color[0] & 0x03) << 4) | (circle_color[1] & 0x03)));                                               									//spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) ); 
			
			DP_Write(0xDE, 2, ((circle_color[5] << 2)  & 0xFF), (((circle_color[5] << 2) & 0xFF00) >> 8)); //spi.write 0xDE   b1 <<2
			DP_Write(0xFE, 2, ((circle_color[4] << 2)  & 0xFF), (((circle_color[4] << 2) & 0xFF00) >> 8)); //spi.write 0xFE	  g1 <<2	
			DP_Write(0xFF, 2, ((circle_color[3] << 2)  & 0xFF), (((circle_color[3] << 2) & 0xFF00) >> 8)); //spi.write 0xFF	  r1 <<2 
			
			DP_Write(0xFA, 2, (circle_color[8] >> 2), (((circle_color[7] << 6) & 0xFF00) >> 8));  //spi.write 0xFA   ((g2 << 6) & 0xFF00) | (b2 >> 2)
			DP_Write(0xFB, 2, (circle_color[6] >> 2), 0x00);                                      //spi.write 0xFB   (r2 >> 2)
			DP_Write(0xD2, 2, ((circle_color[8] & 0x03) << 4), (((circle_color[6] & 0x03) << 4) | (circle_color[7] & 0x03)));                                              									 //spi.write 0xD2   ((r2 & 0x3) << 12) | ((g2 & 0x3) << 8) | ((b2 & 0x3) << 4)
			
			DP_Write(0xFC, 2, (circle_color[11] >> 2), (((circle_color[10] << 6) & 0xFF00) >> 8));      //spi.write 0xFC   ((g3 << 6) & 0xFF00) | (b3 >> 2)
			DP_Write(0xFD, 2, (circle_color[9] >> 2), 0x00);                                           	//spi.write 0xFD   (r3 >> 2)
			DP_Write(0xD3, 2, ((circle_color[11] & 0x03) << 4), (((circle_color[9] & 0x03) << 4) | (circle_color[10] & 0x03)));                                             									 //spi.write 0xD3   (r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)
			
			DP_Write(0xD8, 2, ((circle_color[14] << 2)  & 0xFF), (((circle_color[14] << 2) & 0xFF00) >> 8)); //spi.write 0xD8   b4 << 2
			DP_Write(0xD9, 2, ((circle_color[13] << 2)  & 0xFF), (((circle_color[13] << 2) & 0xFF00) >> 8)); //spi.write 0xD9   g4 << 2
			DP_Write(0xDA, 2, ((circle_color[12] << 2)  & 0xFF), (((circle_color[12] << 2) & 0xFF00) >> 8)); //spi.write 0xDA   r4 << 2

			DP_Write(0xDB, 2, ((circle_color[17] << 2)  & 0xFF), (((circle_color[17] << 2) & 0xFF00) >> 8)); //spi.write 0xDB   b5 << 2
			DP_Write(0xDC, 2, ((circle_color[16] << 2)  & 0xFF), (((circle_color[16] << 2) & 0xFF00) >> 8)); //spi.write 0xDC   g5 << 2
			DP_Write(0xDD, 2, ((circle_color[15] << 2)  & 0xFF), (((circle_color[15] << 2) & 0xFF00) >> 8)); //spi.write 0xDD   r5 << 2
			
			DP_Write(0xF4, 2, (pPacket->CIRCLE_XY[2] & 0xFF), ((pPacket->CIRCLE_XY[2] & 0xFF00) >> 8));                      //spi.write 0xF4   rx0   # radius X0 
			DP_Write(0xF5, 2, (pPacket->CIRCLE_XY[3] & 0xFF), ((pPacket->CIRCLE_XY[3] & 0xFF00) >> 8));                      //spi.write 0xF5   ry0   # radius Y0	
			DP_Write(0xF6, 2, (pPacket->CIRCLE_XY[0] & 0xFF), ((pPacket->CIRCLE_XY[0] & 0xFF00) >> 8));                      //spi.write 0xF6   x0    # Center X0 
			DP_Write(0xF7, 2, (pPacket->CIRCLE_XY[1] & 0xFF), ((pPacket->CIRCLE_XY[1] & 0xFF00) >> 8));                      //spi.write 0xF7   y0    # Center Y0 
			DP_Write(0xF8, 2, (pPacket->CIRCLE_Y1 & 0xFF), ((pPacket->CIRCLE_Y1 & 0xFF00) >> 8));                 			 //spi.write 0xF8   y1    # Y1

			DP_Write(0xE0, 2, 0x01, 0x00);     
			DP_Write(0xE1, 2, 0x38, 0x00);   

			DP_Write(0x90, 2, 0x00, 0x00);   	//spi.write 0x90 0x0000

	   	}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_CIRCLE8_PTN_PACKET)
	{ 
		GlobalSetting1.DPM7K_Init_Flag = 1;
		unsigned char type,w0,w1;
		lpOC_CIRCLE8_PACKET pPacket = (lpOC_CIRCLE8_PACKET)pBuff;
		int circle_color[15];
		unsigned char i;

		if(ModeInfo.gm_BIT_DEPTH == 8)
		{			
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_2;
			}
		}
		else if(ModeInfo.gm_BIT_DEPTH == 9)
		{	
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i] << BIT_SHIFT_1;
			}
		}
		else
		{
			for(i = 0; i < (sizeof(circle_color)/sizeof(int)); i++)
			{
				circle_color[i] = pPacket->CIRCLE_COLOR[i];
			}
		}

		if(strcmp(pPacket->FunName, "image.circle8") == 0)
	    {  
			//pnc code :  image.circle8 255 0 0        0 255 0        0 0 255        255 255 0      0 255 255      200 300   400 500     4 3         h     3 2         1500  v     20
			//            image.circle8 [r0] [g0] [b0] [r1] [g1] [b1] [r2] [g2] [b2] [r3] [g3] [b3] [r4] [g4] [b4] [x0] [y0] [rx0] [ry0] [w00] [w01] [h/v] [w10] [w11] [by1] [h/v] [by0]
			
	        printf("image.circle8_rgb0~4 : ");
			/*for(k=0; k<15; k++) // 0x20 ~ 0x2F
			{
				printf("%d, ",pPacket->CIRCLE_COLOR[k]); 
			}
			printf("\r\n");*/		
			//DP_Write(0xED, 2, ModeInfo.gm_HSize_lbyte, ModeInfo.gm_HSize_hbyte);	//spi.write 0xED   width	 HACT 
			//DP_Write(0xEE, 2, ModeInfo.gm_VSize_lbyte, ModeInfo.gm_VSize_hbyte);	//spi.write 0xEE   height	 VACT 

			DP_Write(0xE2, 2, (circle_color[2] >> 2), (((circle_color[1] << 6) & 0xFF00) >> 8));				//spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )					
			DP_Write(0xE3, 2, (circle_color[0] >> 2), 0x00); 													//spi.write 0xE3   (r0>>2));			
			DP_Write(0xD0, 2, ((circle_color[2] & 0x03) << 4), (((circle_color[0] & 0x03) << 4) | (circle_color[1] & 0x03))); 		//spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) );

			DP_Write(0xDB, 2, ((circle_color[5] << 2)	& 0xFF), (((circle_color[5] << 2) & 0xFF00) >> 8));	 //spi.write 0xDB	b1 << 2 		
			DP_Write(0xDC, 2, ((circle_color[4] << 2)	& 0xFF), (((circle_color[4] << 2) & 0xFF00) >> 8));	 //Spi.write 0xDC	g1<<2
			DP_Write(0xDD, 2, ((circle_color[3] << 2)	& 0xFF), (((circle_color[3] << 2) & 0xFF00) >> 8));	 //spi.write 0xDD	r1 <<2

			DP_Write(0xFA, 2, (circle_color[8] >> 2), (((circle_color[7]<<6) & 0xFF00) >> 8));		//spi.write 0xFA	 ((g2 << 6) & 0xFF00) | (b2 >> 2)
			DP_Write(0xFB, 2, (circle_color[6] >> 2), 0x00); 									//spi.write 0xFB	 (r2 >> 2)
			DP_Write(0xD2, 2, ((circle_color[8] & 0x03) << 4), (((circle_color[6] & 0x03) << 4) | (circle_color[7] & 0x03))); 		//spi.write 0xD2	 ((r2 & 0x3) << 12) | ((g2 & 0x3) << 8) | ((b2 & 0x3) << 4)

			DP_Write(0xFC, 2, (circle_color[11] >> 2), (((circle_color[10]<<6) & 0xFF00) >> 8));		//spi.write 0xFC	 ((g3 << 6) & 0xFF00) | (b3 >> 2)
			DP_Write(0xFD, 2, (circle_color[9] >> 2), 0x00);											//spi.write 0xFD	 (r3 >> 2)
			DP_Write(0xD3, 2, ((circle_color[11] & 0x03) << 4), (((circle_color[9] & 0x03) << 4) | (circle_color[10] & 0x03)));    //spi.write 0xD3	 (r3 & 0x3) << 12) | ((g3 & 0x3) << 8) | ((b3 & 0x3) << 4)

			DP_Write(0xD8, 2, ((circle_color[14] << 2)  & 0xFF), (((circle_color[14] << 2) & 0xFF00) >> 8));    //spi.write 0xD8   b4 << 2
			DP_Write(0xD9, 2, ((circle_color[13] << 2)  & 0xFF), (((circle_color[13] << 2) & 0xFF00) >> 8));    //spi.write 0xD9   g4 << 2
			DP_Write(0xDA, 2, ((circle_color[12] << 2)  & 0xFF), (((circle_color[12] << 2) & 0xFF00) >> 8));    //spi.write 0xDA   r4 << 2

			DP_Write(0xF4, 2, (pPacket->CIRCLE_XY[2] & 0xFF), ((pPacket->CIRCLE_XY[2] & 0xFF00) >> 8)); 					 //spi.write 0xF4	rx0   # radius X0 
			DP_Write(0xF5, 2, (pPacket->CIRCLE_XY[3] & 0xFF), ((pPacket->CIRCLE_XY[3] & 0xFF00) >> 8)); 					 //spi.write 0xF5	ry0   # radius Y0	
			DP_Write(0xF6, 2, (pPacket->CIRCLE_XY[0] & 0xFF), ((pPacket->CIRCLE_XY[0] & 0xFF00) >> 8)); 					 //spi.write 0xF6	x0	  # Center X0 
			DP_Write(0xF7, 2, (pPacket->CIRCLE_XY[1] & 0xFF), ((pPacket->CIRCLE_XY[1] & 0xFF00) >> 8)); 					 //spi.write 0xF7	y0	  # Center Y0 

			DP_Write(0xF8, 2, (pPacket->CIRCLE_Y[1] & 0xFF), ((pPacket->CIRCLE_Y[1] & 0xFF00) >> 8));				 //spi.write 0xF8   by1# Y1 box
			DP_Write(0xEF, 2, (pPacket->CIRCLE_Y[0] & 0xFF), ((pPacket->CIRCLE_Y[0] & 0xFF00) >> 8));				 //spi.write 0xEF   by0# Y0 box

			//spi.write 0x31 0x00 0x38 0x00 0x00 0xXX 0xXX 0xXX # w00 w01 h/v w10 w11 h/v 
			//Spi.write 0x30 0x01

			//CIRCLE_HV[2] "h" 1 ,  "v"  0 
			if(pPacket->CIRCLE_HV[0] == 0 && pPacket->CIRCLE_HV[1] == 0)		type = 0x03;
			else if(pPacket->CIRCLE_HV[0] == 1 && pPacket->CIRCLE_HV[1] == 0)	type = 0x02;
			else if(pPacket->CIRCLE_HV[0] == 0 && pPacket->CIRCLE_HV[1] == 1)	type = 0x01;
			else																type = 0x00;

			w0 = pPacket->CIRCLE_W[0]+ (16*pPacket->CIRCLE_W[1]);
			w1 = pPacket->CIRCLE_W[2]+ (16*pPacket->CIRCLE_W[3]);
				
			DP_Write(0x31, 7, 0x00, 0x38, 0x00, 0x00, type, w0, w1);	

			DP_Write(0xE0, 2, 0x01, 0x00);	   
			DP_Write(0xE1, 2, 0x37, 0x00);	 

			DP_Write(0x90, 2, 0x00, 0x00);		//spi.write 0x90 0x0000

#if 0			
	        printf("image.circle6_x0y0rx0ry0 : ");
			for(k=0; k<4; k++)
			{
				printf("(CIRCLE_XY)%d",pPacket->CIRCLE_XY[k]); 
			}
			printf("\r\n");

			printf("image.circle6_w00~11 : ");
			for(k=0; k<4; k++)
			{
				printf("(CIRCLE_W)%d",pPacket->CIRCLE_W[k]); 
			}
			printf("\r\n");	
			printf("image.circle6 : (CIRCLE_HV)%d %d\r\n",pPacket->CIRCLE_HV[0],pPacket->CIRCLE_HV[1]); 
			printf("image.circle6 : (CIRCLE_Y1)%d\r\n",pPacket->CIRCLE_Y1); 
#endif
	   	}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_IMAGE_FFR_PACKET) // not X4022 Function, not be applied 8bit << 2
	{ 
		GlobalSetting1.DPM7K_Init_Flag = 1;
		lp_OC_IMAGE_FFR_PACKET_ pPacket = (lp_OC_IMAGE_FFR_PACKET_)pBuff;

		int box_color_r, box_color_g, box_color_b;
		int bg_color_r, bg_color_g, bg_color_b;

		if(ModeInfo.gm_BIT_DEPTH == 8)
		{			
			box_color_r = pPacket->BOX_COLOR[0] << BIT_SHIFT_2;
			box_color_g = pPacket->BOX_COLOR[1] << BIT_SHIFT_2;
			box_color_b = pPacket->BOX_COLOR[2] << BIT_SHIFT_2;

			bg_color_r = pPacket->BG_COLOR[0] << BIT_SHIFT_2;
			bg_color_g = pPacket->BG_COLOR[1] << BIT_SHIFT_2;
			bg_color_b = pPacket->BG_COLOR[2] << BIT_SHIFT_2;
		}
		else if(ModeInfo.gm_BIT_DEPTH == 9)
		{	
			box_color_r = pPacket->BOX_COLOR[0] << BIT_SHIFT_1;
			box_color_g = pPacket->BOX_COLOR[1] << BIT_SHIFT_1;
			box_color_b = pPacket->BOX_COLOR[2] << BIT_SHIFT_1;

			bg_color_r = pPacket->BG_COLOR[0] << BIT_SHIFT_1;
			bg_color_g = pPacket->BG_COLOR[1] << BIT_SHIFT_1;
			bg_color_b = pPacket->BG_COLOR[2] << BIT_SHIFT_1;
		}
		else
		{
			box_color_r = pPacket->BOX_COLOR[0];
			box_color_g = pPacket->BOX_COLOR[1];
			box_color_b = pPacket->BOX_COLOR[2];

			bg_color_r = pPacket->BG_COLOR[0];
			bg_color_g = pPacket->BG_COLOR[1];
			bg_color_b = pPacket->BG_COLOR[2];
		}

		printf("pPacket->FunName = %s \r\n", pPacket->FunName);

		if(strcmp(pPacket->FunName, "image.ffr") == 0)
	    {  
			DP_Write(0xD8, 2, ((box_color_b << 2) & 0xFF), (((box_color_b << 2) & 0xFF00) >> 8));		//spi.write 0xD8 b0 << 2				
			DP_Write(0xD9, 2, ((box_color_g << 2) & 0xFF), (((box_color_g << 2) & 0xFF00) >> 8));		//spi.write 0xD9 g0 << 2			
			DP_Write(0xDA, 2, ((box_color_r << 2) & 0xFF), (((box_color_r << 2) & 0xFF00) >> 8));		//spi.write 0xDA r0 << 2
			
			DP_Write(0xE2, 2, (bg_color_b >> 2), (((bg_color_g << 6) & 0xFF00) >> 8));		//spi.write 0xE2 ((g1<<6) & 0xFF00 | (b1>>2))
			DP_Write(0xE3, 2, (bg_color_r >> 2), 0x00);		//spi.write 0xE3 (r1>>2);	
			DP_Write(0xD0, 2, ((bg_color_b & 0x03) << 4), (((bg_color_r & 0x03) << 4) | (bg_color_g & 0x03)));		//spi.write 0xD0 ((r1&0x3)<<12) | ((g1&0x3)<<8) | ((b1&0x3)<<4)
			
			DP_Write(0xF2, 2, 0x00, 0x00);		//spi.write 0xF2 0
			DP_Write(0xF3, 2, 0x00, 0x00);		//spi.write 0xF3 0
			
			DP_Write(0xF4, 2, (ModeInfo.gm_HSize_lbyte), (ModeInfo.gm_HSize_hbyte));	//spi.write 0xF4 width #Horizontal resolution
			DP_Write(0xF5, 2, (ModeInfo.gm_VSize_lbyte), (ModeInfo.gm_VSize_hbyte));	//spi.write 0xF5 height #Vertical resolution
			
			DP_Write(0xF6, 2, 0x00, 0x00);		//spi.write 0xF6 0
			
			DP_Write(0xD7, 2, (pPacket->BOX_SIZE[0] & 0xFF), ((pPacket->BOX_SIZE[0] & 0xFF00) >> 8));		//spi.write 0xD7 bw #box width
			DP_Write(0xF7, 2, (pPacket->BOX_SIZE[1] & 0xFF), ((pPacket->BOX_SIZE[1] & 0xFF00) >> 8));		//spi.write 0xF7 bh #box height
			
			DP_Write(0xF8, 2, ((pPacket->BOX_SIZE[0] * 3) & 0xFF), (((pPacket->BOX_SIZE[0] * 3) & 0xFF00) >> 8));		//spi.write 0xF8 3xbw #box width x 3
			DP_Write(0xF9, 2, ((pPacket->BOX_SIZE[1] * 2) & 0xFF), (((pPacket->BOX_SIZE[1] * 2) & 0xFF00) >> 8));		//spi.write 0xF9 2xbh #box height x 2
			
			DP_Write(0xFA, 2, 0x02, 0x00);		//spi.write 0xFA 2
			DP_Write(0xFB, 2, (pPacket->MOVING_DISTANCE & 0xFF), ((pPacket->MOVING_DISTANCE & 0xFF00) >> 8));		//spi.write 0xFB step #moving distance
			DP_Write(0xEF, 2, (pPacket->FRAME_INTERVAL & 0xFF), ((pPacket->FRAME_INTERVAL & 0xFF00) >> 8));		//spi.write 0xEF frame #frame interval
			
			DP_Write(0xE0, 2, 0x01, 0x00);		//spi.write 0xE0 0x0001 
			DP_Write(0xE1, 2, 0x58, 0x00);		//spi.write 0xE1 0x0058
			
			DP_Write(0x90, 2, 0x00, 0x00);		//spi.write 0x90 0x0000
	   	}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_STRIPE_BOX_PTN_PACKET)
	{ 
		unsigned char type;
		unsigned char solid_pattern = 0;
		unsigned int box_rgb[3];
		unsigned int bg_rgb[3];
		unsigned int first_color[3];
		unsigned int second_color[3];
		unsigned int x[2];
		unsigned int y[2];
		
		GlobalSetting1.DPM7K_Init_Flag = 1;
		lpOC_STRIPE_BOX_PACKET pPacket = (lpOC_STRIPE_BOX_PACKET)pBuff;

		printf("pPacket->FunName = %s \r\n", pPacket->FunName);

		if(strcmp(pPacket->FunName, "image.stripe.box") == 0)
	    {
			if(pPacket->BOX_RGB[0] >= 0 && pPacket->BOX_RGB[0] <= 255 ||
				pPacket->BOX_RGB[1] >= 0 && pPacket->BOX_RGB[1] <= 255 ||
				pPacket->BOX_RGB[2] >= 0 && pPacket->BOX_RGB[2] <= 255)		
			{
				box_rgb[0] = pPacket->BOX_RGB[0] << BIT_SHIFT_2; 
				box_rgb[1] = pPacket->BOX_RGB[1] << BIT_SHIFT_2; 
				box_rgb[2] = pPacket->BOX_RGB[2] << BIT_SHIFT_2; 

				bg_rgb[0] = pPacket->BG_RGB[0] << BIT_SHIFT_2; 
				bg_rgb[1] = pPacket->BG_RGB[1] << BIT_SHIFT_2; 
				bg_rgb[2] = pPacket->BG_RGB[2] << BIT_SHIFT_2; 
		
				DP_Write(0xE2, 2, (box_rgb[2] >> 2), (((box_rgb[1] << 6) & 0xFF00) >> 8));   		//spi.write 0xE2	 ((box_g<<6) & 0xFF00 | (box_b>>2) )                   
				DP_Write(0xE3, 2, (box_rgb[0] >> 2), 0x00);                                            		//spi.write 0xE3	 (box_r>>2));            
				DP_Write(0xD0, 2, ((box_rgb[2] & 0x03) << 4), (((box_rgb[0] & 0x03) << 4) | (box_rgb[1] & 0x03)));   //spi.write 0xD0	 ((box_r&0x3)<<12) | ((box_g&0x3)<<8) | ((box_b&0x3)<<4) );

				DP_Write(0xFA, 2, (box_rgb[2] >> 2), (((box_rgb[1] << 6) & 0xFF00) >> 8));   		//spi.write 0xFA	 ((box_g << 6) & 0xFF00) | (box_b >> 2)		
				DP_Write(0xFB, 2, (box_rgb[0] >> 2), 0x00);								  					//spi.write 0xFB	 (box_r >> 2)
				DP_Write(0xD2, 2, ((box_rgb[2] & 0x03) << 4), (((box_rgb[0] & 0x03) << 4) | (box_rgb[1] & 0x03)));  //spi.write 0xD2	 ((box_r & 0x3) << 12) | ((box_g & 0x3) << 8) | ((box_b & 0x3) << 4)

				DP_Write(0xFC, 2, (bg_rgb[2] >> 2), (((bg_rgb[1]<<6) & 0xFF00) >> 8));	         //spi.write 0xFC	 	 ((bg_g << 6) & 0xFF00) | (bg_b >> 2)
				DP_Write(0xFD, 2, (bg_rgb[0] >> 2), 0x00);									  				//spi.write 0xFD	 (bg_ r >> 2)	
				DP_Write(0xD3, 2, ((bg_rgb[2] & 0x03) << 4), (((bg_rgb[0] & 0x03) << 4) | (bg_rgb[1] & 0x03)));  //spi.write 0xD3	 ((bg_r & 0x3) << 12) | ((bg_g & 0x3) << 8) | ((bg_b & 0x3) << 4)		
				
				DP_Write(0xF6, 2, (pPacket->POS_BOX_LEFT_TOP[0] & 0xFF), ((pPacket->POS_BOX_LEFT_TOP[0] & 0xFF00) >> 8)); 				 //spi.write 0xF6 box_x1 //# BOX1 start_x: 200
				DP_Write(0xF7, 2, (pPacket->POS_BOX_LEFT_TOP[1] & 0xFF), ((pPacket->POS_BOX_LEFT_TOP[1] & 0xFF00) >> 8)); 				 //spi.write 0xF7 box_y1 //# BOX1 end_x: 1
				DP_Write(0xF8, 2, (pPacket->POS_BOX_RIGHT_BOT[0] & 0xFF), ((pPacket->POS_BOX_RIGHT_BOT[0] & 0xFF00) >> 8)); 				 //spi.write 0xF8 box_x2 //# BOX1 start_y : 880
				DP_Write(0xF9, 2, (pPacket->POS_BOX_RIGHT_BOT[1] & 0xFF), ((pPacket->POS_BOX_RIGHT_BOT[1] & 0xFF00) >> 8)); 				 //spi.write 0xF9 box_y2 //# BOX1 end_y : 200

				DP_Write(0xE7, 2, 0x01, 0x00);	//spi.write 0xE7	 0x0001 # 0x0001  when hh / 0x0000 when vv		
				DP_Write(0xE0, 2, 0x01, 0x00); 
				DP_Write(0xE1, 2, 0x53, 0x00);	//spi.write 0xE1 0x0053 
				DP_Write(0x90, 2, 0x00, 0x00);	//spi.write 0x90 0x0000

				solid_pattern = 1;
			}
			else if(pPacket->BOX_RGB[0] >= 1000 && pPacket->BOX_RGB[0] <= 1255 ||
					pPacket->BOX_RGB[1] >= 1000 && pPacket->BOX_RGB[1] <= 1255 ||
					pPacket->BOX_RGB[2] >= 1000 && pPacket->BOX_RGB[2] <= 1255)
			{
				//Vertical Stripe Box
				DP_Write(0x31, 7, 0x00, 0x38, 0x01, 0x00, 0, pPacket->BG_RGB[0], pPacket->BG_RGB[1]);

				//odd
				first_color[0] = (((pPacket->BOX_RGB[0] % 1000) & 0xFF) << BIT_SHIFT_2); 
				first_color[1] = (((pPacket->BOX_RGB[1] % 1000) & 0xFF) << BIT_SHIFT_2); 
				first_color[2] = (((pPacket->BOX_RGB[2] % 1000) & 0xFF) << BIT_SHIFT_2); 
			}
			else if(pPacket->BOX_RGB[0] >= 2000 && pPacket->BOX_RGB[0] <= 2255 ||
					pPacket->BOX_RGB[1] >= 2000 && pPacket->BOX_RGB[1] <= 2255 ||
					pPacket->BOX_RGB[2] >= 2000 && pPacket->BOX_RGB[2] <= 2255)
			{
				//Horizontal Stripe Box
				DP_Write(0x31, 7, 0x00, 0x38, 0x01, 0x00, 1, pPacket->BG_RGB[0], pPacket->BG_RGB[1]);

				//odd
				first_color[0] = (((pPacket->BOX_RGB[0] % 2000) & 0xFF) << BIT_SHIFT_2); 
				first_color[1] = (((pPacket->BOX_RGB[1] % 2000) & 0xFF) << BIT_SHIFT_2); 
				first_color[2] = (((pPacket->BOX_RGB[2] % 2000) & 0xFF) << BIT_SHIFT_2); 
			}
		
			if(!solid_pattern)
			{
				//even Black Fixed
				second_color[0] = 0; 
				second_color[1] = 0;
				second_color[2] = 0;

				//Background Black Fixed
				bg_rgb[0] = 0;
				bg_rgb[1] = 0;
				bg_rgb[2] = 0;

				//Position
				x[0] = pPacket->POS_BOX_LEFT_TOP[0];
				y[0] = pPacket->POS_BOX_RIGHT_BOT[0];

				x[1] = pPacket->POS_BOX_LEFT_TOP[1];
				y[1] = pPacket->POS_BOX_RIGHT_BOT[1];
			
				DP_Write(0xE2, 2, (first_color[2] >> 2), (((first_color[1] << 6) & 0xFF00) >> 8));		// spi.write 0xE2   ((g0<<6) & 0xFF00 | (b0>>2) )
				DP_Write(0xE3, 2, (first_color[0] >> 2), 0x00);		// spi.write 0xE3   (r0>>2));	
				DP_Write(0xD0, 2, ((first_color[2] & 0x03) << 4), (((first_color[0] & 0x03) << 4) | (first_color[1] & 0x03)));		// spi.write 0xD0   ((r0&0x3)<<12) | ((g0&0x3)<<8) | ((b0&0x3)<<4) );

				DP_Write(0xF6, 2, (second_color[2] >> 2), (((second_color[1] << 6) & 0xFF00) >> 8));	// spi.write 0xF6   ((g1 << 6) & 0xFF00) | (b1 >> 2)
				DP_Write(0xF7, 2, (second_color[0] >> 2), 0x00);		// spi.write 0xF7   ( r1 >> 2)
				DP_Write(0xD1, 2, ((second_color[2] & 0x03) << 4), (((second_color[0] & 0x03) << 4) | (second_color[1] & 0x03)));	// spi.write 0xD1   ((r1 & 0x3) << 12) | ((g1 & 0x3) << 8) | ((b1 & 0x3) << 4)
		
				DP_Write(0xFA, 2, (bg_rgb[2] >> 2), (((bg_rgb[1] << 6) & 0xFF00) >> 8));	// spi.write 0xFA   ((bg_g << 6) & 0xFF00) | (bg_b >> 2)
				DP_Write(0xFB, 2, (bg_rgb[0] >> 2), 0x00);		// spi.write 0xFB   (bg_r >> 2)
				DP_Write(0xD2, 2, ((bg_rgb[2] & 0x03) << 4), (((bg_rgb[0] & 0x03) << 4) | (bg_rgb[1] & 0x03)));		// spi.write 0xD2   ((bg_r & 0x3) << 12) | ((bg_g & 0x3) << 8) | ((bg_b & 0x3) << 4)

				DP_Write(0xF2, 2, (x[0] & 0xFF), ((x[0] & 0xFF00) >> 8));		// spi.write 0xF2 0x00C8, # BOX1 start_x: 200
				DP_Write(0xF3, 2, (y[0] & 0xFF), ((y[0] & 0xFF00) >> 8));		// spi.write 0xF3 0x0001, # BOX1 end_x: 1
				DP_Write(0xF4, 2, (x[1] & 0xFF), ((x[1] & 0xFF00) >> 8)); 		// spi.write 0xF4 0x0370, # BOX1 start_y : 880
				DP_Write(0xF5, 2, (y[1] & 0xFF), ((y[1] & 0xFF00) >> 8)); 		// spi.write 0xF5 0x00C8, # BOX1 end_y : 200

				DP_Write(0xE1, 2, 0x4A, 0x00);	//spi.write 0xE1 0x004A, # Type49 (RGB)	
				
				DP_Write(0x90, 2, 0x00, 0x00);	//spi.write 0x90 0x0000
			}
	   	}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_BOXES_PTN_PACKET)
	{ 
		GlobalSetting1.DPM7K_Init_Flag = 1;
		lp_OC_IMAGE_BOXES_PACKET_ pPacket = (lp_OC_IMAGE_BOXES_PACKET_)pBuff;

		int box1_color_r, box1_color_g, box1_color_b;
		int boxes_color_r, boxes_color_g, boxes_color_b;
		int bg0_color_r, bg0_color_g, bg0_color_b;
		int bg1_color_r, bg1_color_g, bg1_color_b;

		if(ModeInfo.gm_BIT_DEPTH == 8)
		{			
			box1_color_r = pPacket->BOX1_COLOR[0] << BIT_SHIFT_2;
			box1_color_g = pPacket->BOX1_COLOR[1] << BIT_SHIFT_2;
			box1_color_b = pPacket->BOX1_COLOR[2] << BIT_SHIFT_2;

			boxes_color_r = pPacket->BOXES_COLOR[0] << BIT_SHIFT_2;
			boxes_color_g = pPacket->BOXES_COLOR[1] << BIT_SHIFT_2;
			boxes_color_b = pPacket->BOXES_COLOR[2] << BIT_SHIFT_2;

			bg0_color_r = pPacket->BG0_COLOR[0] << BIT_SHIFT_2;
			bg0_color_g = pPacket->BG0_COLOR[1] << BIT_SHIFT_2;
			bg0_color_b = pPacket->BG0_COLOR[2] << BIT_SHIFT_2;

			bg1_color_r = pPacket->BG1_COLOR[0] << BIT_SHIFT_2;
			bg1_color_g = pPacket->BG1_COLOR[1] << BIT_SHIFT_2;
			bg1_color_b = pPacket->BG1_COLOR[2] << BIT_SHIFT_2;
		}
		else if(ModeInfo.gm_BIT_DEPTH == 9)
		{	
			box1_color_r = pPacket->BOX1_COLOR[0] << BIT_SHIFT_1;
			box1_color_g = pPacket->BOX1_COLOR[1] << BIT_SHIFT_1;
			box1_color_b = pPacket->BOX1_COLOR[2] << BIT_SHIFT_1;

			boxes_color_r = pPacket->BOXES_COLOR[0] << BIT_SHIFT_1;
			boxes_color_g = pPacket->BOXES_COLOR[1] << BIT_SHIFT_1;
			boxes_color_b = pPacket->BOXES_COLOR[2] << BIT_SHIFT_1;

			bg0_color_r = pPacket->BG0_COLOR[0] << BIT_SHIFT_1;
			bg0_color_g = pPacket->BG0_COLOR[1] << BIT_SHIFT_1;
			bg0_color_b = pPacket->BG0_COLOR[2] << BIT_SHIFT_1;

			bg1_color_r = pPacket->BG1_COLOR[0] << BIT_SHIFT_1;
			bg1_color_g = pPacket->BG1_COLOR[1] << BIT_SHIFT_1;
			bg1_color_b = pPacket->BG1_COLOR[2] << BIT_SHIFT_1;
		}
		else
		{
			box1_color_r = pPacket->BOX1_COLOR[0];
			box1_color_g = pPacket->BOX1_COLOR[1];
			box1_color_b = pPacket->BOX1_COLOR[2];

			boxes_color_r = pPacket->BOXES_COLOR[0];
			boxes_color_g = pPacket->BOXES_COLOR[1];
			boxes_color_b = pPacket->BOXES_COLOR[2];

			bg0_color_r = pPacket->BG0_COLOR[0];
			bg0_color_g = pPacket->BG0_COLOR[1];
			bg0_color_b = pPacket->BG0_COLOR[2];

			bg1_color_r = pPacket->BG1_COLOR[0];
			bg1_color_g = pPacket->BG1_COLOR[1];
			bg1_color_b = pPacket->BG1_COLOR[2];
		}

		printf("pPacket->FunName = %s \r\n", pPacket->FunName);

		if(strcmp(pPacket->FunName, "image.boxes") == 0)
	    {
			// image.boxes [bg0_r] [bg0_g] [bg0_b] [bg1_r] [bg1_g] [bg1_b] [box1_r] [box1_g] [box1_b]
			//             [boxes_r] [boxes_g] [boxes_b] [box1_x1] [box1_x2] [box1_y1] [box1_y2]
			//             [x1] [x2] [y1] [y2] [y3] [y4] [y5]
			DP_Write(0xE2, 2, ((bg0_color_b >> 2) & 0xFF), (((bg0_color_g << 6) & 0xFF00) >> 8));            //spi.write 0xE2 ((g0<<6) & 0xFF00 | (b0>>2))
			DP_Write(0xE3, 2, ((bg0_color_r >> 2) & 0xFF), 0x00);                                                      //spi.write 0xE3 (r0>>2)
			DP_Write(0xD0, 2, ((bg0_color_b & 0x03) << 4), (((bg0_color_r & 0x03) << 4) | (bg0_color_g & 0x03))); //spi.write 0xD0

			DP_Write(0xF6, 2, ((bg1_color_b >> 2) & 0xFF), (((bg1_color_g << 6) & 0xFF00) >> 8));            //spi.write 0xF6 ((g1<<6) & 0xFF00 | (b1>>2))
			DP_Write(0xF7, 2, ((bg1_color_r >> 2) & 0xFF), 0x00);                                                      //spi.write 0xF7 (r1>>2)
			DP_Write(0xD1, 2, ((bg1_color_b & 0x03) << 4), (((bg1_color_r & 0x03) << 4) | (bg1_color_g & 0x03))); //spi.write 0xD1

			DP_Write(0xDB, 2, ((box1_color_b << 2) & 0xFF), (((box1_color_b << 2) & 0xFF00) >> 8));          //spi.write 0xDB box1_b << 2
			DP_Write(0xDC, 2, ((box1_color_g << 2) & 0xFF), (((box1_color_g << 2) & 0xFF00) >> 8));          //spi.write 0xDC box1_g << 2
			DP_Write(0xDD, 2, ((box1_color_r << 2) & 0xFF), (((box1_color_r << 2) & 0xFF00) >> 8));          //spi.write 0xDD box1_r << 2

			DP_Write(0xD8, 2, ((boxes_color_b << 2) & 0xFF), (((boxes_color_b << 2) & 0xFF00) >> 8));        //spi.write 0xD8 boxes_b << 2
			DP_Write(0xD9, 2, ((boxes_color_g << 2) & 0xFF), (((boxes_color_g << 2) & 0xFF00) >> 8));        //spi.write 0xD9 boxes_g << 2
			DP_Write(0xDA, 2, ((boxes_color_r << 2) & 0xFF), (((boxes_color_r << 2) & 0xFF00) >> 8));        //spi.write 0xDA boxes_r << 2

			DP_Write(0xFC, 2, ((boxes_color_b >> 2) & 0xFF), (((boxes_color_g << 6) & 0xFF00) >> 8));        //spi.write 0xFC ((boxes_g<<6) & 0xFF00 | (boxes_b>>2))
			DP_Write(0xFD, 2, ((boxes_color_r >> 2) & 0xFF), 0x00);                                                    //spi.write 0xFD (boxes_r>>2)
			DP_Write(0xD3, 2, ((boxes_color_b & 0x03) << 4), (((boxes_color_r & 0x03) << 4) | (boxes_color_g & 0x03))); //spi.write 0xD3

			DP_Write(0xFA, 2, ((boxes_color_b >> 2) & 0xFF), (((boxes_color_g << 6) & 0xFF00) >> 8));        //spi.write 0xFA ((boxes_g<<6) & 0xFF00 | (boxes_b>>2))
			DP_Write(0xFB, 2, ((boxes_color_r >> 2) & 0xFF), 0x00);                                                    //spi.write 0xFB (boxes_r>>2)
			DP_Write(0xD2, 2, ((boxes_color_b & 0x03) << 4), (((boxes_color_r & 0x03) << 4) | (boxes_color_g & 0x03))); //spi.write 0xD2

			DP_Write(0xF0, 2, (pPacket->BOX1_XY[0] & 0xFF), ((pPacket->BOX1_XY[0] & 0xFF00) >> 8));              //spi.write 0xF0 box1_x1
			DP_Write(0xF1, 2, (pPacket->BOX1_XY[2] & 0xFF), ((pPacket->BOX1_XY[2] & 0xFF00) >> 8));              //spi.write 0xF1 box1_y1
			DP_Write(0xFE, 2, (pPacket->BOX1_XY[1] & 0xFF), ((pPacket->BOX1_XY[1] & 0xFF00) >> 8));              //spi.write 0xFE box1_x2
			DP_Write(0xFF, 2, (pPacket->BOX1_XY[3] & 0xFF), ((pPacket->BOX1_XY[3] & 0xFF00) >> 8));              //spi.write 0xFF box1_y2

			DP_Write(0xE8, 2, 0x00, 0x00);                                                                       //spi.write 0xE8 0
			DP_Write(0xE9, 2, (pPacket->BOXES_Y[0] & 0xFF), ((pPacket->BOXES_Y[0] & 0xFF00) >> 8));              //spi.write 0xE9 y1
			DP_Write(0xEA, 2, (pPacket->BOXES_X[0] & 0xFF), ((pPacket->BOXES_X[0] & 0xFF00) >> 8));            	 //spi.write 0xEA x1
			DP_Write(0xEB, 2, (pPacket->BOXES_Y[1] & 0xFF), ((pPacket->BOXES_Y[1] & 0xFF00) >> 8));            	 //spi.write 0xEB y2
			DP_Write(0xE5, 2, (pPacket->BOXES_X[1] & 0xFF), ((pPacket->BOXES_X[1] & 0xFF00) >> 8));            	 //spi.write 0xE5 x2
			DP_Write(0xE6, 2, (pPacket->BOXES_Y[0] & 0xFF), ((pPacket->BOXES_Y[0] & 0xFF00) >> 8));            	 //spi.write 0xE6 y1
			DP_Write(0xF8, 2, (4095 & 0xFF), ((4095 & 0xFF00) >> 8));                                          	 //spi.write 0xF8 4095
			DP_Write(0xEF, 2, (pPacket->BOXES_Y[1] & 0xFF), ((pPacket->BOXES_Y[1] & 0xFF00) >> 8));            	 //spi.write 0xEF y2
			DP_Write(0xF2, 2, 0x00, 0x00);                                                                       //spi.write 0xF2 0
			DP_Write(0xF3, 2, (pPacket->BOXES_Y[2] & 0xFF), ((pPacket->BOXES_Y[2] & 0xFF00) >> 8));            	 //spi.write 0xF3 y3
			DP_Write(0xF4, 2, (pPacket->BOXES_X[0] & 0xFF), ((pPacket->BOXES_X[0] & 0xFF00) >> 8));            	 //spi.write 0xF4 x1
			DP_Write(0xF5, 2, (pPacket->BOXES_Y[3] & 0xFF), ((pPacket->BOXES_Y[3] & 0xFF00) >> 8));            	 //spi.write 0xF5 y4
			DP_Write(0xD4, 2, (pPacket->BOXES_X[1] & 0xFF), ((pPacket->BOXES_X[1] & 0xFF00) >> 8));            	 //spi.write 0xD4 x2
			DP_Write(0xD5, 2, (pPacket->BOXES_Y[2] & 0xFF), ((pPacket->BOXES_Y[2] & 0xFF00) >> 8));            	 //spi.write 0xD5 y3
			DP_Write(0xD6, 2, (4095 & 0xFF), ((4095 & 0xFF00) >> 8));                                          	 //spi.write 0xD6 4095
			DP_Write(0xD7, 2, (pPacket->BOXES_Y[3] & 0xFF), ((pPacket->BOXES_Y[3] & 0xFF00) >> 8));            	 //spi.write 0xD7 y4
			DP_Write(0xDF, 2, (pPacket->BOXES_Y[4] & 0xFF), ((pPacket->BOXES_Y[4] & 0xFF00) >> 8));            	 //spi.write 0xDF y5

			DP_Write(0xE0, 2, 0x01, 0x00);                                                                       //spi.write 0xE0 0x0001
			DP_Write(0xE1, 2, 0x4C, 0x00);                                                                       //spi.write 0xE1 0x004C
			DP_Write(0x90, 2, 0x00, 0x00);                                                                       //spi.write 0x90 0x0000
		}
		SendAckPack(1);
	}
	else if(pHeader->PacketType == E_VER_PACKET)
	{
		VersionSend();	
	}
}

void SendAckPack(char cFlag)
{
	BYTE  szBuff[sizeof(ACK_PACKE)];
	lpACK_PACKE pAckPacket = (lpACK_PACKE) szBuff;

	pAckPacket->PacketType = E_FW_ACK_PACKET;
	pAckPacket->Dataleng = sizeof(ACK_PACKE);
	pAckPacket->RtnFlag = cFlag;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff)); // ACK
}

void SendTempPack(char cFlag, float Temp)
{
	BYTE  szBuff[sizeof(TMEP_SEND_PACKET)];
	lpTEMP_SEND_PACKET pAckPacket = (lpTEMP_SEND_PACKET) szBuff;

	pAckPacket->PacketType = E_OC_TEMP_PACKET;
	pAckPacket->Dataleng = sizeof(TMEP_SEND_PACKET);
	pAckPacket->Fan_mode = cFlag;
	pAckPacket->Temp_val = Temp;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff)); // ACK
}


void SendRDPack(unsigned char *rd_buffer, unsigned char a_length)
{
	BYTE  szBuff[sizeof(RD_PACKE)];
	lpRD_PACKE pAckPacket = (lpRD_PACKE) szBuff;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_FW_RD_PACKET;
	pAckPacket->Dataleng = sizeof(RD_PACKE);
	memcpy(pAckPacket->Para1, rd_buffer, sizeof(pAckPacket->Para1));
	pAckPacket->ParaLength = a_length;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff)); // ACK
    //TCPIP_TCP_ArrayPut_Multi((uint8_t*)szBuff, sizeof(szBuff));
}

void SendRDPack32(unsigned int *rd_buffer, unsigned char a_length)
{
	BYTE  szBuff[sizeof(RD_PACKE32)];
	lpRD_PACKE32 pAckPacket = (lpRD_PACKE32) szBuff;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_FW_RD_PACKET32;
	pAckPacket->Dataleng = sizeof(char);
	memcpy(pAckPacket->Para1, rd_buffer, sizeof(pAckPacket->Para1));
	pAckPacket->ParaLength = a_length;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));  // ACK
}

void SendFloatPack(float *rd_buffer, unsigned char a_length)
{
	BYTE  szBuff[sizeof(FLOAT_PACKE)];
	lpFLOAT_PACKE pAckPacket = (lpFLOAT_PACKE) szBuff;
	WORD rtnVa;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_FW_FLOAT_PACKET;
	pAckPacket->Dataleng = sizeof(FLOAT_PACKE);
	memcpy(pAckPacket->Para1, rd_buffer, sizeof(float)*a_length);
	pAckPacket->ParaLength = a_length;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff)); // ACK
}

void SendCarrierReadPack(unsigned char *rd_buffer, unsigned char a_length)
{
	BYTE  szBuff[sizeof(POCB_PACKET)];
	lpPOCB_PACKET pAckPacket = (lpPOCB_PACKET) szBuff;
	WORD rtnVa;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_CARRIER_PACKET;
	pAckPacket->Dataleng = (char)sizeof(POCB_PACKET);
	memcpy(pAckPacket->Para1, rd_buffer, a_length);
	pAckPacket->ParaLength = a_length;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));  // ACK
}


/*void TCPIP_TCP_ArrayPut_Multi(unsigned char* data, unsigned short len)
{
	unsigned short nCnt = 0;
	unsigned short Total_len = 0;
	unsigned short ArrayCount = 0;
	unsigned short TxFreeSize, TxPutDataSize;

	{
		Total_len = len;
		if(Total_len > 1400) nCnt = 1400;
		else nCnt = Total_len;

		TxFreeSize = TCPIP_TCP_PutIsReady(appData.socket);
		if(TxFreeSize == 0)
		{
			TCPIP_TCP_Flush(appData.socket);
			TxFreeSize = TCPIP_TCP_PutIsReady(appData.socket);
		}
		TxPutDataSize = TCPIP_TCP_ArrayPut(appData.socket, &data[ArrayCount], nCnt);

		ArrayCount = ArrayCount + TxPutDataSize;
		Total_len = Total_len - TxPutDataSize;
		if(Total_len < 1) return;

		delay_m(200);

		TxFreeSize = TCPIP_TCP_PutIsReady(appData.socket);
		if(TxFreeSize == 0)
		{
			TCPIP_TCP_Flush(appData.socket);
			TxFreeSize = TCPIP_TCP_PutIsReady(appData.socket);
		}
		TCPIP_STACK_Task(sysObj.tcpip);

		while(1)
		{
			if(Total_len > 1400) nCnt = 1400;
			else  nCnt = Total_len;
			if(nCnt == 0) break;

			TxPutDataSize = TCPIP_TCP_ArrayPut(appData.socket, &data[ArrayCount], nCnt);
			delay_m(200);
			TxFreeSize = TCPIP_TCP_PutIsReady(appData.socket);
			//printf("TCPIP_TCP_ArrayPut %d !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! \r\n", TxPutDataSize);
			if(TxFreeSize == 0)
			{
				TCPIP_TCP_Flush(appData.socket);
				continue;
			}

			ArrayCount = ArrayCount + TxPutDataSize;
			Total_len = Total_len - TxPutDataSize;
			if(Total_len < 1) break;
			TCPIP_STACK_Task(sysObj.tcpip);
		}
	}
}*/

void TCPIP_TCP_ArrayPut_Multi(unsigned char* data, unsigned int len)
{
	unsigned int nCnt = 0;
	unsigned int Total_len = 0;
	unsigned int ArrayCount = 0;
	unsigned int TxFreeSize, TxPutDataSize;
	unsigned int TxBuff_Status;

	Total_len = len;
	while(1)
	{
		if(Total_len > 1400) nCnt = 1400;
		else  nCnt = Total_len;
		if(nCnt == 0) break;

		TxPutDataSize = TCPIP_TCP_ArrayPut(appData.socket, &data[ArrayCount], nCnt);
		//printf("TCPIP_TCP_PutIsReady %d \r\n", nCnt);
		//delay_m(5);

		ArrayCount = ArrayCount + TxPutDataSize;
		Total_len = Total_len - TxPutDataSize;

		if(Total_len < 1) break;
		SYS_TMR_Tasks(sysObj.sysTmr);
		DRV_MIIM_Tasks(sysObj.drvMiim);
		TCPIP_STACK_Task(sysObj.tcpip);
	}
}

void VersionSend(void)
{
    unsigned char appVersioin[4] = {26,12,30,0};		// eth change
	//unsigned char appVersioin[4] = {26,12,22,0};		// Add Pattern Circle8, Boxes
	//unsigned char appVersioin[4] = {26,12,7,0};		// Add case of the bit depth
	//unsigned char appVersioin[4] = {26,9,2,0};
	//unsigned char appVersioin[4] = {26,7,22,0};
	//unsigned char appVersioin[4] = {26,7,20,0};
	//unsigned char appVersioin[4] = {26,7,17,0};
	//unsigned char appVersioin[4] = {26,7,7,0};
	//unsigned char appVersioin[4] = {26,7,1,0};
	//unsigned char appVersioin[4] = {26,6,8,0};
	//unsigned char appVersioin[4] = {26,6,4,0};
	//unsigned char appVersioin[4] = {26,6,1,0};
	//unsigned char appVersioin[4] = {26,4,8,0};
	//unsigned char appVersioin[4] = {26,4,3,0};
    //unsigned char appVersioin[4] = {26,1,22,0};
    //unsigned char appVersioin[4] = {0, 4, 7, 19};

	unsigned char szVersion[20] = {"SLOT Board"};
	unsigned char szBuff[sizeof(VER_PACKET)];
	lpVER_PACKET pPacket = (lpVER_PACKET) szBuff;

	pPacket->PacketType = E_VER_PACKET;
    pPacket->Dataleng = sizeof(VER_PACKET);
	memcpy(pPacket->AppName, 	szVersion, sizeof(szVersion));
	memcpy(pPacket->Version, appVersioin, sizeof(appVersioin));

	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
    //TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));

    printf("VersionSend()(%d,%d,%d,%d) \r\n" ,appVersioin[0],appVersioin[1],appVersioin[2],appVersioin[3] );
}

void KeyEventSend(unsigned char nKey)
{
	char szFunName[20] = {"KEY_PRESS"};
	BYTE  szBuff[sizeof(FUN_PACKET)];
	lpFUN_PACKET pPack = (lpFUN_PACKET) szBuff;

	pPack->PacketType = E_FW_FUN_PACKET;
	pPack->Dataleng = sizeof(FUN_PACKET);
	memcpy(pPack->FunName, 	szFunName, sizeof(szFunName));
	pPack->Para1 = nKey;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));
	printf("KeyEventSend(%d) \r\n" ,nKey );
}

void sendD99XVIPack(void)
{
	WORD rtnVa;
	BYTE  szBuff[sizeof(D99X_VIPACKET)];
	lpD99X_VIPACKET pVIPacket = (lpD99X_VIPACKET) szBuff;

	//memset(szBuff, 0, sizeof(szBuff));

	pVIPacket->PacketType = E_VI_D99XVIPACKET;
	pVIPacket->Dataleng = sizeof(D99X_VIPACKET);
	pVIPacket->VBAT_V   = VI_Value[0]; 
	pVIPacket->VBAT_I   = VI_Value[1];
	pVIPacket->PP1VX_V  = VI_Value[2];
	pVIPacket->PP1VX_I  = VI_Value[3];
	pVIPacket->PP1V2_V  = VI_Value[4];	
	pVIPacket->PP1V2_I  = VI_Value[5];
	pVIPacket->PP1V24_V = VI_Value[6];	
	pVIPacket->PP1V24_I = VI_Value[7];	
	pVIPacket->VSSEL_V  = VI_Value[8]; 
	pVIPacket->VSSEL_I  = VI_Value[9];
	pVIPacket->AVDDH_V  = VI_Value[10];
	pVIPacket->AVDDH_I  = VI_Value[11];
	pVIPacket->VGL_V    = VI_Value[12];	
	pVIPacket->VGL_I    = VI_Value[13];
	pVIPacket->VDDEL_V  = VI_Value[14];	
	pVIPacket->NC       = VI_Value[15];	
	pVIPacket->VGLO_V   = VI_Value[16];	
	pVIPacket->VGLO_I   = VI_Value[17];	

	TCPIP_TCP_ArrayPut(appData.socket, szBuff, sizeof(szBuff)); // response 
}

void D99X_sendLimitVIPack(void)
{
	WORD rtnVa;
	BYTE  szBuff[sizeof(VI_LIMIT_D99X)];
	lpVI_LIMIT_D99X pVIPacket = (lpVI_LIMIT_D99X) szBuff;

	pVIPacket->PacketType = E_VI_LIMIT_D99X;
	pVIPacket->Dataleng = sizeof(VI_LIMIT_D99X);
	pVIPacket->VBAT_V   = VI_Value[0]; 
	pVIPacket->VBAT_I   = VI_Value[1];
	pVIPacket->PP1VX_V  = VI_Value[2];
	pVIPacket->PP1VX_I  = VI_Value[3];
	pVIPacket->PP1V2_V  = VI_Value[4];	
	pVIPacket->PP1V2_I  = VI_Value[5];
	pVIPacket->PP1V24_V = VI_Value[6];	
	pVIPacket->PP1V24_I = VI_Value[7];	
	pVIPacket->VSSEL_V  = VI_Value[8]; 
	pVIPacket->VSSEL_I  = VI_Value[9];
	pVIPacket->AVDDH_V  = VI_Value[10];
	pVIPacket->AVDDH_I  = VI_Value[11];
	pVIPacket->VGL_V    = VI_Value[12];	
	pVIPacket->VGL_I    = VI_Value[13];
	pVIPacket->VDDEL_V  = VI_Value[14];	
	pVIPacket->NC       = VI_Value[15];	
	pVIPacket->VGLO_V   = VI_Value[16];	
	pVIPacket->VGLO_I   = VI_Value[17];	

	pVIPacket->Over_High = gSetPower.h_err;
	pVIPacket->Over_Low  = gSetPower.l_err;

	TCPIP_TCP_ArrayPut(appData.socket, szBuff, sizeof(szBuff)); // response 
}

void sendX4022VIPack(void)
{
	WORD rtnVa;
	BYTE  szBuff[sizeof(X4022_VIPACKET)];
	lpX4022_VIPACKET pVIPacket = (lpX4022_VIPACKET) szBuff;

	//memset(szBuff, 0, sizeof(szBuff));

	pVIPacket->PacketType = E_VI_X4022VIPACKET;
	pVIPacket->Dataleng = sizeof(X4022_VIPACKET);
	pVIPacket->VBAT_V   = VI_Value[0]; 
	pVIPacket->VBAT_I   = VI_Value[1];
	pVIPacket->PP1VX_V  = VI_Value[2];
	pVIPacket->PP1VX_I  = VI_Value[3];
	pVIPacket->PP1V2_V  = VI_Value[4];	
	pVIPacket->PP1V2_I  = VI_Value[5];
	pVIPacket->PP1V24_V = VI_Value[6];	
	pVIPacket->PP1V24_I = VI_Value[7];	
	pVIPacket->VSSEL_V  = VI_Value[8]; 
	pVIPacket->VSSEL_I  = VI_Value[9];
	pVIPacket->VDDEL_V = VI_Value[10];  // AB_DISPLAY_VDDEL_I_MEAS_P 	// mCH = 5
	pVIPacket->VDDEL_I = VI_Value[11];  
	pVIPacket->AVDDH1_V = VI_Value[12]; // AB_DISPLAY_AVDDH1_I_MEAS_P	// mCH = 6
	pVIPacket->AVDDH1_I = VI_Value[13];    
	pVIPacket->AVDDH2_V = VI_Value[14]; // AB_DISPLAY_AVDDH2_I_MEAS_P	// mCH = 7
	pVIPacket->AVDDH2_I = VI_Value[15];       
	pVIPacket->VGL1_V = VI_Value[16];   // AB_DISPLAY_VGL1_I_MEAS_P	// mCH = 8
	pVIPacket->VGL1_I = VI_Value[17];  
	pVIPacket->VGL2_V = VI_Value[18];   // AB_DISPLAY_VGL2_I_MEAS_P	// mCH = 9
	pVIPacket->VGL2_I = VI_Value[19];  
	pVIPacket->VGL3_V = VI_Value[20];   // AB_DISPLAY_VGL3_I_MEAS_P	// mCH = 10
	pVIPacket->VGL3_I = VI_Value[21];     
	pVIPacket->VGH1_V = VI_Value[22];   // AB_DISPLAY_VGH1_I_MEAS_P	// mCH = 11
	pVIPacket->VGH1_I = VI_Value[23];
	pVIPacket->VGH2_V = VI_Value[24];   // AB_DISPLAY_VGH2_I_MEAS_P	// mCH = 12
	pVIPacket->VGH2_I = VI_Value[25]; 	
	TCPIP_TCP_ArrayPut(appData.socket, szBuff, sizeof(szBuff)); // response 
}


void sendSingeVIPack(void)
{
	WORD rtnVa;
	BYTE  szBuff[sizeof(SYNC_VI_PACKE)];
	lpSYNC_VI_PACKE pVIPacket = (lpSYNC_VI_PACKE) szBuff;

	memset(szBuff, 0, sizeof(szBuff));

	pVIPacket->PacketType = E_OC_VI_PACKET;
	pVIPacket->Dataleng = sizeof(SYNC_VI_PACKE);
	pVIPacket->Mode = (unsigned char)PocbSetting.gm_Sen_Mode;
	pVIPacket->Type =  (unsigned char)PocbSetting.gm_Sen_Type;
	pVIPacket->Volt     = Single_V_Val; 
	pVIPacket->Ampare   = Single_I_Val;

	//printf("Volt : %f, Ampare : %f\r\n", pVIPacket->Volt, pVIPacket->Ampare);
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff, sizeof(szBuff)); // response 
	//printf("sendSingeVIPack(%d) \r\n" ,E_OC_VI_PACKET);
}

void sendLimitAckPack(void)
{
	WORD rtnVa;
	BYTE  szBuff[sizeof(LIMIT_VI_PACKE)];
	lpLIMIT_VI_PACKE pVIPacket = (lpLIMIT_VI_PACKE) szBuff;

	memset(szBuff, 0, sizeof(szBuff));

	pVIPacket->PacketType = E_OC_LIMITPACKET;
	pVIPacket->Dataleng = sizeof(LIMIT_VI_PACKE);

	pVIPacket->State_High  = gSetPower.h_err; 
	pVIPacket->state_Low   = gSetPower.l_err;

	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff, sizeof(szBuff)); // response 
	printf("State_High : %d, state_Low : %d\r\n", pVIPacket->State_High, pVIPacket->state_Low);
}


void SendDPRDPack(unsigned char *rd_buffer, unsigned short a_length)
{
	BYTE  szBuff[sizeof(DP_RD_PACKE)];
	lpDPRD_PACKE pAckPacket = (lpDPRD_PACKE) szBuff;
	WORD rtnVa;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_DP_RD_PACKET;
	pAckPacket->Dataleng = 255;
	memcpy(pAckPacket->Para1, rd_buffer, sizeof(pAckPacket->Para1));
	pAckPacket->ParaLength = a_length;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));  // ACK
}

void SendOCRDPack(unsigned char *rd_buffer, unsigned short a_length)
{
	BYTE  szBuff[sizeof(OC_RD_PACKET)];
	lpOC_RD_PACKET pAckPacket = (lpOC_RD_PACKET) szBuff;
	WORD rtnVa;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_OC_RD_PACKET;
	pAckPacket->Dataleng = a_length;
	memcpy(pAckPacket->Para1, rd_buffer, sizeof(pAckPacket->Para1));
	pAckPacket->ParaLength = a_length;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
}

void SendDPAckPack(char cFlag)
{
	//TCPIP_TCP_OptionsSet(appData.socket, TCP_OPTION_NODELAY, (void*)true);

	WORD rtnVa;
	BYTE  szBuff[sizeof(ACK_PACKE)];
	lpACK_PACKE pAckPacket = (lpACK_PACKE) szBuff;

	pAckPacket->PacketType = E_DP_ACK_PACKET;
	pAckPacket->Dataleng = sizeof(ACK_PACKE);
	pAckPacket->RtnFlag = cFlag;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_Flush(appData.socket); 
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));  // ACK
}

void SendOCAckPack(char cFlag)
{
	WORD rtnVa;
	BYTE  szBuff[sizeof(OC_ACK_PACKET)];
	lpOC_ACK_PACKET pAckPacket = (lpOC_ACK_PACKET) szBuff;

	pAckPacket->PacketType = E_OC_ACK_PACKET;
	pAckPacket->Dataleng = sizeof(OC_ACK_PACKET);
	pAckPacket->RtnFlag = cFlag;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//printf("SendOCAckPack\r\n", SendOCAckPack);
}


void SendBCRLONGPACKE(unsigned char *rd_buffer, unsigned char a_length, unsigned char Result)
{
	BYTE  szBuff[sizeof(BCR_LONG_PACKE)];
	lpBCRLONGRD_PACKE pAckPacket = (lpBCRLONGRD_PACKE) szBuff;
	WORD rtnVa;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_BCRLONGRD_PACKET;
	pAckPacket->Dataleng = Result;
	memcpy(pAckPacket->Para1, rd_buffer, a_length);
	//memcpy(pAckPacket->Para2, &rd_buffer[a_length], sizeof(pAckPacket->Para2));
	pAckPacket->ParaLength = a_length;
	TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));  // ACK
}


void SendRDOTPPack(unsigned char *rd_buffer, unsigned short a_length, unsigned char result1, unsigned char result2)
{
	BYTE  szBuff[sizeof(RD_OTP_PACKE)];
	lpRD_OTP_PACKE pAckPacket = (lpRD_OTP_PACKE) szBuff;
	WORD rtnVa;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_OTP_RD_PACKET;
	pAckPacket->Dataleng = 0;
	memcpy(pAckPacket->Para1, rd_buffer, sizeof(pAckPacket->Para1));
	pAckPacket->ParaLength = a_length;
	pAckPacket->Result1 = result1;
	pAckPacket->Result2 = result2;

    TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));
	//TCPIP_TCP_ArrayPut_Multi(szBuff,  sizeof(szBuff));  // ACK
}


/*void GammaDataSend(unsigned char *rd_buffer, unsigned int a_length)
{

	BYTE  szBuff[sizeof(POCB_GAMMAPACKET)];
	lpPOCB_GAMMAPACKET pPacket = (lpPOCB_GAMMAPACKET) szBuff;
	WORD rtnVa;

	memset(szBuff, 0, sizeof(szBuff));
	pPacket->PacketType = E_POCB_GAMMAPACKET;
	pPacket->Dataleng = 1;
	pPacket->ParaLength = a_length;
	memcpy(pPacket->Para1, rd_buffer, a_length);
	TCPIP_TCP_ArrayPut_Multi(szBuff,  (a_length + 8)); // ACK
}*/

void SendFLASHLONGPACKE(unsigned char *qr_rBuffer, unsigned char *carr_rBuffer, unsigned char *uFlex_rBuffer, unsigned int a_length, unsigned char Result)
{
	BYTE  szBuff[sizeof(FLASH_RD_PACKE)];
	lpFLASH_RD_PACKE pAckPacket = (lpFLASH_RD_PACKE) szBuff;
	WORD rtnVa;
	unsigned char i;

	memset(szBuff, 0, sizeof(szBuff));
	pAckPacket->PacketType = E_FLASH_RE_PACKET;
	pAckPacket->Dataleng = Result;
	pAckPacket->Mode = 0;
	memcpy(pAckPacket->SN_D, qr_rBuffer, 200);
	memcpy(pAckPacket->CARR_D, carr_rBuffer, 40);
	memcpy(pAckPacket->UFLEX_D, uFlex_rBuffer, 40);
	pAckPacket->ParaLength = a_length;
    TCPIP_TCP_ArrayPut(appData.socket, (uint8_t*)szBuff , sizeof(szBuff));

	printf("f_DIC_EEPROM_READ\r\n");
	delay_m(100);
	for(i=0; i < 173; i++)
	{
		//QR_rData[i] = QR_Data_string[i];
		printf("%c", qr_rBuffer[i]);
	}
	printf("\r\n");
	printf("QR_Data_END\r\n");
	delay_m(100);
	for(i=0; i < 17; i++)
	{
		//Carr_rData[i] = CARR_Data_string[i];
		printf("%c", carr_rBuffer[i]);
	}
	printf("\r\n");
	printf("CARR_Data_END\r\n");
	delay_m(5);
	for(i=0; i < 23; i++)
	{
		//uFlex_rData[i] = UFLEX_Data_string[i];
		printf("%c", uFlex_rBuffer[i]);
	}
	printf("\r\n");
	printf("uFlex_rData_END\r\n");
	printf("\r\n");
	delay_m(5);
}



/* *****************************************************************************
 End of File
 */
