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
/* ******************************************************************************/

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "app.h"
#include "io_define.h"
#include "Delay_control.h"
#include "ExternalControl.h"
#include "SocketCommu.h"

#define C_Nop() asm("nop")

#define Vol1_8		0xCA
#define Vol2_8		0x82
#define Vol3_0		0x73
#define Vol3_3		0x5C
#define Vol3_6		0x47

#define MEAS_CNT			8 // 20
#define Meas_Average_NUM    4 // 10

float VI_Value[26];
float Single_V_Val;
float Single_I_Val;

#define Volt_offset		0.01612903225//0.0032258064516129 * 5
#define Current_offset	0.00645161290//0.0032258064516129 * 2

const char *Power_Index[] = {
	"VBAT_3V85-V",
	"VBAT_3V85-I",
	"PP1VX_DIG-V",
	"PP1VX_DIG-I",
	"PP1V2_IO-V",
	"PP1V2_IO-I",
	"PP1V24_DIG-V",
	"PP1V24_DIG-I",
	"VSSEL-V",
	"VSSEL-I",
	"AVDDH-V",
	"AVDDH-I",
	"VGL-V",
	"VGL-I",
	"VDDEL-V",
	"VDDEL-I",
	"VGLO-V"
	"VGLO-I"
};


//#define CS_PIN_FIXED_LOW

#if 1
unsigned short Adc_loop_CH1[30]; //140421 yun
unsigned short Adc_loop_CH2[30];
unsigned short Adc_loop_CH3[30];
unsigned short Adc_loop_CH4[30];
unsigned short Adc_loop_CH5[30];
unsigned short Adc_loop_CH6[30];
unsigned short Adc_loop_CH7[30];
unsigned short Adc_loop_CH8[30];

unsigned short CompData_CH1[30];
unsigned short CompData_CH2[30];
unsigned short CompData_CH3[30];
unsigned short CompData_CH4[30];
unsigned short CompData_CH5[30];
unsigned short CompData_CH6[30];
unsigned short CompData_CH7[30];
unsigned short CompData_CH8[30];

unsigned int mAdc_loop_CH1[30];
unsigned int mAdc_loop_CH2[30];
unsigned int mAdc_loop_CH3[30];
unsigned int mAdc_loop_CH4[30];
unsigned int mAdc_loop_CH5[30];
unsigned int mAdc_loop_CH6[30];
unsigned int mAdc_loop_CH7[30];
unsigned int mAdc_loop_CH8[30];

unsigned int mCompData_CH1[30];
unsigned int mCompData_CH2[30];
unsigned int mCompData_CH3[30];
unsigned int mCompData_CH4[30];
unsigned int mCompData_CH5[30];
unsigned int mCompData_CH6[30];
unsigned int mCompData_CH7[30];
unsigned int mCompData_CH8[30];
#endif

unsigned short Adc_loop_CHA_S[30];
unsigned short Adc_loop_CHA1[30];
unsigned short Adc_loop_CHA2[30];
unsigned short Adc_loop_CHA3[30];
unsigned short Adc_loop_CHA4[30];
unsigned short Adc_loop_CHA5[30];
unsigned short Adc_loop_CHA6[30];
unsigned short Adc_loop_CHA7[30];
unsigned short Adc_loop_CHA8[30];
unsigned short Adc_loop_CHA9[30];

unsigned short CompData_CHA_S[30];
unsigned short CompData_CHA1[30];
unsigned short CompData_CHA2[30];
unsigned short CompData_CHA3[30];
unsigned short CompData_CHA4[30];
unsigned short CompData_CHA5[30];
unsigned short CompData_CHA6[30];
unsigned short CompData_CHA7[30];
unsigned short CompData_CHA8[30];
unsigned short CompData_CHA9[30];

unsigned short Adc_loop_CHB_S[30];
unsigned short Adc_loop_CHB1[30];
unsigned short Adc_loop_CHB2[30];
unsigned short Adc_loop_CHB3[30];
unsigned short Adc_loop_CHB4[30];
unsigned short Adc_loop_CHB5[30];
unsigned short Adc_loop_CHB6[30];
unsigned short Adc_loop_CHB7[30];
unsigned short Adc_loop_CHB8[30];
unsigned short Adc_loop_CHB9[30];

unsigned short CompData_CHB_S[30];
unsigned short CompData_CHB1[30];
unsigned short CompData_CHB2[30];
unsigned short CompData_CHB3[30];
unsigned short CompData_CHB4[30];
unsigned short CompData_CHB5[30];
unsigned short CompData_CHB6[30];
unsigned short CompData_CHB7[30];
unsigned short CompData_CHB8[30];
unsigned short CompData_CHB9[30];


unsigned int mAdc_loop_Val[30]; // 23.04.18 PTY
unsigned int mCompData_Val[30];


unsigned short *CompData_CHA[] = {CompData_CHA1, CompData_CHA2, CompData_CHA3, CompData_CHA4, CompData_CHA5, CompData_CHA6, CompData_CHA7, CompData_CHA8, CompData_CHA9};
unsigned short *Adc_loop_CHA[] = {Adc_loop_CHA1, Adc_loop_CHA2, Adc_loop_CHA3, Adc_loop_CHA4, Adc_loop_CHA5, Adc_loop_CHA6, Adc_loop_CHA7, Adc_loop_CHA8, Adc_loop_CHA9};

unsigned short *CompData_CHB[] = {CompData_CHB1, CompData_CHB2, CompData_CHB3, CompData_CHB4, CompData_CHB5, CompData_CHB6, CompData_CHB7, CompData_CHB8, CompData_CHB9};
unsigned short *Adc_loop_CHB[] = {Adc_loop_CHB1, Adc_loop_CHB2, Adc_loop_CHB3, Adc_loop_CHB4, Adc_loop_CHB5, Adc_loop_CHB6, Adc_loop_CHB7, Adc_loop_CHB8, Adc_loop_CHB9};

unsigned char i2cbyte;
//unsigned char Debug1[128]={0};

unsigned short MIIData;

float TP12_Value;
float TP34_Value;

float TP_RES_Value[2];
extern unsigned char ET_CAL_SENS_STATUS;
extern unsigned char I_VDDEL_RANGE;
extern unsigned char I_DVDDH_RANGE;
extern unsigned char I_VSSEL_RANGE;
extern unsigned char I_VDDD_RANGE;

extern unsigned int Current_measure_On;
extern unsigned int Temp_meas_On;


unsigned char Sensing_model;
unsigned char Sensing_type;	// 0 : Old, 1 : New

void GPIO_SOL(UINT8 nIndex,  BYTE val )
{
	switch (nIndex)
	{
		case 1:  val?SOL1_HIGH: SOL1_LOW; break;
		case 2:  val?SOL2_HIGH: SOL2_LOW; break;
		case 3:  val?SOL3_HIGH: SOL3_LOW; break;
		case 4:  val?SOL4_HIGH: SOL4_LOW; break;
		default : break;
	}
}


void SGPIO_SEL(unsigned char nIndex,  unsigned char val )
{
	switch (nIndex)
	{
       	case 0x31:  val?	M_GPIO1_HIGH: M_GPIO1_LOW; break;
		case 0x32:  val?	M_GPIO2_HIGH: M_GPIO2_LOW; break;
		case 0x33:  val?	M_GPIO3_HIGH: M_GPIO3_LOW; break;
		case 0x34:  val?	M_GPIO4_HIGH: M_GPIO4_LOW; break;
        case 0x35:  val?	M_GPIO5_HIGH: M_GPIO5_LOW; break;
		case 0x36:  val?	M_GPIO6_HIGH: M_GPIO6_LOW; break;
		default : break;
	}
}

void SEXTP_SEL(unsigned char nIndex,  unsigned char val )
{
	switch (nIndex)
	{
       	case 0x31:  val?	S_EXTP1_HIGH: S_EXTP1_LOW; break;
		case 0x32:  val?	S_EXTP2_HIGH: S_EXTP2_LOW; break;
		default : break;
	}
}

void VGL_Expand_Ctr(unsigned char ctl)
{
    /**********************************/
	//P00 : VGLO_EN     (0: OFF,1: ON)
	//P01 : VGLL_EN     (0: OFF,1: ON)
	//P02 : AVDDH_EN    (0: OFF,1: ON)		
	//P03 : VGL_MUX0    01 : 2(VGLO)
	//P04 : VGL_MUX1    10 : 3(VGLL)		
	//P05 : NC      	
	//P06 : ELVSS1		(0: OFF,1: ON)		
	//P07 : ELVSS2      (0: mA, 1: uA)
	/**********************************/
	unsigned char Data[4];
	Data[0]=0x00; 
	UTIL_SeqWrite(0x46,Config_PORT0, Data, 1);

	Data[0] = ctl;
    //                    7654 3210        
	//Data[0]=0x4F; // 0b 0100 1111 // VGLO_EN 
	//Data[0]=0x57; // 0b 0101 0111 // VGLL_EN
    UTIL_SeqWrite(0x46,Output_PORT0, Data, 1);	
	
	//printf("Expand_Ctr = 0x%02X\r\n", Data[0]);
	delay_u(20);
}

void X4022_Expand_Ctr(unsigned char ctl)
{
	unsigned char Data[4];
	
	Data[0]=0x00; 
	UTIL_SeqWrite(0x46,Config_PORT0, &Data[0], 1);

	Data[1]=0x00; 
	UTIL_SeqWrite(0x46,Config_PORT1, &Data[1], 1);

	switch(ctl)
	{			
        case 4:
			VSSEL_EN_HIGH;
            Data[0] = 0xD0;
			Data[1] = 0x07;
            break;
			
        case 5:
			VSSEL_EN_LOW;
			Data[0] = 0xD1;
			Data[1] = 0x07;	
		    break;
			
		case 6:
			VSSEL_EN_LOW;
			Data[0] = 0xC2;
			Data[1] = 0x07;	
			break;
			
		case 7:
			VSSEL_EN_LOW;
            Data[0] = 0xF3;
			Data[1] = 0x07;
            break;
			
        case 8:
			VSSEL_EN_LOW;
            Data[0] = 0x94;
			Data[1] = 0x07;
            break;
        case 9:
			VSSEL_EN_LOW;
			Data[0] = 0x55;
			Data[1] = 0x07;	
			break;
			
		case 10:
			VSSEL_EN_LOW;
			Data[0] = 0xD6;
			Data[1] = 0x06;	
            break;
			
        case 11:
			VSSEL_EN_LOW;
            Data[0] = 0xD7;
			Data[1] = 0x05;
            break;
			
	    case 12:
			VSSEL_EN_LOW;
            Data[0] = 0xD8;
			Data[1] = 0x03;
            break;
			
		default :
			VSSEL_EN_LOW;
            Data[0] = 0xDF;
			Data[1] = 0x07;
            break;
	}
    //                    7654 3210        
	//Data[0]=0x00; // 0b 0000 0000 // OFF 
    UTIL_SeqWrite(0x46,Output_PORT0, &Data[0], 1);	
	UTIL_SeqWrite(0x46,Output_PORT1, &Data[1], 1);	
	
	//printf("Expand_Ctr = 0x%02X\r\n", Data[0]);
	delay_m(10);
}

void PID_ADC_Init(void)
{
    // 24�??� AN26 (RE9)???�날로그 ?�력?�로 ?�정
    TRISEbits.TRISE9 = 1;  // RE9???�력?�로 ?�정
    ANSELEbits.ANSE9 = 1;  // RE9???�날로그 모드�??�정

	// Must ensure register PMD1<0> is cleared to enable ADC module

	ADC0CFG = DEVADC0;// copy calibration
	ADC1CFG = DEVADC1;
	ADC2CFG = DEVADC2;
	ADC3CFG = DEVADC3;
	ADC4CFG = DEVADC4;
	ADC7CFG = DEVADC7;

	/* Configure ADCCON1 */
	ADCCON1 = 0;
	ADCCON1bits.SELRES = 3;// ADC7 resolution is 12 bits
	ADCCON1bits.STRGSRC = 0; // No scan trigger

	/* Configure ADCCON2 */
	ADCCON2 = 0;
	ADCCON2bits.SAMC = 5;// ADC7 sampling time = 7 * TAD7 = 141ns
	ADCCON2bits.ADCDIV = 1;// ADC7 clock freq is half of control clock (TQ) = TAD7

	/* Global setting */
	ADCCON3 = 0;
	ADCCON3bits.VREFSEL = 0;// Select AVDD and AVSS as reference source
	ADCCON3bits.ADCSEL = 1;// Select input clock source = SYSCLK
	ADCCON3bits.CONCLKDIV = 1;// Control clock (TQ) frequency is half of input clock
	// TQ output to ADCDIVx
	// SYSCLK = 198MHz
	// TQ = 10.1 nsec (99MHz)
	// TAD = 20.2ns

	/* No selection for dedicated ADC modules, no presync trigger, not sync sampling */
	ADCTRGMODE = 0;

	/* Select ADC input mode */
	ADCIMCON1 = 0; // all unsigned data format & Single ended mode

	/* Configure ADCGIRQENx */
	ADCGIRQEN1 = 0; // No interrupts are used.
	ADCGIRQEN2 = 0;

	/* Early interrupt */
	ADCEIEN1 = 0; // No early interrupt
	ADCEIEN2 = 0;

	/* Configure ADCCSSx ADC COMMON SCAN SELECT REGISTER */
	ADCCSS1 = 0; // Clear all bits  - No scanning is used
	ADCCSS2 = 0; // clear all bits

	/* Configure ADCCMPCONx */
	//ADCCMPCON1 = 0; // No digital comparators are used. Setting the ADCCMPCONx
	//ADCCMPCON2 = 0; // register to '0' ensures that the comparator is disabled.
	//ADCCMPCON3 = 0; // Other registers are ?don't care?.
	//ADCCMPCON4 = 0;
	//ADCCMPCON5 = 0;
	//ADCCMPCON6 = 0;

	/* Configure ADCFLTRx */
	//ADCFLTR1 = 0; // No oversampling filters are used.
	//ADCFLTR2 = 0;
	//ADCFLTR3 = 0;
	//ADCFLTR4 = 0;
	//ADCFLTR5 = 0;
	//ADCFLTR6 = 0;

	// Setup Manual SAMP/CONV: AN0-42
	// not needed. Set SAMP-RQCNVRT in function that does manual convert

	/* Initialize warm up time register */
	ADCANCON = 0;
	ADCANCONbits.WKUPCLKCNT = 5; // Wakeup exponent = 32 * TADx

	/* Turn the ADC on */
	ADCCON1bits.ON = 1;

	/* Wait for voltage reference to be stable */
	while(!ADCCON2bits.BGVRRDY);// Wait until the reference voltage is ready
	while(ADCCON2bits.REFFLT);// Wait if there is a fault with the reference voltage

	// Enable clock to the module.
	ADCCON3bits.DIGEN7 = 1;// Enable ADC7
	ADCANCONbits.ANEN7 = 1;// Enable clock, ADC7

	while( !ADCANCONbits.WKRDY7 );// Wait until ADC7 is ready
	// add for other analog inputs desired
}

unsigned int PID_ADC_SAMP(void)
{
	ADCCON3bits.ADINSEL = 26;// AN29, Ard A1, pin RA1
	ADCCON3bits.SAMP = 1;// start sampling pin
	delay_uu(1);// Input C sampling time
	ADCCON3bits.RQCNVRT = 1;// start conversion
	ADCCON3bits.SAMP = 0;// now release Sample

	while (ADCCON3bits.RQCNVRT);// wait for conversion to finish

	//printf("ADC Value : %d \r\n", ADCDATA26);
	return ADCDATA26;
}


unsigned int mremoveMinMax_PID(int cnt)
{
	int loop1, loop2, val, sum = 0;
	unsigned int temp;
	unsigned int Comp_DATA[20];

	memcpy(Comp_DATA, mCompData_Val, sizeof(Comp_DATA));
	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < 2; loop1++)
	{
		sum += Comp_DATA[1 + loop1];
	}
	val = sum / 2;

	return val;
}

unsigned int mremoveMinMax_PID2(int cnt)
{
	int loop1, loop2, val, sum = 0;
	unsigned int temp;
	unsigned int Comp_DATA[20];

	memcpy(Comp_DATA, mAdc_loop_Val, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < 2; loop1++)
	{
		sum += Comp_DATA[1 + loop1];
	}
	val = sum / 2;

	return val;
}


unsigned int PID_ADC_SCAN(unsigned int *data)
{
	unsigned char cnt = 20;
	unsigned int ADCValue;
	unsigned int Result;
    unsigned char loop1, loop;

	for(loop1 = 0; loop1 <cnt; loop1++)
	{
		for(loop = 0; loop < cnt; loop++)
		{
			mCompData_Val[loop] = PID_ADC_SAMP();
		}
		mAdc_loop_Val[loop1] = mremoveMinMax_PID(cnt);
	}
	ADCValue = mremoveMinMax_PID2(cnt); //VBAT V
	printf("PID Adc : %d\r\n", ADCValue);

    /* 1.00V ~ 1.400V */
	if(ADCValue < 1650 && ADCValue > 1200) // HIGH : 1.2V ( PP1VX : 1.05V / Oribit )
	{
		PID_SEL_EN_HIGH;  // 1.2V
		Result = 1;
	}
	else
	{
		PID_SEL_EN_LOW;   // LOW   : Floating( PP1VX : 0.97V/ Talisman)
		Result = 0;
	}
	data[0] = ADCValue;

	return Result;

}



void MeasADC_Type(void)
{
	//gOthers.MeasAdcType = MAX_ADC;
	gOthers.MeasAdcType = TI_ADC;
}

#if 0
int MAX22005_ADC_Scan_chkBusy(unsigned char dev_num)
{
	int timeout;
	unsigned short rdData;

	timeout = 0;
	while(-1)
	{
		if (dev_num == 0)
		{
			rdData = UP_BUSY1;
		}
		else if (dev_num == 1)
		{
			rdData = UP_BUSY2;
		}
		if(rdData == 0) break;

		if(timeout++ > 250) return (-1);
	}
	//printf("rdData %d \r\n", rdData);
	return 0;
}


unsigned int MAX22005_Read_Bust(unsigned char addr)
{
	int cnt;
	unsigned int dData;
	unsigned rebit = 0x01;

	UP_SPI_SCK_HIGH; // 0427
	//delay_u(10); // 230130
	Nop();           // 0427
	UP_SPI_SCK_LOW;  // 0427
	UP_RDI1_LOW;
	MAX22005_write_SPI_1Byte((addr << 1) | rebit);
	dData = 0;
	for(cnt = 0; cnt < 24; cnt++) // 16 => 24
	{

		UP_SPI_SCK_LOW;
		dData <<= 1;

		if(UP_SPI_SDI)
			dData |= 0x0001;

		UP_SPI_SCK_HIGH;
	}
	// convert end
	//delay_u(10); // 230130
	Nop();          // 0427
	UP_SPI_SCK_LOW; // 0427
	//delay_u(10); // 230130
	Nop();          // 0427
	UP_RDI1_HIGH;

    printf("test read..dData=0x%08X \r\n",dData);
	return (dData);
}

unsigned int  MAX22005_ADC_Transmit(unsigned char devNum, unsigned char addr)
{
	int cnt;
	unsigned int dData;

	// convert start
	if (devNum == 0)
	{
	    UP_SPI_SCK_HIGH; // 0427
	    delay_u(5); // 230130
		UP_SPI_SCK_LOW;  // 0427
		delay_u(5); // 230130
		UP_RDI1_LOW;
	}
	else if (devNum == 1)
	{
	    UP_SPI_SCK_HIGH; // 0427
	    delay_u(5); // 230130
		UP_SPI_SCK_LOW;  // 0427
		delay_u(5); // 230130
		UP_RDI2_LOW;
	}

	MAX22005_write_SPI_1Byte((addr << 1) | 0x01);

	dData = 0;
	for(cnt = 0; cnt < 24; cnt++) // 16 => 24
	{
		UP_SPI_SCK_LOW;
		delay_u(5); // 230130

		dData <<= 1;

		if(UP_SPI_SDI)
			dData |= 0x0001;

		UP_SPI_SCK_HIGH;
		delay_u(5); // 230130
	}
	// convert end
	if (devNum == 0)
	{
		UP_SPI_SCK_LOW; // 0427
		delay_u(5); // 230130
		UP_RDI1_HIGH;
		delay_u(5); // 230130
	}
	else if (devNum == 1)
	{
		UP_SPI_SCK_LOW; // 0427
		delay_u(5); // 230130
		UP_RDI2_HIGH;
		delay_u(5); // 230130
	}

	return (dData);
}

void MAX22005_write_SPI_1Byte(unsigned char data)
{
	unsigned char i;

	for(i=0; i<8; i++)
	{
		UP_SPI_SCK_LOW;
		delay_u(5); // 230130

		if(0x80 & data)
			UP_SPI_SDO_HIGH;
		else
			UP_SPI_SDO_LOW;
		data = data << 1;
		UP_SPI_SCK_HIGH;
		delay_u(5); // 230130
	}
}

void MAX22005_write_SPI_4byte(unsigned char dev_num, unsigned char Addr, unsigned int nRegData)
{
	unsigned char HH_dat,HL_dat,LH_dat,LL_dat;
	unsigned wrbit = 0x00;
	HH_dat = (unsigned char) ((nRegData >> 24) & 0xFF);
	HL_dat = (unsigned char) ((nRegData >> 16) & 0xFF);
	LH_dat = (unsigned char) ((nRegData >> 8) & 0xFF);
	LL_dat = (unsigned char) (nRegData & 0xFF);

	// convert start
	if (dev_num == 0)
	{
		UP_SPI_SCK_HIGH; // 0427
		delay_u(5); // 230130
		UP_SPI_SCK_LOW;  // 0427
		delay_u(5); // 230130
		UP_RDI1_LOW;
	}
	else if (dev_num == 1)
	{
		UP_SPI_SCK_HIGH; // 0427
		delay_u(5); // 230130
		UP_SPI_SCK_LOW;  // 0427
		delay_u(5); // 230130
		UP_RDI2_LOW;
	}
	MAX22005_write_SPI_1Byte((Addr << 1) | wrbit);
	MAX22005_write_SPI_1Byte(HL_dat);
	MAX22005_write_SPI_1Byte(LH_dat);
	MAX22005_write_SPI_1Byte(LL_dat);

	// convert end
	if (dev_num == 0)
	{
		delay_u(5); // 230130
		UP_SPI_SCK_LOW; // 0427
		delay_u(5); // 230130
		UP_RDI1_HIGH;
	}
	else if (dev_num == 1)
	{
		delay_u(5); // 230130
		UP_SPI_SCK_LOW; // 0427
		delay_u(5); // 230130
		UP_RDI2_HIGH;
	}

}

unsigned int mremoveMinMax2(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned int temp;
	unsigned int Comp_DATA[20];


	//printf("Comp_DATA SIZE : %d \r\n", sizeof(Comp_DATA));

	if(ch == 1)
		memcpy(Comp_DATA, mAdc_loop_CH1, sizeof(Comp_DATA));
	else if(ch == 2)
		memcpy(Comp_DATA, mAdc_loop_CH2, sizeof(Comp_DATA));
	else if(ch == 3)
		memcpy(Comp_DATA, mAdc_loop_CH3, sizeof(Comp_DATA));
	else if(ch == 4)
		memcpy(Comp_DATA, mAdc_loop_CH4, sizeof(Comp_DATA));
	else if(ch == 5)
		memcpy(Comp_DATA, mAdc_loop_CH5, sizeof(Comp_DATA));
	else if(ch == 6)
		memcpy(Comp_DATA, mAdc_loop_CH6, sizeof(Comp_DATA));
	else if(ch == 7)
		memcpy(Comp_DATA, mAdc_loop_CH7, sizeof(Comp_DATA));
	else if(ch == 8)
		memcpy(Comp_DATA, mAdc_loop_CH8, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Meas_Average_NUM; loop1++)
	{
		sum += Comp_DATA[(MEAS_CNT-Meas_Average_NUM)/2 + loop1];
	}
	val = sum / Meas_Average_NUM;

	return val;
}

unsigned int mremoveMinMax1(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned int temp;
	unsigned int Comp_DATA[20];


	//printf("Comp_DATA SIZE : %d \r\n", sizeof(Comp_DATA));

	if(ch == 1)
		memcpy(Comp_DATA, mCompData_CH1, sizeof(Comp_DATA));
	else if(ch == 2)
		memcpy(Comp_DATA, mCompData_CH2, sizeof(Comp_DATA));
	else if(ch == 3)
		memcpy(Comp_DATA, mCompData_CH3, sizeof(Comp_DATA));
	else if(ch == 4)
		memcpy(Comp_DATA, mCompData_CH4, sizeof(Comp_DATA));
	else if(ch == 5)
		memcpy(Comp_DATA, mCompData_CH5, sizeof(Comp_DATA));
	else if(ch == 6)
		memcpy(Comp_DATA, mCompData_CH6, sizeof(Comp_DATA));
	else if(ch == 7)
		memcpy(Comp_DATA, mCompData_CH7, sizeof(Comp_DATA));
	else if(ch == 8)
		memcpy(Comp_DATA, mCompData_CH8, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Meas_Average_NUM; loop1++)
	{
		sum += Comp_DATA[(MEAS_CNT-Meas_Average_NUM)/2 + loop1];
		//printf("Comp_DATA : %d \n\r", Comp_DATA[(MEAS_CNT-Meas_Average_NUM)/2 + loop1]);
	}
	val = sum / Meas_Average_NUM;

	return val;
}

unsigned int mremoveMinMax_zero1(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned int temp;
	unsigned int Comp_DATA[20];


	//printf("Comp_DATA SIZE : %d \r\n", sizeof(Comp_DATA));

	if(ch == 1)
		memcpy(Comp_DATA, mCompData_CH1, sizeof(Comp_DATA));
	else if(ch == 2)
		memcpy(Comp_DATA, mCompData_CH2, sizeof(Comp_DATA));
	else if(ch == 3)
		memcpy(Comp_DATA, mCompData_CH3, sizeof(Comp_DATA));
	else if(ch == 4)
		memcpy(Comp_DATA, mCompData_CH4, sizeof(Comp_DATA));
	else if(ch == 5)
		memcpy(Comp_DATA, mCompData_CH5, sizeof(Comp_DATA));
	else if(ch == 6)
		memcpy(Comp_DATA, mCompData_CH6, sizeof(Comp_DATA));
	else if(ch == 7)
		memcpy(Comp_DATA, mCompData_CH7, sizeof(Comp_DATA));
	else if(ch == 8)
		memcpy(Comp_DATA, mCompData_CH8, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < (cnt/2); loop1++)
	{
		sum += Comp_DATA[(cnt/4) + loop1];
		//printf("Comp_DATA : %d \n\r", Comp_DATA[(MEAS_CNT-Meas_Average_NUM)/2 + loop1]);
	}
	val = sum / (cnt/2);

	return val;
}


unsigned int mremoveMinMax_zero2(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned int temp;
	unsigned int Comp_DATA[20];


	//printf("Comp_DATA SIZE : %d \r\n", sizeof(Comp_DATA));

	if(ch == 1)
		memcpy(Comp_DATA, mAdc_loop_CH1, sizeof(Comp_DATA));
	else if(ch == 2)
		memcpy(Comp_DATA, mAdc_loop_CH2, sizeof(Comp_DATA));
	else if(ch == 3)
		memcpy(Comp_DATA, mAdc_loop_CH3, sizeof(Comp_DATA));
	else if(ch == 4)
		memcpy(Comp_DATA, mAdc_loop_CH4, sizeof(Comp_DATA));
	else if(ch == 5)
		memcpy(Comp_DATA, mAdc_loop_CH5, sizeof(Comp_DATA));
	else if(ch == 6)
		memcpy(Comp_DATA, mAdc_loop_CH6, sizeof(Comp_DATA));
	else if(ch == 7)
		memcpy(Comp_DATA, mAdc_loop_CH7, sizeof(Comp_DATA));
	else if(ch == 8)
		memcpy(Comp_DATA, mAdc_loop_CH8, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < (cnt/2); loop1++)
	{
		sum += Comp_DATA[(cnt/4) + loop1];
	}
	val = sum / (cnt/2);

	return val;
}



unsigned int MAX22005_ADC_ET(unsigned char dev_num, unsigned char temp)
{
	unsigned int rdData = 0;
	int ret = 0, i;
	unsigned int Addr;

	Addr = ((0x00 << 16) | (temp << 8) | 0x00);
	MAX22005_write_SPI_4byte(dev_num, 0x03, Addr);

	MAX22005_write_SPI_4byte(dev_num, 0x20, 0x3C0000);// 6,8 ok
	MAX22005_write_SPI_4byte(dev_num, 0x22, 0x020000);// 1st ok

	ret = MAX22005_ADC_Scan_chkBusy(dev_num);
	if(ret != 0)
	{
	    for(i=0; i<50; i++)
		{
			delay_u(2);
			ret = MAX22005_ADC_Scan_chkBusy(dev_num);
			//printf("ret %d \r\n", ret);
			if(ret == 0) break;
	    }
		//if(i == 1000)//printf("ADC RST... \r\n");
		//return 0;
	}
	//printf("ret %d \r\n", ret);
	rdData = MAX22005_ADC_Transmit(dev_num, 0x24);
	return rdData;

}

void MAX_Measure_D854(unsigned char cnt)
{
	unsigned int Test_buffer;
	unsigned char loop, loop1;
	//unsigned int Revision_DATA = 0;

	// ADC Measure using MAX22005 #1
	//printf("ADC Measure using MAX22005 #1 \r\n");
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop = 0; loop < cnt; loop++)
		{
			mCompData_CH1[loop] = MAX22005_ADC_ET(0, 0);
			mCompData_CH2[loop] = MAX22005_ADC_ET(0, 1);
			mCompData_CH3[loop] = MAX22005_ADC_ET(0, 2);
			mCompData_CH4[loop] = MAX22005_ADC_ET(0, 3);
			mCompData_CH5[loop] = MAX22005_ADC_ET(0, 4);
			mCompData_CH6[loop] = MAX22005_ADC_ET(0, 5);
			mCompData_CH7[loop] = MAX22005_ADC_ET(0, 6);
			mCompData_CH8[loop] = MAX22005_ADC_ET(0, 7);
		}
		mAdc_loop_CH1[loop1] = mremoveMinMax1(cnt, 1);
		mAdc_loop_CH2[loop1] = mremoveMinMax1(cnt, 2);
		mAdc_loop_CH3[loop1] = mremoveMinMax1(cnt, 3);
		mAdc_loop_CH4[loop1] = mremoveMinMax1(cnt, 4);
		mAdc_loop_CH5[loop1] = mremoveMinMax1(cnt, 5);
		mAdc_loop_CH6[loop1] = mremoveMinMax1(cnt, 6);
		mAdc_loop_CH7[loop1] = mremoveMinMax1(cnt, 7);
		mAdc_loop_CH8[loop1] = mremoveMinMax1(cnt, 8);
	}

	Test_buffer = mremoveMinMax2(cnt, 1); //VBAT V
	VI_Value[0] = (((float)Test_buffer /0x7FFFFF) * 12.5);
	#if AD_Debug
		printf("CH1(VBAT V) : %fV %d \r\n", VI_Value[0], Test_buffer);
	#endif

	/////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 2); //VBAT I

	if(Sensing_model == SENSING_D954_AMI)
	{
		VI_Value[1] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFFFF * 12.5) * 653.2597616;
	}
	else if(Sensing_model == SENSING_D954_FT)
	{
		VI_Value[1] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFFFF * 12.5) * 453.2597616;
	}
	else if(Sensing_model == SENSING_D954_CLT || Sensing_model == SENSING_D954_BD)
	{
		VI_Value[1] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFFFF * 12.5) * 773.621957345755;
	}
	else
	{
		VI_Value[1] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFFFF * 12.5) * 696.2597616;
	}
	#if AD_Debug
		printf("CH2(VBAT I) : %fmA %d \r\n", VI_Value[1], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 3); //PP1V15 V
	VI_Value[2] = (((float)Test_buffer /0x7FFFFF) * 12.5);
	#if AD_Debug
		printf("CH3(PP1V15 V) : %fV %d \r\n", VI_Value[2], Test_buffer);
	#endif
	/////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 4); //PP1V15 I
	VI_Value[3] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[1]) / 0x7FFFFF * 12.5) * 120.977028910843;
	#if AD_Debug
		printf("CH4(PP1V15 I) : %fmA %d \r\n", VI_Value[3], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 5); //PP1V2 V
	VI_Value[4] = (((float)Test_buffer /0x7FFFFF) * 12.5);
	#if AD_Debug
		printf("CH5(PP1V2 V) : %fV %d \r\n", VI_Value[4], Test_buffer);
	#endif
	/////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 6); //PP1V2 I
	if(Sensing_model == SENSING_D954_CLT || Sensing_model == SENSING_D954_BD)
	{
		VI_Value[5] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFFFF * 12.5) * 6.04885144554215;
	}
	else
	{
		VI_Value[5] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFFFF * 12.5) * 120.977028910843;
	}
	#if AD_Debug
		printf("CH6(PP1V2 I) : %fmA %d \r\n", VI_Value[5], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 7); //PP1V24 V
	VI_Value[6] = (((float)Test_buffer /0x7FFFFF) * 12.5);
	#if AD_Debug
		printf("CH7(PP1V24 V) : %fV %d \r\n", VI_Value[6], Test_buffer);
	#endif
	/////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 8); //PP1V24 I
	VI_Value[7] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[3]) / 0x7FFFFF * 12.5) * 120.977028910843;
	#if AD_Debug
		printf("CH8(PP1V24 I) : %fmA %d \r\n", VI_Value[7], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

	// ADC Measure using MAX22005 #2
	//printf("ADC Measure using MAX22005 #2 \r\n");
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		// VDDEL
		for(loop = 0; loop < cnt; loop++)
		{
			mCompData_CH1[loop] = MAX22005_ADC_ET(1, 0);
			mCompData_CH2[loop] = MAX22005_ADC_ET(1, 1);
			mCompData_CH3[loop] = MAX22005_ADC_ET(1, 2);
			mCompData_CH4[loop] = MAX22005_ADC_ET(1, 3);
			mCompData_CH5[loop] = MAX22005_ADC_ET(1, 4);
			mCompData_CH6[loop] = MAX22005_ADC_ET(1, 5);
			mCompData_CH7[loop] = MAX22005_ADC_ET(1, 6);
			//mCompData_CH8[loop] = MAX22005_ADC_ET(1, 7);
		}
		mAdc_loop_CH1[loop1] = mremoveMinMax1(cnt, 1);
		mAdc_loop_CH2[loop1] = mremoveMinMax1(cnt, 2);
		mAdc_loop_CH3[loop1] = mremoveMinMax1(cnt, 3);
		mAdc_loop_CH4[loop1] = mremoveMinMax1(cnt, 4);
		mAdc_loop_CH5[loop1] = mremoveMinMax1(cnt, 5);
		mAdc_loop_CH6[loop1] = mremoveMinMax1(cnt, 6);
		mAdc_loop_CH7[loop1] = mremoveMinMax1(cnt, 7);
		//mAdc_loop_CH8[loop1] = mremoveMinMax1(cnt, 8);
	}

	Test_buffer = mremoveMinMax2(cnt, 1); //VSSEL V
	VI_Value[8] = -1*(((float)(0xFFFFFF-Test_buffer)/0x7FFFFF) * 12.5);
	#if AD_Debug
		printf("CH1(VSSEL V) : %fV %d \r\n", VI_Value[8], Test_buffer);
	#endif
	/////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 2); //VSSEL I

    if(I_VSSEL_RANGE == 1) // mA Range
    {
        if(Sensing_model == SENSING_D854)
        {
			if(Test_buffer < 0x7FFFFF)		VI_Value[9] = (((float)(Test_buffer) + 14738) / 0x7FFFFF * 12.5) *	1235.614779 - 6;
			else 	   						VI_Value[9] = 0;
        }
		else if(Sensing_model == SENSING_D954_CLT) // CLT
        {
			if(Test_buffer < 0x7FFFFF)		VI_Value[9] = (((float)(Test_buffer)) / 0x7FFFFF * 12.5) *	107.44476338451;
			else 	   						VI_Value[9] = 0;
        }
		else if(Sensing_model == SENSING_D954_BD) // BD
        {
			if(Test_buffer < 0x7FFFFF)		VI_Value[9] = (((float)(Test_buffer)) / 0x7FFFFF * 12.5) *	205.935796486978;
			else 	   						VI_Value[9] = 0;
        }
		else if(Sensing_model == SENSING_D954_AMI)
		{
			if(Test_buffer < 0x7FFFFF)		VI_Value[9] = (((float)(Test_buffer)) / 0x7FFFFF * 12.5) *	205.935796486978 * 52.2;
			else 	   						VI_Value[9] = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_mA) / 0x7FFFFF * 12.5) * 205.935796486978 * 52.2; //50;
			if(VI_Value[9] < 0 )			VI_Value[9] = 0;
		}
	}
	else // uA Range
	{
		if(Sensing_model == SENSING_D954_AMI)
		{
			if(Test_buffer < 0x7FFFFF)		VI_Value[9] = (((float)(Test_buffer)) / 0x7FFFFF * 12.5) *	205.935796486978 * 52.2;
			else 	   						VI_Value[9] = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFFFF * 12.5) * 205.935796486978 * 52.2; //50;
			if(VI_Value[9] < 0 )			VI_Value[9] = 0;
		}
		else
		{
			if(Test_buffer < 0x7FFFFF)		VI_Value[9] = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFFFF * 12.5) * 1.2294674417133;
			else 	   						VI_Value[9] = 0;
		}
	}

	#if AD_Debug
		printf("CH2(VSSEL I) : %fmA %d \r\n", VI_Value[9], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 3); //AVDDH V
	VI_Value[10] = (((float)Test_buffer /0x7FFFFF) * 12.5);
	#if AD_Debug
		printf("CH3(AVDDH V) : %fV %d \r\n", VI_Value[10], Test_buffer);
	#endif
	/////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 4); //AVDDH I3
	if(Sensing_model == SENSING_D954_AMI)
	{
		if(Test_buffer < 0x7FFFFF)		VI_Value[11] = (((float)(Test_buffer) - 0) / 0x7FFFFF * 12.5) * 120.977028910843 * 4.0;
		else 	   						VI_Value[11] = (((float)(Test_buffer) - 0) / 0x7FFFFF * 12.5) * 120.977028910843 * 4.0;
		if(VI_Value[11] < 0 )			VI_Value[11] = 0;
	}
	else
	{
		if(Test_buffer < 0x7FFFFF)		VI_Value[11] = (((float)(Test_buffer) - 0) / 0x7FFFFF * 12.5) * 120.977028910843;
		else							VI_Value[11] = 0;
	}
	#if AD_Debug
		printf("CH4(AVDDH I) : %fmA %d \r\n", VI_Value[11], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 5); //VGL V
	VI_Value[12] = -1*(((float)(0xFFFFFF-Test_buffer)/0x7FFFFF) * 12.5) * 2; // Divider 1/2
	#if AD_Debug
		printf("CH5(VGL V) : %fV %d \r\n", VI_Value[12], Test_buffer);
	#endif
	/////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 6); //VGL I
	if(Sensing_model == SENSING_D954_AMI)
	{
		if(Test_buffer < 0x7FFFFF)		VI_Value[13] = (((float)(Test_buffer)) / 0x7FFFFF * 12.5) * 20.1628381518072 / 1.4;
		else 	   						VI_Value[13] = (((float)(Test_buffer)) / 0x7FFFFF * 12.5) * 20.1628381518072 / 1.4;
		if(VI_Value[13] < 0 )			VI_Value[13] = 0;
	}
	else
	{
		if(Test_buffer < 0x7FFFFF)		VI_Value[13] = (((float)(Test_buffer)) / 0x7FFFFF * 12.5) * 20.1628381518072;
		else							VI_Value[13] = 0; //(((float)(0xFFFFFF-Test_buffer)/0x7FFFFF) * 12.5)* 120.977028910843;
	}
	#if AD_Debug
		printf("CH6(VGL I) : %fmA %d \r\n", VI_Value[13], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

	Test_buffer = mremoveMinMax2(cnt, 7); //VDDEL V
	VI_Value[14] = (((float)Test_buffer /0x7FFFFF) * 12.5);
	#if AD_Debug
		printf("CH7(VDDEL V) : %fV %d \r\n", VI_Value[14], Test_buffer);
	#endif
	/////////////////////////////////////////////////////////////////////

	//Test_buffer = mremoveMinMax2(cnt, 8); //PP1V24 I
	VI_Value[15] = 0;
	#if AD_Debug
		printf("CH8(TEST) : %fmA %d \r\n", VI_Value[15], Test_buffer);
	#endif
	////////////////////////////////////////////////////////////////////

}
#endif

#if 0
#endif

//**********************************************************
// 	16BIT ADC (ADS8686)
//	SPI
//**********************************************************
int ADS8686_ADC_Scan_chkBusy(unsigned char dev_num)
{
	int timeout;
	unsigned short rdData;

	timeout = 0;
	while(-1)
	{
		rdData = TI_BUSY;
		if(rdData) break;

		if(timeout++ > 250){
			//printf("Busy Time Out \r\n");
			return (-1);
		}
	}
	return 0;
}

int ADS8686_ADC_Scan_chkBusy_end(unsigned char dev_num)
{
	int timeout;
	unsigned short rdData;

	timeout = 0;
	while(-1)
	{
		rdData = TI_BUSY;
		if(!rdData) break;

		if(timeout++ > 250) return (-1);
	}
	return 0;
}

unsigned short  ADS8686_ADC_Dummy(char devNum, unsigned short data)
{
	int cnt;
	unsigned short dData;

	// convert start
#if defined(CS_PIN_FIXED_LOW)
				;;
#else
				TI_ADC_CS_LOW;
#endif

	delay_u(1); //Nop(); 	delay_u(2); //Nop();

	dData = 0;
	for(cnt = 0; cnt < 16; cnt++)
	{
		dData <<= 1;

		TI_SPI_SCK_HIGH;
		delay_u(1); //Nop();

		if(TI_SPI_MISO)
			dData |= 0x0001;

		TI_SPI_SCK_LOW;
		delay_u(1); //Nop();
	}

	// convert end
	delay_u(1); //Nop(); 	delay_u(2); //Nop();
#if defined(CS_PIN_FIXED_LOW)
				;;
#else
				TI_ADC_CS_HIGH;
#endif

	return (dData);
}

unsigned short  ADS8686_ADC_Transmit(char devNum, unsigned short data)
{
	int cnt;
	unsigned short dData; //, dummy;

	// convert start
#if defined(CS_PIN_FIXED_LOW)
				;;
#else
				TI_ADC_CS_LOW;
#endif

	delay_u(1); //Nop(); 	delay_u(2); //Nop();

	dData = 0;
	for(cnt = 0; cnt < 16; cnt++)
	{
		dData <<= 1;

		TI_SPI_SCK_HIGH;
		delay_u(2); //Nop();

		if(TI_SPI_MISO)
			dData |= 0x0001;

		TI_SPI_SCK_LOW;
		delay_u(2); //Nop();
	}

	// convert end
	delay_u(1); //Nop(); 	delay_u(2); //Nop();
#if defined(CS_PIN_FIXED_LOW)
				;;
#else
				TI_ADC_CS_HIGH;
#endif


	return (dData);
}


void ADS8686_write_SPI_1Byte(unsigned char data)
{
	unsigned char i;

	for(i=0; i<8; i++)
	{
		TI_SPI_SCK_HIGH;
		delay_u(1); //Nop(); 	delay_u(2); //Nop();
		//delay_u(1);

		if(0x80 & data)
			TI_SPI_MOSI_HIGH;
		else
			TI_SPI_MOSI_LOW;
		data = data << 1;

		TI_SPI_SCK_LOW;
		delay_u(1); //Nop(); 	delay_u(2); //Nop();
		//delay_u(1);
	}
}


void ADS8686_write_SPI_2Byte(unsigned char dev_num, unsigned short nRegData)
{
	unsigned char H_dat,L_dat;

	H_dat = (unsigned char) ((nRegData >> 8) & 0xFF);
	L_dat = (unsigned char) (nRegData & 0xFF);

#if defined(CS_PIN_FIXED_LOW)
			;;
#else
			TI_ADC_CS_LOW;
#endif

	delay_u(1); //Nop(); 	delay_u(2); //Nop();
	//delay_u(1);

	ADS8686_write_SPI_1Byte(H_dat);
	ADS8686_write_SPI_1Byte(L_dat);

	// convert end
	delay_u(1); //Nop(); 	delay_u(2); //Nop();
	
#if defined(CS_PIN_FIXED_LOW)
				;;
#else
				TI_ADC_CS_HIGH;
#endif

}


unsigned short AremoveMinMax2(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *Adc_loop_CH[] = {Adc_loop_CH1, Adc_loop_CH2, Adc_loop_CH3, Adc_loop_CH4, Adc_loop_CH5, Adc_loop_CH6, Adc_loop_CH7, Adc_loop_CH8};

	Harf_cnt = (cnt / 2);

	if (ch >= 1 && ch <= 9) {
	    memcpy(Comp_DATA, Adc_loop_CHA[ch - 1], sizeof(Comp_DATA));
	}

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}
unsigned short AremoveMinMax1(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *CompData_CH[] = {CompData_CH1, CompData_CH2, CompData_CH3, CompData_CH4, CompData_CH5, CompData_CH6, CompData_CH7, CompData_CH8};

	Harf_cnt = (cnt / 2);

	if (ch >= 1 && ch <= 9) {
	    memcpy(Comp_DATA, CompData_CHA[ch - 1], sizeof(Comp_DATA));
	}

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}

unsigned short BremoveMinMax2(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *Adc_loop_CH[] = {Adc_loop_CH1, Adc_loop_CH2, Adc_loop_CH3, Adc_loop_CH4, Adc_loop_CH5, Adc_loop_CH6, Adc_loop_CH7, Adc_loop_CH8};

	Harf_cnt = (cnt / 2);

	if (ch >= 1 && ch <= 9) {
	    memcpy(Comp_DATA, Adc_loop_CHB[ch - 1], sizeof(Comp_DATA));
	}

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}
unsigned short BremoveMinMax1(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *CompData_CH[] = {CompData_CH1, CompData_CH2, CompData_CH3, CompData_CH4, CompData_CH5, CompData_CH6, CompData_CH7, CompData_CH8};

	Harf_cnt = (cnt / 2);

	if (ch >= 1 && ch <= 9) {
	    memcpy(Comp_DATA, CompData_CHB[ch - 1], sizeof(Comp_DATA));
	}

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}

unsigned short AremoveMinMax4(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *Adc_loop_CH[] = {Adc_loop_CH1, Adc_loop_CH2, Adc_loop_CH3, Adc_loop_CH4, Adc_loop_CH5, Adc_loop_CH6, Adc_loop_CH7, Adc_loop_CH8};

	Harf_cnt = (cnt / 2);

	memcpy(Comp_DATA, Adc_loop_CHA_S, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}
unsigned short AremoveMinMax3(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *CompData_CH[] = {CompData_CH1, CompData_CH2, CompData_CH3, CompData_CH4, CompData_CH5, CompData_CH6, CompData_CH7, CompData_CH8};

	Harf_cnt = (cnt / 2);

	memcpy(Comp_DATA, CompData_CHA_S, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}

unsigned short BremoveMinMax4(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *Adc_loop_CH[] = {Adc_loop_CH1, Adc_loop_CH2, Adc_loop_CH3, Adc_loop_CH4, Adc_loop_CH5, Adc_loop_CH6, Adc_loop_CH7, Adc_loop_CH8};

	Harf_cnt = (cnt / 2);

    memcpy(Comp_DATA, Adc_loop_CHB_S, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}
unsigned short BremoveMinMax3(int cnt, unsigned char ch)
{
	int loop1, loop2, val, sum = 0;
	unsigned short temp;
	unsigned short Comp_DATA[20];
	unsigned short Harf_cnt;
	//unsigned short *CompData_CH[] = {CompData_CH1, CompData_CH2, CompData_CH3, CompData_CH4, CompData_CH5, CompData_CH6, CompData_CH7, CompData_CH8};

	Harf_cnt = (cnt / 2);

    memcpy(Comp_DATA, CompData_CHB_S, sizeof(Comp_DATA));

	// sorting
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop2 = 0; loop2 < (cnt-loop1); loop2++)
		{
			if(Comp_DATA[loop2] > Comp_DATA[loop2+1])
			{
				temp = Comp_DATA[loop2];
				Comp_DATA[loop2] = Comp_DATA[loop2+1];
				Comp_DATA[loop2+1] = temp;
			}
		}
	}
	for(loop1 = 0; loop1 < Harf_cnt; loop1++)
	{
		sum += Comp_DATA[((cnt - Harf_cnt) / 2) + loop1];
	}
	val = sum / Harf_cnt;

	return val;
}


// Provide dummy CONVST pulse
void ConvstPulse_Start(void) {
    // Generate dummy CONVST pulse
    TI_CONVST_LOW; //CONVST = 1;
    delay_u(2); // Adjust delay as needed
    TI_CONVST_HIGH; //CONVST = 0;
    //delay_u(5); // Adjust delay as needed

	//while(ADS8686_ADC_Scan_chkBusy(0)); //while(BUSY);
}


// Provide dummy CONVST pulse
void ProvideDummyConvstPulse(void) {
    // Generate dummy CONVST pulse
    TI_CONVST_HIGH; //CONVST = 1;
    delay_u(2); // Adjust delay as needed

    TI_CONVST_LOW; //CONVST = 0;
    delay_u(2); // Adjust delay as needed
}

// Provide CONVST pulse and wait for conversion
void ProvideConvstPulseAndWait(void) {
    // Generate CONVST pulse
    TI_CONVST_HIGH; //CONVST = 1;
    delay_u(2); // Adjust delay as needed

    TI_CONVST_LOW; //CONVST = 0;
    delay_u(2); // Adjust delay as needed

	// Wait for conversion to complete
    while(ADS8686_ADC_Scan_chkBusy_end(0)); //while(BUSY);

}

void ADS8686_ConfigADC(void)
{
	unsigned short rdData = 0, seq, ssr_en;
	unsigned short CTRL, LPF_CH;
	unsigned short rebit = 0x0000;
	unsigned char  Range_bit;
	unsigned char  cmd[2];
	unsigned short Range_CH_A1, Range_CH_B1, Range_CH_A2, Range_CH_B2;

	//			 AIN_3A[1:0]		 AIN_2A[1:0]		 AIN_1A[1:0]		AIN_0A[1:0]
	Range_bit = ((ADC_IN_RNG_10 << 6) | (ADC_IN_RNG_10 << 4) | (ADC_IN_RNG_10 << 2) | ADC_IN_RNG_10);
    Range_CH_A1 = ((ADC_WRITE + ADC_REG_RNG_A1) << 8) | Range_bit;
	Range_CH_B1 = ((ADC_WRITE + ADC_REG_RNG_B1) << 8) | Range_bit;
	Range_CH_A2 = ((ADC_WRITE + ADC_REG_RNG_A2) << 8) | Range_bit;
	Range_CH_B2 = ((ADC_WRITE + ADC_REG_RNG_B2) << 8) | Range_bit;

	LPF_CH = ((ADC_WRITE + ADC_REG_LPF_CONF) << 8) | LPF_39KHz;

	TI_CONVST_HIGH;

	ADS8686_write_SPI_2Byte(0, Range_CH_A1);
	ADS8686_write_SPI_2Byte(0, Range_CH_B1);
	ADS8686_write_SPI_2Byte(0, Range_CH_A2);
	ADS8686_write_SPI_2Byte(0, Range_CH_B2);
	ADS8686_write_SPI_2Byte(0, LPF_CH);

    ssr_en = 0;

	for(seq = 0; seq < 8; seq++)
	{
	    if(seq == 7)	ssr_en = 1;
		cmd[0] = ADC_WRITE + ADC_REG_SEQ_STK_0 + (seq * 2) + ssr_en;
		cmd[1] = (ADC_CH_A0 + seq) + (ADC_CH_B0 + seq * 0x10);
		CTRL = (cmd[0] << 8) | cmd[1];
		ADS8686_write_SPI_2Byte(0, CTRL);
    }

	// Step 4: Set SEQEN in the config register
	// SDEF / BURSTEN / SEQEN / OSR[2:0] / STATUSEN / CRCEN
	//   0 	   1		 1	    0 00		 0 	       0
	cmd[0] = ADC_WRITE + ADC_REG_CONFIG;
	cmd[1] = SEQEN + BURSTEN; // + OSR_2 + BURSTEN;
	CTRL = (cmd[0] << 8) | cmd[1];
	ADS8686_write_SPI_2Byte(0, CTRL);

    /* Converter Start */
	ConvstPulse_Start();
	ProvideConvstPulseAndWait();

	rdData = ADS8686_ADC_Dummy(0, rebit);
}

void ADS8686_ConfigADC_SINGLE(unsigned char mCH)
{
    unsigned short CTRL;
    unsigned short rebit = 0x0000;
    unsigned char  cmd[2];
    unsigned short Range_CH_A1, Range_CH_B1, Range_CH_A2, Range_CH_B2;
    unsigned short LPF_CH;

    // Input range 설정 (모든 채널 동일하게 10V 범위 예시)
    unsigned char Range_bit = ((ADC_IN_RNG_10 << 6) | (ADC_IN_RNG_10 << 4) | (ADC_IN_RNG_10 << 2) | ADC_IN_RNG_10);
    Range_CH_A1 = ((ADC_WRITE + ADC_REG_RNG_A1) << 8) | Range_bit;
    Range_CH_B1 = ((ADC_WRITE + ADC_REG_RNG_B1) << 8) | Range_bit;
    Range_CH_A2 = ((ADC_WRITE + ADC_REG_RNG_A2) << 8) | Range_bit;
    Range_CH_B2 = ((ADC_WRITE + ADC_REG_RNG_B2) << 8) | Range_bit;

    LPF_CH = ((ADC_WRITE + ADC_REG_LPF_CONF) << 8) | LPF_39KHz;

    TI_CONVST_HIGH;

    ADS8686_write_SPI_2Byte(0, Range_CH_A1);
    ADS8686_write_SPI_2Byte(0, Range_CH_B1);
    ADS8686_write_SPI_2Byte(0, Range_CH_A2);
    ADS8686_write_SPI_2Byte(0, Range_CH_B2);
    ADS8686_write_SPI_2Byte(0, LPF_CH);

    unsigned short ssr_en = 1;   // 마지막 entry → ssr_en=1

    // CHA7 + CHB7만 등록
    cmd[0] = ADC_WRITE + ADC_REG_SEQ_STK_0 + ssr_en;
    cmd[1] = mCH + (0x10 * mCH);
    CTRL = (cmd[0] << 8) | cmd[1];
    ADS8686_write_SPI_2Byte(0, CTRL);

    // Step 4: Config 레지스터 - BURSTEN + SEQEN
    cmd[0] = ADC_WRITE + ADC_REG_CONFIG;
    cmd[1] = SEQEN + BURSTEN;
    CTRL = (cmd[0] << 8) | cmd[1];
    ADS8686_write_SPI_2Byte(0, CTRL);

    /* Converter Start */
    ConvstPulse_Start();
    ProvideConvstPulseAndWait();

    ADS8686_ADC_Dummy(0, rebit); // Dummy read
}

unsigned short ADS8686_ADC_SINGLE(unsigned char  dev_num, unsigned char ch)
{
	unsigned short rebit = 0x0000;
	unsigned short rdData_A, rdData_B;

	if(dev_num == 0)
	{
		ADS8686_ConfigADC_SINGLE(ch);
		ProvideConvstPulseAndWait();
		rdData_A = ADS8686_ADC_Transmit(0, rebit);
    	return rdData_A;
	}
	else
	{
		rdData_B = ADS8686_ADC_Transmit(0, rebit);
		return rdData_B;
	}
}

unsigned short ADS8686_ADC_ET(unsigned char  dev_num, unsigned char ch)
{
	static unsigned short rdData_B_saved = 0; 
    unsigned short rdData_A = 0;
    int cnt;

	if(dev_num == 0 && ch == 0)
    {
        ADS8686_ConfigADC();
        ProvideConvstPulseAndWait();
    }

    if(dev_num == 0)
    {
        TI_ADC_CS_LOW;

		delay_u(2);

        //Nop(); Nop(); 
		
        rdData_A = 0;

        for(cnt = 0; cnt < 16; cnt++)
        {   
            rdData_A <<= 1;

            UP_SPI_SCK_HIGH;

            delay_u(2); //Nop();

            if(UP_SPI_MISO) rdData_A |= 0x0001;

            UP_SPI_SCK_LOW;

            delay_u(2); //Nop();
        }

        rdData_B_saved = 0;

        for(cnt = 0; cnt < 16; cnt++)
        {   
            rdData_B_saved <<= 1;

            UP_SPI_SCK_HIGH;

            delay_u(2); //Nop();

            if(UP_SPI_MISO) rdData_B_saved |= 0x0001;

            UP_SPI_SCK_LOW;

            delay_u(2); //Nop();
        }

        delay_u(2); //Nop(); Nop(); 

        TI_ADC_CS_HIGH;

        return rdData_A; 
    }
    else
    {
        return rdData_B_saved;
    }
}

void X4022_TI_SYNC_VI(unsigned char cnt, unsigned char mCH)
{
	unsigned short Test_buffer;
	unsigned char loop, loop1;
	float Val_Offset;
	
	// ADC Measure using ADS8686 #1
	//printf("ADS8686 Burst Seq Mode\r\n");

	if(mCH > 12)			return;

	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop = 0; loop < cnt; loop++)
		{
		    if(mCH > 3){
				X4022_Expand_Ctr(mCH);
				CompData_CHA_S[loop] = ADS8686_ADC_SINGLE(0, 5); 
				CompData_CHB_S[loop] = ADS8686_ADC_SINGLE(1, 5); 
		   	}
			else{
				CompData_CHA_S[loop] = ADS8686_ADC_SINGLE(0, mCH); 
				CompData_CHB_S[loop] = ADS8686_ADC_SINGLE(1, mCH); 
			}
		}
		if(mCH > 3){
			Adc_loop_CHA_S[loop1] = AremoveMinMax3(cnt, 6); 
			Adc_loop_CHB_S[loop1] = BremoveMinMax3(cnt, 6); 
		}
		else{
			Adc_loop_CHA_S[loop1] = AremoveMinMax3(cnt, mCH+1); // PP1VX_ADV
			Adc_loop_CHB_S[loop1] = BremoveMinMax3(cnt, mCH+1); // PP1VX_ADC
		}
	}

	if(mCH == 0)
	{
		//////////////////////// VBAT_3V85_ADV //////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADV
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		//////////////////////// VBAT_3V85_ADC //////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFF * 5) * 596.9376 - 3; 
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 1)
	{
		//////////////////////////// PP1VX_ADV ///////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PP1VX_ADV
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);  //PP1VX_ADV
		/////////////////////////////////////////////// PP1VX_ADC ////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // PP1VX_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[1]) / 0x7FFF * 5) * 107.9; //110.9162;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 2)
	{
		///////////////////////////// PP1V2 V //////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V2 V
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		///////////////////////////////////////////// PP1V2 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V2 I
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFF * 5) * 5.7263;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 3)
	{	
		////////////////////////////// PP1V24 V /////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V24 V
		if(Test_buffer < 0x7FFF)			Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		else								Single_V_Val = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
		////////////////////////////////////////////// PP1V24 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V24 I
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[3]) / 0x7FFF * 5) * 103.2321;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH > 3)
	{
		const float Val_Offset_Table[9] = {
			141.927f,  // AB_DISPLAY_VSSEL_I_MEAS_P     // mCH = 4;
			383.333f,  // AB_DISPLAY_VDDEL_I_MEAS_P     // mCH = 5;
			0.453f,  // AB_DISPLAY_AVDDH1_I_MEAS_P    // mCH = 6;
			13.846f,  // AB_DISPLAY_AVDDH2_I_MEAS_P    // mCH = 7;
			0.483f,  // AB_DISPLAY_VGL1_I_MEAS_P      // mCH = 8;
			27.3f,  // AB_DISPLAY_VGL2_I_MEAS_P      // mCH = 9;
			0.001212,  // AB_DISPLAY_VGL3_I_MEAS_P      // mCH = 10;
			1.59f,  // AB_DISPLAY_VGH1_I_MEAS_P      // mCH = 11;
			1.286f   // AB_DISPLAY_VGH2_I_MEAS_P      // mCH = 12;
		}; 
	
		Val_Offset = Val_Offset_Table[mCH - 4];

		if(mCH == 4)
		{
			/////////////////////////////// VSSEL_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); // 
			Single_V_Val = (-1) * 2 *(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
			/////////////////////////////// VSSEL_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); // 
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 5)
		{
			/////////////////////////////// VDDEL_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); //
			Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			/////////////////////////////// VDDEL_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); //
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 6)
		{
			/////////////////////////////// AVDDH1_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); //
			Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			/////////////////////////////// AVDDH1_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); //
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 7)
		{
			/////////////////////////////// AVDDH2_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); //
			Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			/////////////////////////////// AVDDH2_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); //
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 8)
		{
			/////////////////////////////// VGL1_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); // 
			Single_V_Val = (-1) * 2 *(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
			/////////////////////////////// VGL1_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); // 
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 9)
		{
			/////////////////////////////// VGL2_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); // 
			Single_V_Val = (-1) * 2 *(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
			/////////////////////////////// VGL2_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); // 
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 10)
		{
			/////////////////////////////// VGL3_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); // 
			Single_V_Val = (-1) * 2 *(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
			/////////////////////////////// VGL3_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); // 
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 11)
		{
			/////////////////////////////// VGH1_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); // 
			Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			/////////////////////////////// VGLH_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); // 
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
		else if(mCH == 12)
		{
			/////////////////////////////// VGH2_V ////////////////////////////
			Test_buffer = AremoveMinMax4(cnt, 6); // 
			Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			/////////////////////////////// VGH2_I ////////////////////////////
			Test_buffer = BremoveMinMax4(cnt, 6); // 
			
			if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset;
			else 						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * Val_Offset;
		
			if(Single_I_Val < 0)		Single_I_Val = 0;
		}
	}
}

void ADS8686_Measure_X4022(unsigned char cnt, unsigned char mCH)
{
	unsigned short Test_buffer;
	unsigned char loop, loop1;
	unsigned short Temp_Value;
	float Val_Offset;
	unsigned char vi_index;

	// ADC Measure using ADS8686 #1
	//printf("ADS8686 Burst Seq Mode\r\n");

	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop = 0; loop < cnt; loop++)
		{
			CompData_CHA1[loop] = ADS8686_ADC_ET(0, 0); // VBAT_3V85_ADV
			CompData_CHB1[loop] = ADS8686_ADC_ET(1, 0); // VBAT_3V85_ADC

			CompData_CHA2[loop] = ADS8686_ADC_ET(0, 1); // PP1VX_ADV
			CompData_CHB2[loop] = ADS8686_ADC_ET(1, 1); // PP1VX_ADC

			CompData_CHA3[loop] = ADS8686_ADC_ET(0, 2); // PP1V2_ADV
			CompData_CHB3[loop] = ADS8686_ADC_ET(1, 2); // PP1V2_ADC

			CompData_CHA4[loop] = ADS8686_ADC_ET(0, 3); // PP1V24_ADV
			CompData_CHB4[loop] = ADS8686_ADC_ET(1, 3); // PP1V24_ADC
		}
		Adc_loop_CHA1[loop1] = AremoveMinMax1(cnt, 1); // VBAT_3V85_ADV
		Adc_loop_CHB1[loop1] = BremoveMinMax1(cnt, 1); // VBAT_3V85_ADC

		Adc_loop_CHA2[loop1] = AremoveMinMax1(cnt, 2); // PP1VX_ADV
		Adc_loop_CHB2[loop1] = BremoveMinMax1(cnt, 2); // PP1VX_ADC

		Adc_loop_CHA3[loop1] = AremoveMinMax1(cnt, 3); // PP1V2_ADV
		Adc_loop_CHB3[loop1] = BremoveMinMax1(cnt, 3); // PP1V2_ADC

		Adc_loop_CHA4[loop1] = AremoveMinMax1(cnt, 4); // PP1V24_ADV
		Adc_loop_CHB4[loop1] = BremoveMinMax1(cnt, 4); // PP1V24_ADC
	}

	if(mCH > 3)
	{	
		X4022_Expand_Ctr(mCH - 4);
		for(loop1 = 0; loop1 < cnt; loop1++)
		{
			for(loop = 0; loop < cnt; loop++)
			{
				CompData_CHA9[loop] = ADS8686_ADC_SINGLE(0, 5); // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHB9[loop] = ADS8686_ADC_SINGLE(1, 5); // VGL_I_ADC		
			}
			Adc_loop_CHA9[loop1] = AremoveMinMax1(cnt, 9); // PNVAR_PMIC_DISPLAY_VGL_O
			Adc_loop_CHB9[loop1] = BremoveMinMax1(cnt, 9); // VGL_I_ADC
		}
	}

	//////////////////////// VBAT_3V85_ADV //////////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 1); // VBAT_3V85_ADV
	VI_Value[0] = (((float)Test_buffer / 32768) * 5.0);
#if AD_Debug
	printf("VBAT V : %fV %d \r\n", VI_Value[0], Test_buffer);
#endif
	////////////////////////////////////// VBAT_3V85_ADC //////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 1); // VBAT_3V85_ADC
	if(Test_buffer < 0x7FFF)		VI_Value[1] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFF * 5) * 596.9376 - 3; // 240909 pty
	else		VI_Value[1] = 0;
	if(VI_Value[1] < 0)	VI_Value[1] = 0;
#if AD_Debug
	printf("VBAT I  : %fmA %d \r\n", VI_Value[1], Test_buffer);
#endif
	//////////////////////////// PP1VX_ADV ///////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 2); // PP1VX_ADV
	VI_Value[2] = (((float)Test_buffer / 32768) * 5.0);	 //PP1VX_ADV
#if AD_Debug
	printf("PP1VX V  : %fV %d \r\n", VI_Value[2], Test_buffer);
#endif
	/////////////////////////////////////////////// PP1VX_ADC ////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 2); // PP1VX_ADC
	if(Test_buffer < 0x7FFF)		VI_Value[3] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[1]) / 0x7FFF * 5) * 107.9; //110.9162;
	else		VI_Value[3] = 0;
	if(VI_Value[3] < 0)	VI_Value[3] = 0;
#if AD_Debug
	printf("PP1VX I : %fmA %d \r\n", VI_Value[3], Test_buffer);
#endif
	///////////////////////////// PP1V2 V //////////////////////////////
	Test_buffer = AremoveMinMax2(cnt, 3); //PP1V2 V
	VI_Value[4] = (((float)Test_buffer / 32768) * 5.0);
#if AD_Debug
	printf("PP1V2 V : %fV %d \r\n", VI_Value[4], Test_buffer);
#endif
	///////////////////////////////////////////// PP1V2 I ////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 3); //PP1V2 I
	if(Test_buffer < 0x7FFF)	VI_Value[5] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFF * 5) * 5.7263;
	else		VI_Value[5] = 0;
	if(VI_Value[5] < 0)	VI_Value[5] = 0;
#if AD_Debug
	printf("PP1V2 I : %fmA %d \r\n", VI_Value[5], Test_buffer);
#endif
	////////////////////////////// PP1V24 V /////////////////////////////
	Test_buffer = AremoveMinMax2(cnt, 4); //PP1V24 V
	if(Test_buffer < 0x7FFF)		VI_Value[6] = (((float)Test_buffer / 32768) * 5.0);
	else		VI_Value[6] = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
#if AD_Debug
	printf("PP1V24 V : %fV %d \r\n", VI_Value[6], Test_buffer);
#endif
	////////////////////////////////////////////// PP1V24 I ////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 4); //PP1V24 I
	if(Test_buffer < 0x7FFF)		VI_Value[7] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[3]) / 0x7FFF * 5) * 103.2321;
	else		VI_Value[7] = 0;
	if(VI_Value[7] < 0)	VI_Value[7] = 0;
#if AD_Debug
	printf("PP1V24 I : %fmA %d \r\n", VI_Value[7], Test_buffer);
#endif
	if(mCH > 3)
	{
		const float Val_Offset_Table[9] = {
			1.0f,  // AB_DISPLAY_VSSEL_I_MEAS_P 	// mCH = 4
			1.0f,  // AB_DISPLAY_VDDEL_I_MEAS_P 	// mCH = 5
			1.0f,  // AB_DISPLAY_AVDDH1_I_MEAS_P	// mCH = 6
			1.0f,  // AB_DISPLAY_AVDDH2_I_MEAS_P	// mCH = 7
			1.0f,  // AB_DISPLAY_VGL1_I_MEAS_P		// mCH = 8
			1.0f,  // AB_DISPLAY_VGL2_I_MEAS_P		// mCH = 9
			1.0f,  // AB_DISPLAY_VGL3_I_MEAS_P		// mCH = 10
			1.0f,  // AB_DISPLAY_VGH1_I_MEAS_P		// mCH = 11
			1.0f   // AB_DISPLAY_VGH2_I_MEAS_P		// mCH = 12
		};
	
		if(mCH > 12)	return;
		Val_Offset = Val_Offset_Table[mCH - 4];
	
		/////////////////////////////// AVDDH_O ////////////////////////////
		Test_buffer = AremoveMinMax2(cnt, 9); // PP6V8_PMIC_DISPLAY_AVDDH_O
		Single_V_Val = (((float)Test_buffer / 32768.0f) * 5.0f);
	
		/////////////////////////////// AVDDH_I_ADC ////////////////////////
		Test_buffer = BremoveMinMax2(cnt, 9); // AVDDH_I_ADC
	
		if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)Test_buffer) / 0x7FFF * 5.0f) * Val_Offset;
		else						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0f) * Val_Offset;
	
		if(Single_I_Val < 0)		Single_I_Val = 0;

		vi_index = 8 + ((mCH - 4) * 2);
	
		VI_Value[vi_index]	   = Single_V_Val;
		VI_Value[vi_index + 1] = Single_I_Val;
	}
}

void ADS8686_Measure_D99X(unsigned char cnt)
{
	unsigned short Test_buffer;
	unsigned char loop, loop1;
	unsigned short Temp_Value;

#if Debug_En
	memset(ETInfo.ZeroCalADC_mA, 0, sizeof(ETInfo.ZeroCalADC_mA));
	ETInfo.ZeroCalADC_Vssel_mA = 0;			
	ETInfo.ZeroCalADC_Vssel_uA = 0;
#endif

	// ADC Measure using ADS8686 #1
	//printf("ADS8686 Burst Seq Mode\r\n");
	if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022){;;;} // skip @ D970
	else
	{
		VGL_Expand_Ctr(0x57); // VGLL_EN 
	}

	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop = 0; loop < cnt; loop++)
		{
			CompData_CHA1[loop] = ADS8686_ADC_ET(0, 0); // VBAT_3V85_ADV
			CompData_CHB1[loop] = ADS8686_ADC_ET(1, 0); // VBAT_3V85_ADC

			CompData_CHA2[loop] = ADS8686_ADC_ET(0, 1); // PP1VX_ADV
			CompData_CHB2[loop] = ADS8686_ADC_ET(1, 1); // PP1VX_ADC

			CompData_CHA3[loop] = ADS8686_ADC_ET(0, 2); // PP1V2_ADV
			CompData_CHB3[loop] = ADS8686_ADC_ET(1, 2); // PP1V2_ADC

			CompData_CHA4[loop] = ADS8686_ADC_ET(0, 3); // PP1V24_ADV
			CompData_CHB4[loop] = ADS8686_ADC_ET(1, 3); // PP1V24_ADC

			CompData_CHA5[loop] = ADS8686_ADC_ET(0, 4); // PNVAR_PMIC_DISPLAY_VSSEL_O
			CompData_CHB5[loop] = ADS8686_ADC_ET(1, 4); // VSSEL_I_ADC

			CompData_CHA6[loop] = ADS8686_ADC_ET(0, 5); // PP6V8_PMIC_DISPLAY_AVDDH_O
			CompData_CHB6[loop] = ADS8686_ADC_ET(1, 5); // AVDDH_I_ADC

			CompData_CHA7[loop] = ADS8686_ADC_ET(0, 6); // PNVAR_PMIC_DISPLAY_VGL_O
			CompData_CHB7[loop] = ADS8686_ADC_ET(1, 6); // VGL_I_ADC

			CompData_CHA8[loop] = ADS8686_ADC_ET(0, 7); // PP2V8_DISPLAY_VDDEL
			CompData_CHB8[loop] = ADS8686_ADC_ET(1, 7); // N.C
		}
		Adc_loop_CHA1[loop1] = AremoveMinMax1(cnt, 1); // VBAT_3V85_ADV
		Adc_loop_CHB1[loop1] = BremoveMinMax1(cnt, 1); // VBAT_3V85_ADC

		Adc_loop_CHA2[loop1] = AremoveMinMax1(cnt, 2); // PP1VX_ADV
		Adc_loop_CHB2[loop1] = BremoveMinMax1(cnt, 2); // PP1VX_ADC

		Adc_loop_CHA3[loop1] = AremoveMinMax1(cnt, 3); // PP1V2_ADV
		Adc_loop_CHB3[loop1] = BremoveMinMax1(cnt, 3); // PP1V2_ADC

		Adc_loop_CHA4[loop1] = AremoveMinMax1(cnt, 4); // PP1V24_ADV
		Adc_loop_CHB4[loop1] = BremoveMinMax1(cnt, 4); // PP1V24_ADC

		Adc_loop_CHA5[loop1] = AremoveMinMax1(cnt, 5); // PNVAR_PMIC_DISPLAY_VSSEL_O
		Adc_loop_CHB5[loop1] = BremoveMinMax1(cnt, 5); // VSSEL_I_ADC

		Adc_loop_CHA6[loop1] = AremoveMinMax1(cnt, 6); // PP6V8_PMIC_DISPLAY_AVDDH_O
		Adc_loop_CHB6[loop1] = BremoveMinMax1(cnt, 6); // AVDDH_I_ADC

		Adc_loop_CHA7[loop1] = AremoveMinMax1(cnt, 7); // PNVAR_PMIC_DISPLAY_VGL_O
		Adc_loop_CHB7[loop1] = BremoveMinMax1(cnt, 7); // VGL_I_ADC

		Adc_loop_CHA8[loop1] = AremoveMinMax1(cnt, 8); // PP2V8_DISPLAY_VDDEL
		Adc_loop_CHB8[loop1] = BremoveMinMax1(cnt, 8); // N.C
	}

	if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022){;;;} // skip @ D970
	else
	{	
		VGL_Expand_Ctr(0x4F); // VGLO_EN	
		for(loop1 = 0; loop1 < cnt; loop1++)
		{
			for(loop = 0; loop < cnt; loop++)
			{
				CompData_CHA9[loop] = ADS8686_ADC_SINGLE(0, 6); // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHB9[loop] = ADS8686_ADC_SINGLE(1, 6); // VGL_I_ADC		
			}
			Adc_loop_CHA9[loop1] = AremoveMinMax1(cnt, 9); // PNVAR_PMIC_DISPLAY_VGL_O
			Adc_loop_CHB9[loop1] = BremoveMinMax1(cnt, 9); // VGL_I_ADC
		}
	}

	//////////////////////// VBAT_3V85_ADV //////////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 1); // VBAT_3V85_ADV
	VI_Value[0] = (((float)Test_buffer / 32768) * 5.0);
#if AD_Debug
	printf("VBAT V : %fV %d \r\n", VI_Value[0], Test_buffer);
#endif
	////////////////////////////////////// VBAT_3V85_ADC //////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 1); // VBAT_3V85_ADC
	if(Test_buffer < 0x7FFF)		VI_Value[1] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFF * 5) * 596.9376 - 3; // 240909 pty
	else		VI_Value[1] = 0;
	if(VI_Value[1] < 0)	VI_Value[1] = 0;
#if AD_Debug
	printf("VBAT I  : %fmA %d \r\n", VI_Value[1], Test_buffer);
#endif
	//////////////////////////// PP1VX_ADV ///////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 2); // PP1VX_ADV
	VI_Value[2] = (((float)Test_buffer / 32768) * 5.0);	 //PP1VX_ADV
#if AD_Debug
	printf("PP1VX V  : %fV %d \r\n", VI_Value[2], Test_buffer);
#endif
	/////////////////////////////////////////////// PP1VX_ADC ////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 2); // PP1VX_ADC
	if(Test_buffer < 0x7FFF)		VI_Value[3] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[1]) / 0x7FFF * 5) * 107.9; //110.9162;
	else		VI_Value[3] = 0;
	if(VI_Value[3] < 0)	VI_Value[3] = 0;
#if AD_Debug
	printf("PP1VX I : %fmA %d \r\n", VI_Value[3], Test_buffer);
#endif
	///////////////////////////// PP1V2 V //////////////////////////////
	Test_buffer = AremoveMinMax2(cnt, 3); //PP1V2 V
	VI_Value[4] = (((float)Test_buffer / 32768) * 5.0);
#if AD_Debug
	printf("PP1V2 V : %fV %d \r\n", VI_Value[4], Test_buffer);
#endif
	///////////////////////////////////////////// PP1V2 I ////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 3); //PP1V2 I
	if(Test_buffer < 0x7FFF)	VI_Value[5] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFF * 5) * 5.7263;
	else		VI_Value[5] = 0;
	if(VI_Value[5] < 0)	VI_Value[5] = 0;
#if AD_Debug
	printf("PP1V2 I : %fmA %d \r\n", VI_Value[5], Test_buffer);
#endif
	////////////////////////////// PP1V24 V /////////////////////////////
	Test_buffer = AremoveMinMax2(cnt, 4); //PP1V24 V
	if(Test_buffer < 0x7FFF)		VI_Value[6] = (((float)Test_buffer / 32768) * 5.0);
	else		VI_Value[6] = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
#if AD_Debug
	printf("PP1V24 V : %fV %d \r\n", VI_Value[6], Test_buffer);
#endif
	////////////////////////////////////////////// PP1V24 I ////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 4); //PP1V24 I
	if(Test_buffer < 0x7FFF)		VI_Value[7] = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[3]) / 0x7FFF * 5) * 103.2321;
	else		VI_Value[7] = 0;
	if(VI_Value[7] < 0)	VI_Value[7] = 0;
#if AD_Debug
	printf("PP1V24 I : %fmA %d \r\n", VI_Value[7], Test_buffer);
#endif
	////////////////////////////// VSSEL V //////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 5); // PNVAR_PMIC_DISPLAY_VSSEL_O
	if(Test_buffer > 0x3FF)		VI_Value[8] = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);	//VSSEL V
	else		VI_Value[8] = 0;
#if AD_Debug
	printf("VSSEL V: %fV %d \r\n", VI_Value[8], Test_buffer);
#endif
	/////////////////////////////////////////// VSSEL_I_ADC ///////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 5);  // VSSEL_I_ADC
	if(I_VSSEL_RANGE == 1) // mA Range
	{
		if(ETInfo.ZeroCalADC_Vssel_mA < 0x7FFF)
		{
			if(Test_buffer < 0x7FFF)	VI_Value[9] = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_mA) / 0x7FFF * 5) * 82.1925 * 1.6; // 260403
			else						VI_Value[9] = (((float)(0xFFFF - Test_buffer)  - ETInfo.ZeroCalADC_Vssel_mA) / 0x7FFF * 5) * 82.1925 * 1.6;
		}
		else
		{
			if(Test_buffer < 0x7FFF)	VI_Value[9] = (((float)(Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_mA)) / 0x7FFF * 5) * 82.1925 * 1.6;
			else						VI_Value[9] = (((float)(0xFFFF - Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_mA)) / 0x7FFF * 5) * 82.1925 * 1.6;
		}
		if(VI_Value[9] < 0) 			VI_Value[9] = 0;
	}
	else // uA Range
	{
		if(ETInfo.ZeroCalADC_Vssel_uA < 0x7FFF)
		{
			if(Test_buffer < 0x7F00)	VI_Value[9] = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFF * 5) * 0.0413959595959;
			else						VI_Value[9] = (((float)(0xFFFF - Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFF * 5) * 0.0413959595959;
		}
		else
		{
			if(Test_buffer < 0x7F00)	VI_Value[9] = (((float)(Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_uA)) / 0x7FFF * 5) * 0.0413959595959;
			else						VI_Value[9] = (((float)(0xFFFF - Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_uA)) / 0x7FFF * 5) * 0.0413959595959;
		}
		if(VI_Value[9] < 0) 						VI_Value[9] = 0;
	}
#if AD_Debug
	printf("VSSEL I : %fmA %d \r\n", VI_Value[9], Test_buffer);
#endif
	/////////////////////////////// AVDDH_O ////////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 6); // PP6V8_PMIC_DISPLAY_AVDDH_O
	VI_Value[10] = (((float)Test_buffer / 32768) * 5.0);	//// PP6V8_PMIC_DISPLAY_AVDDH_O
#if AD_Debug
	printf("AVDDH V: %fV %d \r\n", VI_Value[10], Test_buffer);
#endif
	/////////////////////////////////////////// AVDDH_I_ADC //////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 6); //AVDDH_I_ADC
	if(Test_buffer < 0x7FFF)	VI_Value[11] = (((float)(Test_buffer)) / 0x7FFF * 5) * 68.3306318140023643;
	else 	   					VI_Value[11] = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 68.3306318140023643;
	if(VI_Value[11] < 0)			VI_Value[11] = 0;
#if AD_Debug
	printf("AVDDH I : %fmA %d \r\n", VI_Value[11], Test_buffer);
#endif
	///////////////////////////////// VGL_O ////////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 7); // PNVAR_PMIC_DISPLAY_VGL_O
	if(Test_buffer > 0x3FF)		VI_Value[12] = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0) * 2;	//PNVAR_PMIC_DISPLAY_VGL_O
	else		VI_Value[12] = 0;
#if AD_Debug
	printf("VGLL V: %fV %d \r\n", VI_Value[12], Test_buffer);
#endif
	//////////////////////////////////////////// VGL_I_ADC //////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 7); // VGL_I_ADC
	if(Test_buffer < 0x7FFF)		VI_Value[13] = (((float)(Test_buffer)) / 0x7FFF * 5) * 12.0922;
	else 	   						VI_Value[13] = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 12.0922;

	if(VI_Value[13] < 0)			VI_Value[13] = 0;
#if AD_Debug
	printf("VGLL I : %fmA %d \r\n", VI_Value[13], Test_buffer);
#endif
	////////////////////////////// VDDEL V /////////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 8); //PP2V8_DISPLAY_VDDEL
	VI_Value[14] = (((float)Test_buffer / 32768) * 5.0);
#if AD_Debug
	printf("VDDEL V: %fV %d \r\n", VI_Value[14], Test_buffer);
#endif
	VI_Value[15] = 0;
	///////////////////////////////// VGLO ////////////////////////////
	Test_buffer =  AremoveMinMax2(cnt, 9); // DISPLAY_VGLO
	if(Test_buffer > 0x3FF)		VI_Value[16] = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0) * 2;	//PNVAR_PMIC_DISPLAY_VGL_O
	else		VI_Value[16] = 0;
#if AD_Debug	
	printf("VGLO V: %fV %d \r\n", VI_Value[16], Test_buffer);
#endif	
	//////////////////////////////////////////// VGLO_I_ADC //////////////////////////////////////////////////
	Test_buffer = BremoveMinMax2(cnt, 9); // VGLO_I_ADC
	if(Test_buffer < 0x7FFF)		VI_Value[17] = (((float)(Test_buffer)) / 0x7FFF * 5) * 12.0922;
	else 	   						VI_Value[17] = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 12.0922;
	if(VI_Value[13] < 0)			VI_Value[17] = 0;
#if AD_Debug	
	printf("VGLO I : %fmA %d \r\n", VI_Value[17], Test_buffer);
#endif	

}

void ADS8686_RE_AUTO_VI(unsigned char cnt, unsigned char mCH)
{
	unsigned short Test_buffer;
	unsigned char loop, loop1;
	
	// ADC Measure using ADS8686 #1
	//printf("ADS8686 Burst Seq Mode\r\n");
	if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022){;;;} // skip @ D970
	else
	{
		VGL_Expand_Ctr(0x57); // VGLL_EN 
	}
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop = 0; loop < cnt; loop++)
		{
			CompData_CHA_S[loop] = ADS8686_ADC_SINGLE(0, mCH); // PNVAR_PMIC_DISPLAY_VGL_O
			CompData_CHB_S[loop] = ADS8686_ADC_SINGLE(1, mCH); // VGL_I_ADC	
		}
		Adc_loop_CHA_S[loop1] = AremoveMinMax3(cnt, mCH+1); // PP1VX_ADV
		Adc_loop_CHB_S[loop1] = BremoveMinMax3(cnt, mCH+1); // PP1VX_ADC
	}
	
	if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022){;;;} // skip @ D970
	else
	{	
		VGL_Expand_Ctr(0x4F); // VGLO_EN	
		for(loop1 = 0; loop1 < cnt; loop1++)
		{
			for(loop = 0; loop < cnt; loop++)
			{
				CompData_CHA9[loop] = ADS8686_ADC_SINGLE(0, 6); // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHB9[loop] = ADS8686_ADC_SINGLE(1, 6); // VGL_I_ADC		
			}
			Adc_loop_CHA9[loop1] = AremoveMinMax1(cnt, 9); // PNVAR_PMIC_DISPLAY_VGL_O
			Adc_loop_CHB9[loop1] = BremoveMinMax1(cnt, 9); // VGL_I_ADC
		}
	}

	if(mCH == 0)
	{
		//////////////////////// VBAT_3V85_ADV //////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADV
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		//////////////////////// VBAT_3V85_ADC //////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFF * 5) * 596.9376 - 3; 
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 1)
	{
		//////////////////////////// PP1VX_ADV ///////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PP1VX_ADV
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);  //PP1VX_ADV
		/////////////////////////////////////////////// PP1VX_ADC ////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // PP1VX_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[1]) / 0x7FFF * 5) * 107.9; //110.9162;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 2)
	{
		///////////////////////////// PP1V2 V //////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V2 V
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		///////////////////////////////////////////// PP1V2 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V2 I
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFF * 5) * 5.7263;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 3)
	{	
		////////////////////////////// PP1V24 V /////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V24 V
		if(Test_buffer < 0x7FFF)			Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		else								Single_V_Val = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
		////////////////////////////////////////////// PP1V24 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V24 I
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[3]) / 0x7FFF * 5) * 103.2321;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 4)
	{	
		////////////////////////////// VSSEL V //////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PNVAR_PMIC_DISPLAY_VSSEL_O
		if(Test_buffer > 0x3FF)				Single_V_Val = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0); //VSSEL V
		else								Single_V_Val = 0;
		/////////////////////////////////////////// VSSEL_I_ADC ///////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1);  // VSSEL_I_ADC
		if(I_VSSEL_RANGE == 1) // mA Range
		{
			if(ETInfo.ZeroCalADC_Vssel_mA < 0x7FFF)
			{
				if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_mA) / 0x7FFF * 5) * 82.1925 * 1.6; // 260403;
				else						Single_I_Val = (((float)(0xFFFF - Test_buffer)  - ETInfo.ZeroCalADC_Vssel_mA) / 0x7FFF * 5) * 82.1925 * 1.6;
			}
			else
			{
				if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)(Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_mA)) / 0x7FFF * 5) * 82.1925 * 1.6;
				else						Single_I_Val = (((float)(0xFFFF - Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_mA)) / 0x7FFF * 5) * 82.1925 * 1.6;
			}
			if(Single_I_Val < 0) 			Single_I_Val = 0;
		}
		else // uA Range
		{
			if(ETInfo.ZeroCalADC_Vssel_uA < 0x7FFF)
			{
				if(Test_buffer < 0x7F00)	Single_I_Val = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFF * 5) * 0.0413959595959;
				else						Single_I_Val = (((float)(0xFFFF - Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFF * 5) * 0.0413959595959;
			}
			else
			{
				if(Test_buffer < 0x7F00)	Single_I_Val = (((float)(Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_uA)) / 0x7FFF * 5) * 0.0413959595959;
				else						Single_I_Val = (((float)(0xFFFF - Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_uA)) / 0x7FFF * 5) * 0.0413959595959;
			}
			if(Single_I_Val < 0) 						Single_I_Val = 0;
		}
	}
	else if(mCH == 5)
	{	
		/////////////////////////////// AVDDH_O ////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PP6V8_PMIC_DISPLAY_AVDDH_O
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);	//// PP6V8_PMIC_DISPLAY_AVDDH_O
		/////////////////////////////////////////// AVDDH_I_ADC //////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //AVDDH_I_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * 68.3306318140023643;
		else								Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 68.3306318140023643;
		if(Single_I_Val < 0)				Single_I_Val = 0;
	}
	else if(mCH == 6)
	{		
		///////////////////////////////// VGL_O ////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PNVAR_PMIC_DISPLAY_VGL_O
		if(Test_buffer > 0x3FF)				Single_V_Val = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0) * 2;	//PNVAR_PMIC_DISPLAY_VGL_O
		else								Single_V_Val = 0;
		//////////////////////////////////////////// VGL_I_ADC //////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // VGL_I_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * 12.0922;
		else								Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 12.0922;
		if(Single_I_Val < 0)				Single_I_Val = 0;
	}
	else if(mCH == 7)
	{		
		////////////////////////////// VDDEL V /////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); //PP2V8_DISPLAY_VDDEL
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		Single_I_Val = 0;
	}
	else if(mCH == 8)
	{
		///////////////////////////////// VGLO ////////////////////////////
		Test_buffer =  AremoveMinMax2(cnt, mCH+1); // DISPLAY_VGLO
		if(Test_buffer > 0x3FF)				Single_V_Val = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0) * 2;	//PNVAR_PMIC_DISPLAY_VGL_O
		else								Single_V_Val = 0;
		//////////////////////////////////////////// VGLO_I_ADC //////////////////////////////////////////////////
		Test_buffer = BremoveMinMax2(cnt, mCH+1); // VGLO_I_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * 12.0922;
		else								Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 12.0922;
		if(Single_I_Val < 0)			    Single_I_Val = 0;
	}
}


void ADS8686_RE_AUTO_VI_X4022(unsigned char cnt, unsigned char mCH)
{
	unsigned short Test_buffer;
	unsigned char loop, loop1;
	float Val_Offset;
	unsigned char vi_index;
	
	// ADC Measure using ADS8686 #1
	//printf("ADS8686 Burst Seq Mode\r\n");

	//if(mCH > 12)	return;

	if(mCH <= 3)
	{
		for(loop1 = 0; loop1 < cnt; loop1++)
		{
			for(loop = 0; loop < cnt; loop++)
			{
				CompData_CHA_S[loop] = ADS8686_ADC_SINGLE(0, mCH); 
				CompData_CHB_S[loop] = ADS8686_ADC_SINGLE(1, mCH);
			}
			Adc_loop_CHA_S[loop1] = AremoveMinMax3(cnt, mCH+1); 
			Adc_loop_CHB_S[loop1] = BremoveMinMax3(cnt, mCH+1);
		}
	}
	else if(mCH >= 4)
	{
		X4022_Expand_Ctr(mCH);
		
		for(loop1 = 0; loop1 < cnt; loop1++)
		{
			for(loop = 0; loop < cnt; loop++)
			{
				//CompData_CHA9[loop] = ADS8686_ADC_SINGLE(0, 4); 
				//CompData_CHB9[loop] = ADS8686_ADC_SINGLE(1, 4);
				//CompData_CHA9[loop] = ADS8686_ADC_SINGLE(0, 5); 
				//CompData_CHB9[loop] = ADS8686_ADC_SINGLE(1, 5);
				CompData_CHA_S[loop] = ADS8686_ADC_SINGLE(0, 5); 
				CompData_CHB_S[loop] = ADS8686_ADC_SINGLE(1, 5);
			}
			//Adc_loop_CHA9[loop1] = AremoveMinMax1(cnt, 9); 
			//Adc_loop_CHB9[loop1] = BremoveMinMax1(cnt, 9); 
			Adc_loop_CHA_S[loop1] = AremoveMinMax3(cnt, mCH+1); 
			Adc_loop_CHB_S[loop1] = BremoveMinMax3(cnt, mCH+1);
		}
	}

	if(mCH == 0)
	{
		//////////////////////// VBAT_3V85_ADV //////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADV
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		//////////////////////// VBAT_3V85_ADC //////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFF * 5) * 596.9376 - 3; 
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 1)
	{
		//////////////////////////// PP1VX_ADV ///////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PP1VX_ADV
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);  //PP1VX_ADV
		/////////////////////////////////////////////// PP1VX_ADC ////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // PP1VX_ADC
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[1]) / 0x7FFF * 5) * 107.9; //110.9162;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 2)
	{
		///////////////////////////// PP1V2 V //////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V2 V
		Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		///////////////////////////////////////////// PP1V2 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V2 I
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFF * 5) * 5.7263;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}
	else if(mCH == 3)
	{	
		////////////////////////////// PP1V24 V /////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V24 V
		if(Test_buffer < 0x7FFF)			Single_V_Val = (((float)Test_buffer / 32768) * 5.0);
		else								Single_V_Val = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
		////////////////////////////////////////////// PP1V24 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V24 I
		if(Test_buffer < 0x7FFF)			Single_I_Val = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[3]) / 0x7FFF * 5) * 103.2321;
		else								Single_I_Val = 0;
		if(Single_I_Val < 0) Single_I_Val = 0;
	}

#if 1	
	else if(mCH > 3)
	{
		const float Val_Offset_Table[9] = {
			1.0f,  // AB_DISPLAY_VSSEL_I_MEAS_P 	// mCH = 4
			1.0f,  // AB_DISPLAY_VDDEL_I_MEAS_P 	// mCH = 5
			1.0f,  // AB_DISPLAY_AVDDH1_I_MEAS_P	// mCH = 6
			1.0f,  // AB_DISPLAY_AVDDH2_I_MEAS_P	// mCH = 7
			1.0f,  // AB_DISPLAY_VGL1_I_MEAS_P		// mCH = 8
			1.0f,  // AB_DISPLAY_VGL2_I_MEAS_P		// mCH = 9
			1.0f,  // AB_DISPLAY_VGL3_I_MEAS_P		// mCH = 10
			1.0f,  // AB_DISPLAY_VGH1_I_MEAS_P		// mCH = 11
			1.0f   // AB_DISPLAY_VGH2_I_MEAS_P		// mCH = 12
		};

		if(mCH == 4)
		{
			////////////////////////////// VSSEL V /////////////////////////////
			//Test_buffer = AremoveMinMax2(cnt, 9); //VSSEL V
			Test_buffer =  AremoveMinMax4(cnt, mCH+1);
			if(Test_buffer > 0x3FF) 	Single_V_Val = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0); //VSSEL V
			else						Single_V_Val = 0;

			////////////////////////////////////////////// VSSEL I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //VSSEL I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[0];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[0];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
		else if(mCH == 5)
		{
			///////////////////////////// VDDEL V /////////////////////////////
			//Test_buffer = AremoveMinMax2(cnt, 9); //VDDEL V
			Test_buffer =  AremoveMinMax4(cnt, mCH+1);
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// VDDEL I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //VDDEL I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[1];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[1];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
#if 0
		else if(mCH == 6)
		{
			////////////////////////////// AVDDH1 V /////////////////////////////
			Test_buffer = AremoveMinMax2(cnt, 9); //AVDDH1 V
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// AVDDH1 I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //AVDDH1 I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[2];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[2];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
		else if(mCH == 7)
		{
			////////////////////////////// AVDDH2 V /////////////////////////////
			Test_buffer = AremoveMinMax2(cnt, 9); //AVDDH2 V
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// AVDDH2 I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //AVDDH2 I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[3];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[3];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
		else if(mCH == 8)
		{
			////////////////////////////// VGL1 V /////////////////////////////
			Test_buffer = AremoveMinMax2(cnt, 9); //VGL1 V
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (-1)*(((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// VGL1 I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //VGL1 I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[4];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[4];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
		else if(mCH == 9)
		{
			////////////////////////////// VGL2 V /////////////////////////////
			Test_buffer = AremoveMinMax2(cnt, 9); //VGL2 V
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (-1)*(((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// VGL2 I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //VGL2 I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[5];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[5];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
		else if(mCH == 10)
		{
			////////////////////////////// VGL3 V /////////////////////////////
			Test_buffer = AremoveMinMax2(cnt, 9); //VGL3 V
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (-1)*(((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// VGL3 I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //VGL3 I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[6];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[6];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
		else if(mCH == 11)
		{
			////////////////////////////// VGH1 V /////////////////////////////
			Test_buffer = AremoveMinMax2(cnt, 9); //VGH1 V
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// VGH1 I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //VGH1 I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[7];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[7];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
		else if(mCH == 12)
		{
			////////////////////////////// VGH2 V /////////////////////////////
			Test_buffer = AremoveMinMax2(cnt, 9); //VGH2 V
			if(Test_buffer < 0x7FFF)		Single_V_Val = 2 * (((float)Test_buffer / 32768) * 5.0);
			else							Single_V_Val = 0;

			////////////////////////////////////////////// VGH2 I ////////////////////////////////////////////////
			Test_buffer = BremoveMinMax2(cnt, 9); //VGH2 I
			if(Test_buffer < 0x7FFF)		Single_I_Val = (((float)(Test_buffer)) / 0x7FFF * 5) * Val_Offset_Table[8];
			else							Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0) * Val_Offset_Table[8];
			if(Single_I_Val < 0) Single_I_Val = 0;
		}
#endif
		//vi_index = 8 + ((mCH - 4) * 2);
	
		//VI_Value[vi_index]	   = Single_V_Val;
		//VI_Value[vi_index + 1] = Single_I_Val;
	}
#endif
#if 0	
		Val_Offset = Val_Offset_Table[mCH - 4];
	
		/////////////////////////////// AVDDH_O ////////////////////////////
		Test_buffer = AremoveMinMax2(cnt, 9); // PP6V8_PMIC_DISPLAY_AVDDH_O
		if(Test_buffer < 0x7FFF)			Single_V_Val = (((float)(Test_buffer * 2) / 32768) * 5.0);
		else								Single_V_Val = (-1)*((((float)(0xFFFF - Test_buffer) * 2) / 32768) * 5.0);
		
		/////////////////////////////// AVDDH_I_ADC ////////////////////////
		Test_buffer = BremoveMinMax2(cnt, 9); // AVDDH_I_ADC
	
		if(Test_buffer < 0x7FFF)	Single_I_Val = (((float)Test_buffer) / 0x7FFF * 5.0f) * Val_Offset;
		else						Single_I_Val = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5.0f) * Val_Offset;
	
		if(Single_I_Val < 0)		Single_I_Val = 0;

		vi_index = 8 + ((mCH - 4) * 2);
	
		VI_Value[vi_index]	   = Single_V_Val;
		VI_Value[vi_index + 1] = Single_I_Val;

	}
#endif	
}


void ADS8686_HW_LIMIT_VI(unsigned char cnt, unsigned char mCH)
{
	unsigned short Test_buffer;
	unsigned char loop, loop1;
	
	// ADC Measure using ADS8686 #1
	//printf("ADS8686 Burst Seq Mode\r\n");
	if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022){;;;} // skip @ D970
	else
	{
		VGL_Expand_Ctr(0x57); // VGLL_EN 
	}
	for(loop1 = 0; loop1 < cnt; loop1++)
	{
		for(loop = 0; loop < cnt; loop++)
		{
			CompData_CHA_S[loop] = ADS8686_ADC_SINGLE(0, mCH); // PNVAR_PMIC_DISPLAY_VGL_O
			CompData_CHB_S[loop] = ADS8686_ADC_SINGLE(1, mCH); // VGL_I_ADC 
		}
		Adc_loop_CHA_S[loop1] = AremoveMinMax3(cnt, mCH+1); // PP1VX_ADV
		Adc_loop_CHB_S[loop1] = BremoveMinMax3(cnt, mCH+1); // PP1VX_ADC
	}
	if(PocbSetting.gm_MODEL_NAME == D970_OB || PocbSetting.gm_MODEL_NAME == X4022){;;;} // skip @ D970
	else
	{	
		VGL_Expand_Ctr(0x4F); // VGLO_EN	
		for(loop1 = 0; loop1 < cnt; loop1++)
		{
			for(loop = 0; loop < cnt; loop++)
			{
				CompData_CHA9[loop] = ADS8686_ADC_SINGLE(0, 6); // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHB9[loop] = ADS8686_ADC_SINGLE(1, 6); // VGL_I_ADC		
			}
			Adc_loop_CHA9[loop1] = AremoveMinMax1(cnt, 9); // PNVAR_PMIC_DISPLAY_VGL_O
			Adc_loop_CHB9[loop1] = BremoveMinMax1(cnt, 9); // VGL_I_ADC
		}
	}

	if(mCH == 0)
	{
		//////////////////////// VBAT_3V85_ADV //////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADV
		VI_Value[0] = (((float)Test_buffer / 32768) * 5.0);
	#if	Limit_Debug
		printf("VBAT V : %fV %d \r\n", VI_Value[0], Test_buffer);
	#endif
		//////////////////////// VBAT_3V85_ADC //////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // VBAT_3V85_ADC
		if(Test_buffer < 0x7FFF)			VI_Value[1]  = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[0]) / 0x7FFF * 5) * 596.9376 - 3; 
		else								VI_Value[1]  = 0;
		if(VI_Value[1]  < 0) VI_Value[1]  = 0;
	#if	Limit_Debug
		printf("VBAT I  : %fmA %d \r\n", VI_Value[1], Test_buffer);
	#endif
	}
	else if(mCH == 1)
	{
		//////////////////////////// PP1VX_ADV ///////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PP1VX_ADV
		VI_Value[2]  = (((float)Test_buffer / 32768) * 5.0);  //PP1VX_ADV
	#if	Limit_Debug
		printf("PP1VX V  : %fV %d \r\n", VI_Value[2], Test_buffer);
	#endif
		/////////////////////////////////////////////// PP1VX_ADC ////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // PP1VX_ADC
		if(Test_buffer < 0x7FFF)			VI_Value[3]  = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[1]) / 0x7FFF * 5) * 107.9; //110.9162;
		else								VI_Value[3]  = 0;
		if(VI_Value[3]  < 0) VI_Value[3]  = 0;
	#if	Limit_Debug
		printf("PP1VX I : %fmA %d \r\n", VI_Value[3], Test_buffer);
	#endif
	}
	else if(mCH == 2)
	{
		///////////////////////////// PP1V2 V //////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V2 V
		VI_Value[4]  = (((float)Test_buffer / 32768) * 5.0);
	#if	Limit_Debug
		printf("PP1V2 V : %fV %d \r\n", VI_Value[4], Test_buffer);
	#endif
		///////////////////////////////////////////// PP1V2 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V2 I
		if(Test_buffer < 0x7FFF)			VI_Value[5]  = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[2]) / 0x7FFF * 5) * 5.7263;
		else								VI_Value[5]  = 0;
		if(VI_Value[5]  < 0) VI_Value[5]  = 0;
	#if	Limit_Debug
		printf("PP1V2 I : %fmA %d \r\n", VI_Value[5], Test_buffer);
	#endif
	}
	else if(mCH == 3)
	{	
		////////////////////////////// PP1V24 V /////////////////////////////
		Test_buffer = AremoveMinMax4(cnt, mCH+1); //PP1V24 V
		if(Test_buffer < 0x7FFF)			VI_Value[6]  = (((float)Test_buffer / 32768) * 5.0);
		else								VI_Value[6]  = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0);
	#if	Limit_Debug
		printf("PP1V24 V : %fV %d \r\n", VI_Value[6], Test_buffer);
	#endif
		////////////////////////////////////////////// PP1V24 I ////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //PP1V24 I
		if(Test_buffer < 0x7FFF)			VI_Value[7]  = (((float)(Test_buffer)-ETInfo.ZeroCalADC_mA[3]) / 0x7FFF * 5) * 103.2321;
		else								VI_Value[7]  = 0;
		if(VI_Value[7]  < 0) VI_Value[7]  = 0;
	#if	Limit_Debug
		printf("PP1V24 I : %fmA %d \r\n", VI_Value[7], Test_buffer);
	#endif
	}
	else if(mCH == 4)
	{	
		////////////////////////////// VSSEL V //////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PNVAR_PMIC_DISPLAY_VSSEL_O
		if(Test_buffer > 0x3FF)				VI_Value[8]  = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0); //VSSEL V
		else								VI_Value[8]  = 0;
		/////////////////////////////////////////// VSSEL_I_ADC ///////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1);  // VSSEL_I_ADC
		if(I_VSSEL_RANGE == 1) // mA Range
		{
			if(ETInfo.ZeroCalADC_Vssel_mA < 0x7FFF)
			{
				if(Test_buffer < 0x7FFF)	VI_Value[9]  = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_mA) / 0x7FFF * 5) * 82.1925 * 1.6;
				else						VI_Value[9]  = (((float)(0xFFFF - Test_buffer)  - ETInfo.ZeroCalADC_Vssel_mA) / 0x7FFF * 5) * 82.1925 * 1.6;
			}
			else
			{
				if(Test_buffer < 0x7FFF)	VI_Value[9]  = (((float)(Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_mA)) / 0x7FFF * 5) * 82.1925 * 1.6;
				else						VI_Value[9]  = (((float)(0xFFFF - Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_mA)) / 0x7FFF * 5) * 82.1925 * 1.6;
			}
			if(VI_Value[9]  < 0) 			VI_Value[9]  = 0;
		}
		else // uA Range
		{
			if(ETInfo.ZeroCalADC_Vssel_uA < 0x7FFF)
			{
				if(Test_buffer < 0x7F00)	VI_Value[9]  = (((float)(Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFF * 5) * 0.0413959595959;
				else						VI_Value[9]  = (((float)(0xFFFF - Test_buffer) - ETInfo.ZeroCalADC_Vssel_uA) / 0x7FFF * 5) * 0.0413959595959;
			}
			else
			{
				if(Test_buffer < 0x7F00)	VI_Value[9]  = (((float)(Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_uA)) / 0x7FFF * 5) * 0.0413959595959;
				else						VI_Value[9]  = (((float)(0xFFFF - Test_buffer) + (0xFFFF - ETInfo.ZeroCalADC_Vssel_uA)) / 0x7FFF * 5) * 0.0413959595959;
			}
			if(VI_Value[9]  < 0) 						VI_Value[9]  = 0;
		}
	}
	else if(mCH == 5)
	{	
		/////////////////////////////// AVDDH_O ////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PP6V8_PMIC_DISPLAY_AVDDH_O
		VI_Value[10]  = (((float)Test_buffer / 32768) * 5.0);	//// PP6V8_PMIC_DISPLAY_AVDDH_O
		/////////////////////////////////////////// AVDDH_I_ADC //////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); //AVDDH_I_ADC
		if(Test_buffer < 0x7FFF)			VI_Value[11]  = (((float)(Test_buffer)) / 0x7FFF * 5) * 68.3306318140023643;
		else								VI_Value[11]  = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 68.3306318140023643;
		if(VI_Value[11]  < 0)				VI_Value[11]  = 0;
	}
	else if(mCH == 6)
	{		
		///////////////////////////////// VGL_O ////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); // PNVAR_PMIC_DISPLAY_VGL_O
		if(Test_buffer > 0x3FF)				VI_Value[12]  = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0) * 2;	//PNVAR_PMIC_DISPLAY_VGL_O
		else								VI_Value[12]  = 0;
		//////////////////////////////////////////// VGL_I_ADC //////////////////////////////////////////////////
		Test_buffer = BremoveMinMax4(cnt, mCH+1); // VGL_I_ADC
		if(Test_buffer < 0x7FFF)			VI_Value[13]  = (((float)(Test_buffer)) / 0x7FFF * 5) * 12.0922;
		else								VI_Value[13]  = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 12.0922;
		if(VI_Value[13]  < 0)				VI_Value[13]  = 0;
	}
	else if(mCH == 7)
	{		
		////////////////////////////// VDDEL V /////////////////////////////
		Test_buffer =  AremoveMinMax4(cnt, mCH+1); //PP2V8_DISPLAY_VDDEL
		VI_Value[14]  = (((float)Test_buffer / 32768) * 5.0);
		VI_Value[15]  = 0;
	}
	else if(mCH == 8)
	{
		///////////////////////////////// VGLO ////////////////////////////
		Test_buffer =  AremoveMinMax2(cnt, mCH+1); // DISPLAY_VGLO
		if(Test_buffer > 0x3FF)				VI_Value[16]  = (-1)*(((float)(0xFFFF - Test_buffer) / 32768) * 5.0) * 2;	//PNVAR_PMIC_DISPLAY_VGL_O
		else								VI_Value[16]  = 0;
		//////////////////////////////////////////// VGLO_I_ADC //////////////////////////////////////////////////
		Test_buffer = BremoveMinMax2(cnt, mCH+1); // VGLO_I_ADC
		if(Test_buffer < 0x7FFF)			VI_Value[17]  = (((float)(Test_buffer)) / 0x7FFF * 5) * 12.0922;
		else								VI_Value[17]  = (((float)(0xFFFF - Test_buffer)) / 0x7FFF * 5) * 12.0922;
		if(VI_Value[17]  < 0)			    VI_Value[17]  = 0;
	}
}


int chkCurrentLimit(void)
{
	int i;
	float currVal;
	unsigned char errHigh[CH_POS_MAX] = {0,};
	unsigned char errLow[CH_POS_MAX] = {0,};

	for(i = 1; i < CH_POS_MAX; i=i+2)
	{
		if(Current_measure_On == POWER_ON)
		{
			currVal = VI_Value[i];
			//printf("Curr %i, Val : %f, Limit : %f \r\n",i, VI_Value[i], (float)gSetPower.IlimitValue[i][1] / 1000);
			//printf("Curr Chk Pwr_stat : %d \r\n",POWER_OVER_STAT);
			// check high limit
			if(currVal > (float)gSetPower.IlimitValue[i][1] / 1000)	
			{
				SLOT_OVER_HIGH;
				errHigh[i] = ERR_I_HIGH;
				//PWR_SHUT_DN_LOW;
				SLOT_PWR_OFF();
				Current_measure_On = POWER_OFF;;
				//printf("%d : High Current Error\r\n",i);
				printf("%-12s : High Current Error\r\n",Power_Index[i]);
							
			   if(errHigh[i] == ERR_I_HIGH) 	gSetPower.h_err |= (0x0001 << i); // 1,3,5,7
				return 0;
			}
			if(errHigh[i] != ERR_I_HIGH)
			{
				// check low limit
				if((currVal < (float)gSetPower.IlimitValue[i][0] / 1000) && ((float)gSetPower.IlimitValue[i][0] / 1000 > 0)){	
					SLOT_OVER_HIGH;
					errLow[i] = ERR_I_LOW;
					//PWR_SHUT_DN_LOW;
					SLOT_PWR_OFF();
					Current_measure_On = POWER_OFF;;
					//printf("%d : Lower Current Error\r\n",i);
					printf("%-12s : Lower Current Error\r\n",Power_Index[i]);

					if(errLow[i] == ERR_I_LOW) 		gSetPower.l_err |= (0x0001 << i);
					return 0;
				}
				else{
					if(gSetPower.h_err == ERR_NONE)	gSetPower.h_err = ERR_NONE;
					if(gSetPower.l_err == ERR_NONE)	gSetPower.l_err = ERR_NONE;
				}
			}
			if(POWER_OVER_STAT)
			{
				Current_measure_On = POWER_OFF;
				printf("PowerBD Error\r\n");
				//PWR_SHUT_DN_LOW;
				SLOT_PWR_OFF();
				return 0;
			}

		}

	}

	return 0;
}

int chkVoltageLimit(void)
{
	int i;
	float voltVal;
	unsigned char errHigh[CH_POS_MAX] = {0,};
	unsigned char errLow[CH_POS_MAX] = {0,};


	for(i = 0; i < CH_POS_MAX; i=i+2)
	{
		if(Current_measure_On == POWER_ON)
		{
			voltVal = VI_Value[i];
			//printf("Volts %i, Val : %f, Limit : %f \r\n",i, VI_Value[i], (float)gSetPower.VlimitValue[i][1] / 1000);
			//printf("Volts Chk Pwr_stat : %d \r\n",POWER_OVER_STAT);

			// check high limit
			if(voltVal > (float)gSetPower.VlimitValue[i][1] / 1000)	
			{
				SLOT_OVER_HIGH;
				errHigh[i] = ERR_V_HIGH;
				//PWR_SHUT_DN_LOW;
				SLOT_PWR_OFF();
				Current_measure_On = POWER_OFF;
				//printf("%d : High Volts Error\r\n",i);
				printf("%-12s : High Volts Error\r\n",Power_Index[i]);
							
				if(errHigh[i] == ERR_V_HIGH)	gSetPower.h_err |= (0x0001 << i); // 0,2,4,6
				return 0;
			}
			if(errHigh[i] != ERR_V_HIGH)
			{
				// check low limit
				if((voltVal < (float)gSetPower.VlimitValue[i][0]/ 1000)	&& ((float)gSetPower.VlimitValue[i][0] / 1000 > 0)){	
					SLOT_OVER_HIGH;
					errLow[i] = ERR_V_LOW;
					//PWR_SHUT_DN_LOW;
					SLOT_PWR_OFF();
					Current_measure_On = POWER_OFF;;
					//printf("%d : Lower Volts Error\r\n",i);
					printf("%-12s : Lower Volts Error\r\n",Power_Index[i]);
					
					if(errLow[i] == ERR_V_LOW)		gSetPower.l_err |= (0x0001 << i);
					return 0;
				}
				else{
					if(gSetPower.h_err == ERR_NONE)	gSetPower.h_err = ERR_NONE;
					if(gSetPower.l_err == ERR_NONE)	gSetPower.l_err = ERR_NONE;
				}
			}
			if(POWER_OVER_STAT)
			{
				Current_measure_On = POWER_OFF;
				printf("PowerBD Error\r\n");
				//PWR_SHUT_DN_LOW;;
				SLOT_PWR_OFF();
				return 0;
			}
		}

	}

	return 0;
}


void AD_measure(unsigned char cnt)
{
	unsigned char i;

	if(PocbSetting.gm_MODEL_NAME == X4022)
	{
		ADS8686_Measure_X4022(cnt, 0);
		
		for(i=4; i<13; i++) //  4 ~ 12
		{
			ADS8686_Measure_X4022(cnt, i);
		}
	}
	else
	{
		ADS8686_Measure_D99X(cnt);
	}
}

void AD_measure_SINGLE(unsigned char cnt, unsigned char Type)
{
	if(PocbSetting.gm_MODEL_NAME == X4022)
	{
		X4022_TI_SYNC_VI(cnt, Type); 
	}
	else
	{
		ADS8686_RE_AUTO_VI(cnt, Type); 
	}
}

void AD_meaure_HW_Limit(unsigned char cnt)
{
	ADS8686_HW_LIMIT_VI(cnt, 0);
	ADS8686_HW_LIMIT_VI(cnt, 1);
	ADS8686_HW_LIMIT_VI(cnt, 2);
	ADS8686_HW_LIMIT_VI(cnt, 3);
}

unsigned char MAKE32To8(unsigned int nVAL,unsigned char vPOS)
{
	unsigned char ReturnVal=0;

	if(vPOS==0)
	{
		ReturnVal=((unsigned char) (nVAL&0xFF));
	}
	else if(vPOS==1)
	{
		ReturnVal=((unsigned char) ((nVAL>>8)&0xFF));
	}
	else if(vPOS==2)
	{
		ReturnVal=((unsigned char) ((nVAL>>16)&0xFF));
	}
	else if(vPOS==3)
	{
		ReturnVal=((unsigned char) ((nVAL>>24)&0xFF));
	}
	else
	{
		ReturnVal=0;
	}

	return ReturnVal;
}

unsigned char MAKE16To8(unsigned int nVAL,unsigned char vPOS)
{
	unsigned char ReturnVal=0;

	if(vPOS==0)
	{
		ReturnVal=((unsigned char) (nVAL&0xFF));
	}
	else if(vPOS==1)
	{
		ReturnVal=((unsigned char) ((nVAL>>8)&0xFF));
	}
	else
	{
		ReturnVal=0;
	}

	return ReturnVal;
}

void Zero_cal_Func(char range)
{
	unsigned short Test_buffer = 0;
	int  DATA_Buffer[8] = {0, }; 
	unsigned char loop, loop1;

	memset(CompData_CHB1, 0, sizeof(CompData_CHB1));
	memset(CompData_CHB2, 0, sizeof(CompData_CHB2));
	memset(CompData_CHB3, 0, sizeof(CompData_CHB3));
	memset(CompData_CHB4, 0, sizeof(CompData_CHB4));
	memset(CompData_CHB5, 0, sizeof(CompData_CHB5));

	memset(Adc_loop_CHB1, 0, sizeof(Adc_loop_CHB1));
	memset(Adc_loop_CHB2, 0, sizeof(Adc_loop_CHB2));
	memset(Adc_loop_CHB3, 0, sizeof(Adc_loop_CHB3));
	memset(Adc_loop_CHB4, 0, sizeof(Adc_loop_CHB4));
	memset(Adc_loop_CHB5, 0, sizeof(Adc_loop_CHB5));
	
	if(range == 1)
	{

#if BURST_ADC    

		for(loop1 = 0; loop1 < 20; loop1++)
		{
			for(loop = 0; loop < 20; loop++)
			{
				CompData_CHA1[loop] = ADS8686_ADC_ET(0, 0); // VBAT_3V85_ADV
				CompData_CHB1[loop] = ADS8686_ADC_ET(1, 0); // VBAT_3V85_ADC
				
				CompData_CHA2[loop] = ADS8686_ADC_ET(0, 1); // PP1VX_ADV
				CompData_CHB2[loop] = ADS8686_ADC_ET(1, 1); // PP1VX_ADC
				
				CompData_CHA3[loop] = ADS8686_ADC_ET(0, 2); // PP1V2_ADV 
				CompData_CHB3[loop] = ADS8686_ADC_ET(1, 2); // PP1V2_ADC
				
				CompData_CHA4[loop] = ADS8686_ADC_ET(0, 3); // PP1V24_ADV
				CompData_CHB4[loop] = ADS8686_ADC_ET(1, 3); // PP1V24_ADC
				
				CompData_CHA5[loop] = ADS8686_ADC_ET(0, 4); // PNVAR_PMIC_DISPLAY_VSSEL_O     
				CompData_CHB5[loop] = ADS8686_ADC_ET(1, 4); // VSSEL_I_ADC
				
				CompData_CHA6[loop] = ADS8686_ADC_ET(0, 5); // PP6V8_PMIC_DISPLAY_AVDDH_O
				CompData_CHB6[loop] = ADS8686_ADC_ET(1, 5); // AVDDH_I_ADC
				
				CompData_CHA7[loop] = ADS8686_ADC_ET(0, 6); // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHB7[loop] = ADS8686_ADC_ET(1, 6); // VGL_I_ADC	
				
				CompData_CHA8[loop] = ADS8686_ADC_ET(0, 7); // PP2V8_DISPLAY_VDDEL
				CompData_CHB8[loop] = ADS8686_ADC_ET(1, 7); // N.C
			}
			Adc_loop_CHB1[loop1] = BremoveMinMax1(20, 1); // VBAT_3V85_ADC
			Adc_loop_CHB2[loop1] = BremoveMinMax1(20, 2); // PP1VX_ADC
			Adc_loop_CHB3[loop1] = BremoveMinMax1(20, 3); // PP1V2_ADC
			Adc_loop_CHB4[loop1] = BremoveMinMax1(20, 4); // PP1V24_ADC

		}
#else
		for(loop1 = 0; loop1 < 20; loop1++)
		{
			for(loop = 0; loop < 20; loop++)
			{
				CompData_CHA1[loop] = ADS8686_ADC_ET(0, 0);  // VBAT_3V85_ADV
				CompData_CHA2[loop] = ADS8686_ADC_ET(0, 1);  // PP1VX_ADV
				CompData_CHA3[loop] = ADS8686_ADC_ET(0, 2);  // PP1V2_ADV
				CompData_CHA4[loop] = ADS8686_ADC_ET(0, 3);  // PP1V24_ADV
				CompData_CHA5[loop] = ADS8686_ADC_ET(0, 4);  // PNVAR_PMIC_DISPLAY_VSSEL_O
				CompData_CHA6[loop] = ADS8686_ADC_ET(0, 5);  // PP6V8_PMIC_DISPLAY_AVDDH_O
				CompData_CHA7[loop] = ADS8686_ADC_ET(0, 6);  // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHA8[loop] = ADS8686_ADC_ET(0, 7);  // PP2V8_DISPLAY_VDDEL
				CompData_CHB1[loop] = ADS8686_ADC_ET(0, 8);  // VBAT_3V85_ADC
				CompData_CHB2[loop] = ADS8686_ADC_ET(0, 9);  // PP1VX_ADC
				CompData_CHB3[loop] = ADS8686_ADC_ET(0, 10); // PP1V2_ADC
				CompData_CHB4[loop] = ADS8686_ADC_ET(0, 11); // PP1V24_ADC
				CompData_CHB5[loop] = ADS8686_ADC_ET(0, 12); // VSSEL_I_ADC
				CompData_CHB6[loop] = ADS8686_ADC_ET(0, 13); // AVDDH_I_ADC
				CompData_CHB7[loop] = ADS8686_ADC_ET(0, 14); // VGL_I_ADC
				CompData_CHB8[loop] = ADS8686_ADC_ET(0, 15); // N.C
			}
			Adc_loop_CHB1[loop1] = BremoveMinMax1(20, 1);	// VBAT_3V85_ADC
			Adc_loop_CHB2[loop1] = BremoveMinMax1(20, 2);	// PP1VX_ADC
			Adc_loop_CHB3[loop1] = BremoveMinMax1(20, 3);	// PP1V2_ADC
			Adc_loop_CHB4[loop1] = BremoveMinMax1(20, 4);	// PP1V24_ADC
		}
#endif

		/////////////////////////////////////////////////////////////////////
		Test_buffer =  BremoveMinMax2(20, 1); //VBAT I
		DATA_Buffer[0] = Test_buffer;
		printf("VBAT I DATA_Buffer = %d, Test_buffer -> %d\n\r", DATA_Buffer[0], Test_buffer);
		
		Test_buffer =  BremoveMinMax2(20, 2); //PP1V1 I	
		DATA_Buffer[1] = Test_buffer;
		printf("PP1V1 I DATA_Buffer = %d, Test_buffer -> %d\n\r", DATA_Buffer[1], Test_buffer);
		
		Test_buffer =  BremoveMinMax2(20, 3); //PP1V2 I	
		DATA_Buffer[2] = Test_buffer;	
		printf("PP1V2 I DATA_Buffer = %d, Test_buffer -> %d\n\r", DATA_Buffer[2], Test_buffer);
		
		Test_buffer =  BremoveMinMax2(20, 4); //PP1V24 I	
		DATA_Buffer[3] = Test_buffer;	
		printf("PP1V24 I DATA_Buffer = %d, Test_buffer -> %d\n\r", DATA_Buffer[3], Test_buffer);
		/////////////////////////////////////////////////////////////////////

		ET_INFO_Sequens_Write(DATA_Buffer, E2P_ZeroCalADC_mA_Addr, 4);	
		printf("Write mA\n\r");	
		
		memset(DATA_Buffer, 0, sizeof(DATA_Buffer));
		
		ET_INFO_SELEC_READ(DATA_Buffer, E2P_ZeroCalADC_mA_Addr, 4); 
		
		printf("R VBAT   ZeroCalADC mA = %d\n\r", DATA_Buffer[0]);	
		printf("R PP1VX  ZeroCalADC mA = %d\n\r", DATA_Buffer[1]);		
		printf("R PP1V2  ZeroCalADC mA = %d\n\r", DATA_Buffer[2]);	
		printf("R PP1V24 ZeroCalADC mA = %d\n\r", DATA_Buffer[3]);	
	}
	else if(range == 3)
	{
#if BURST_ADC    
		for(loop1 = 0; loop1 < 20; loop1++)
		{
			for(loop = 0; loop < 20; loop++)
			{
				CompData_CHA1[loop] = ADS8686_ADC_ET(0, 0); // VBAT_3V85_ADV
				CompData_CHB1[loop] = ADS8686_ADC_ET(1, 0); // VBAT_3V85_ADC
				
				CompData_CHA2[loop] = ADS8686_ADC_ET(0, 1); // PP1VX_ADV
				CompData_CHB2[loop] = ADS8686_ADC_ET(1, 1); // PP1VX_ADC
				
				CompData_CHA3[loop] = ADS8686_ADC_ET(0, 2); // PP1V2_ADV 
				CompData_CHB3[loop] = ADS8686_ADC_ET(1, 2); // PP1V2_ADC
				
				CompData_CHA4[loop] = ADS8686_ADC_ET(0, 3); // PP1V24_ADV
				CompData_CHB4[loop] = ADS8686_ADC_ET(1, 3); // PP1V24_ADC
				
				CompData_CHA5[loop] = ADS8686_ADC_ET(0, 4); // PNVAR_PMIC_DISPLAY_VSSEL_O     
				CompData_CHB5[loop] = ADS8686_ADC_ET(1, 4); // VSSEL_I_ADC
				
				CompData_CHA6[loop] = ADS8686_ADC_ET(0, 5); // PP6V8_PMIC_DISPLAY_AVDDH_O
				CompData_CHB6[loop] = ADS8686_ADC_ET(1, 5); // AVDDH_I_ADC
				
				CompData_CHA7[loop] = ADS8686_ADC_ET(0, 6); // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHB7[loop] = ADS8686_ADC_ET(1, 6); // VGL_I_ADC	
				
				CompData_CHA8[loop] = ADS8686_ADC_ET(0, 7); // PP2V8_DISPLAY_VDDEL
				CompData_CHB8[loop] = ADS8686_ADC_ET(1, 7); // N.C
			}
			Adc_loop_CHB5[loop1] = BremoveMinMax1(20, 5); // VSSEL_I_ADC

		}
#else
		for(loop1 = 0; loop1 < 20; loop1++)
		{
			for(loop = 0; loop < 20; loop++)
			{
				CompData_CHA1[loop] = ADS8686_ADC_ET(0, 0);  // VBAT_3V85_ADV
				CompData_CHA2[loop] = ADS8686_ADC_ET(0, 1);  // PP1VX_ADV
				CompData_CHA3[loop] = ADS8686_ADC_ET(0, 2);  // PP1V2_ADV
				CompData_CHA4[loop] = ADS8686_ADC_ET(0, 3);  // PP1V24_ADV
				CompData_CHA5[loop] = ADS8686_ADC_ET(0, 4);  // PNVAR_PMIC_DISPLAY_VSSEL_O
				CompData_CHA6[loop] = ADS8686_ADC_ET(0, 5);  // PP6V8_PMIC_DISPLAY_AVDDH_O
				CompData_CHA7[loop] = ADS8686_ADC_ET(0, 6);  // PNVAR_PMIC_DISPLAY_VGL_O
				CompData_CHA8[loop] = ADS8686_ADC_ET(0, 7);  // PP2V8_DISPLAY_VDDEL
				CompData_CHB1[loop] = ADS8686_ADC_ET(0, 8);  // VBAT_3V85_ADC
				CompData_CHB2[loop] = ADS8686_ADC_ET(0, 9);  // PP1VX_ADC
				CompData_CHB3[loop] = ADS8686_ADC_ET(0, 10); // PP1V2_ADC
				CompData_CHB4[loop] = ADS8686_ADC_ET(0, 11); // PP1V24_ADC
				CompData_CHB5[loop] = ADS8686_ADC_ET(0, 12); // VSSEL_I_ADC
				CompData_CHB6[loop] = ADS8686_ADC_ET(0, 13); // AVDDH_I_ADC
				CompData_CHB7[loop] = ADS8686_ADC_ET(0, 14); // VGL_I_ADC
				CompData_CHB8[loop] = ADS8686_ADC_ET(0, 15); // N.C
			}
			Adc_loop_CHB5[loop1] = BremoveMinMax1(20, 5);	// VSSEL_I_ADC
		}
#endif
		Test_buffer =  BremoveMinMax2(20, 5); //VSSEL_I_ADC
		DATA_Buffer[4] = Test_buffer;
		printf("VSSEL I DATA_Buffer = %d, Test_buffer -> %d\n\r", DATA_Buffer[4], Test_buffer);

		if(I_VSSEL_RANGE == 1) // mA Range
		{
			printf("Write mA VSSEL\n\r");	
			ETInfo.ZeroCalADC_Vssel_mA = DATA_Buffer[4];

		}
		else // uA Range
		{
			printf("Write uA VSSEL\n\r");	
			ETInfo.ZeroCalADC_Vssel_uA = DATA_Buffer[4];

		}
	}
	else
	{
		ET_INFO_Sequens_Write(DATA_Buffer, E2P_ZeroCalADC_uA_Addr, 4);  
		printf("Write uA\n\r");	

		memset(DATA_Buffer, 0, sizeof(DATA_Buffer));

		ET_INFO_SELEC_READ(DATA_Buffer, E2P_ZeroCalADC_uA_Addr, 4);	
			
		printf("R VBAT   ZeroCalADC uA = %d\n\r", DATA_Buffer[0]);	
		printf("R PP1VX  ZeroCalADC uA = %d\n\r", DATA_Buffer[1]);		
		printf("R PP1V24 ZeroCalADC uA = %d\n\r", DATA_Buffer[2]);	
		printf("R PP1V2  ZeroCalADC uA = %d\n\r", DATA_Buffer[3]);	
	}	
}


unsigned short StringTonum(char cipher100, char cipher10, char cipher1)
{
    unsigned short buff = 0;
    unsigned char Cipher100;
    unsigned char Cipher10;
    unsigned char Cipher1;

    if((cipher100 & 0xF0) == 0x30)
    {
        Cipher100 = cipher100 & 0x0F;
        buff |= (unsigned short)Cipher100 * 100;
    }

    if((cipher10 & 0xF0) == 0x30)
    {
        Cipher10 = cipher10 & 0x0F;
        buff |= (unsigned short)Cipher10* 10;
    }

    if((cipher1 & 0xF0) == 0x30)
    {
        Cipher1 = cipher1 & 0x0F;
        buff |=  Cipher1;
    }

	return buff;
}

unsigned short MinuteToTimerdata(unsigned short time)
{
    unsigned short buff = 0;

    buff = (time * 60) * 10;

	return buff;
}

void Buzz_Toggle(void)
{
   GlobalSetting1.Buzz_Switch = _ON;
   Buzz_delay = Timer_Loop1;
}


 void IOSET_spi_write(unsigned int data)
{
	unsigned char i;
	unsigned char spidata=0;

	switch (data)
	{
		case 180:
			spidata = Vol1_8;
			break;
		case 280:
			spidata = Vol2_8;
			break;
		case 300:
			spidata = Vol3_0;
			break;
		case 330:
			spidata = Vol3_3;
			break;
		case 360:
			spidata = Vol3_6;
			break;
		default:
            spidata = Vol1_8;
			break;

	}

	printf("IOSET_spi_write :: spidata = 0x%x \r\n",spidata);

	POT_SPI_CS_LOW;
	delay_u(10);
	POT_SPI_SCL_LOW;
	delay_u(10);

	for(i=0; i<8; i++)
	{
		if(spidata & 0x80)
		{
			POT_SPI_SDO_HIGH;
		}
		else
		{
			POT_SPI_SDO_LOW;
		}

		POT_SPI_SCL_HIGH;
		delay_u(10);

		POT_SPI_SCL_LOW;
		delay_u(8);
		spidata = spidata<<1;
	}
	delay_u(10);
	POT_SPI_CS_HIGH;
}

void ET_EEP_i2c_Start(void)
{
	ET_EEPROM_I2C_SDA_HIGH;
	delay_u(1);
	ET_EEPROM_I2C_SCL_HIGH;
	delay_u(1);

	ET_EEPROM_I2C_SDA_LOW;
	delay_u(3);
	ET_EEPROM_I2C_SCL_LOW;
	delay_u(3);
}

void ET_EEP_i2c_Stop(void)
{
	ET_EEPROM_I2C_SCL_LOW;
	delay_u(3);
	ET_EEPROM_I2C_SDA_LOW;
	delay_u(3);

	ET_EEPROM_I2C_SCL_HIGH;
	delay_u(3);
	ET_EEPROM_I2C_SDA_HIGH;
	delay_u(3);
}

unsigned char ET_EEP_i2c_write(unsigned char data)
{
	unsigned char i;
	unsigned char value = 0;
//	unsigned int    cnt = 0;

	for(i = 0x80 ; i > 0 ; i /= 2)
	{
		if(i & data)
		{
			ET_EEPROM_I2C_SDA_HIGH;
		}
		else
		{
			ET_EEPROM_I2C_SDA_LOW;
		}
		delay_u(3);
		ET_EEPROM_I2C_SCL_HIGH;
		delay_u(3);
		ET_EEPROM_I2C_SCL_LOW;
		delay_u(3);
	}

	// Send ACK
	ET_EEPROM_I2C_SDA_LOW;
	delay_u(3);
	ET_EEPROM_I2C_SCL_HIGH;
	delay_u(3);
	ET_EEPROM_I2C_SCL_LOW;
	delay_u(3);

	return value;
}

unsigned char ET_EEP_i2c_read(unsigned char ack)
{
	unsigned char i;
	unsigned char value=0;

	ET_EEPROM_I2C_INPUT;
    delay_u(3);
	for (i = 0x80 ; i > 0 ; i /= 2)
	{
		ET_EEPROM_I2C_SCL_HIGH;
        delay_u(3);
		if(ET_EEPROM_I2C_READ)
		{
			value = (value | i);
		}
		delay_u(3);
		ET_EEPROM_I2C_SCL_LOW;
		delay_u(3);
	}

	ET_EEPROM_I2C_OUTPUT;
    delay_u(3);

	if(ack)
		ET_EEPROM_I2C_SDA_HIGH;
	else
		ET_EEPROM_I2C_SDA_LOW;
	delay_u(3);
	ET_EEPROM_I2C_SCL_HIGH;
	delay_u(3);
	ET_EEPROM_I2C_SCL_LOW;

	return value;
}

void ET_EEP_write_i2c_Main(unsigned char slave_address, unsigned short address, unsigned char *command, unsigned short byte)
{
	unsigned short i;
	unsigned char add;
	unsigned char MSB_add;
	unsigned char LSB_add;

	add = slave_address;
	MSB_add = (unsigned char)(address >> 8) & 0x1F;
	LSB_add = (unsigned char)(address & 0x00FF);

	ET_EEP_i2c_Start();

	ET_EEP_i2c_write(add);

	ET_EEP_i2c_write(MSB_add);
	ET_EEP_i2c_write(LSB_add);

	for(i=0 ; i<byte ; i++)
	{
		ET_EEP_i2c_write(command[i]);
	}

	ET_EEP_i2c_Stop();

	delay_m(100);  //////// EEPROM WRETE DELAY
}

void  ET_EEP_read_i2c_Main(unsigned char slave_address, unsigned short address, unsigned char *buffer, unsigned short byte)
{
	unsigned short  i;
	unsigned char add;
	unsigned char MSB_add;
	unsigned char LSB_add;

	add = slave_address;
	MSB_add = (unsigned char)(address >> 8) & 0x1F;
	LSB_add = (unsigned char)(address & 0x00FF);

	ET_EEP_i2c_Start();
	ET_EEP_i2c_write(add); //slave address
	ET_EEP_i2c_write(MSB_add);
	ET_EEP_i2c_write(LSB_add);

	ET_EEP_i2c_Start();
	add |= 0x01;
	ET_EEP_i2c_write(add); //read command

	for(i=0 ; i<(byte) ; i++)
	{
		if(i == (byte-1))
		{
			buffer[i] = ET_EEP_i2c_read(1);
		}
		else
		{
			buffer[i] = ET_EEP_i2c_read(0);
		}
	}

	ET_EEP_i2c_Stop();
}

void ET_EEP_Write_TOTAL(unsigned char slave_address, unsigned short address, unsigned char *buffer, unsigned short count)
{
	char ucWriteCount; // write counter
	char ucRemainLen; // i2c word address

	while (1)
	{
		// check page write roll over
		if (count > RM_PAGE_WRITE_LEN)
			ucWriteCount = RM_PAGE_WRITE_LEN;
		else
			ucWriteCount = count;

		// check word address higher than page write bits
		ucRemainLen = address % RM_PAGE_WRITE_LEN;
		if (ucRemainLen) // check ramain
		{
			ucRemainLen = RM_PAGE_WRITE_LEN - ucRemainLen;
			if (ucWriteCount > ucRemainLen) // check not roll over
				ucWriteCount = ucRemainLen;
		}
        	ET_EEP_write_i2c_Main(slave_address, address, buffer, ucWriteCount);
		// check end of buffer
		count -= ucWriteCount;
		if (count == 0){
			printf("EEPROM WRITE OK\r\n");
			break;
		}

		address += ucWriteCount; // next word address
		buffer += ucWriteCount; // next buffer pointer
	}
}

void ET_INFO_Sequens_Write(int *data, unsigned short Addre, char Count)
{
	unsigned char  szBuff[100];
    	unsigned short i = 0;

    	printf("EEPROM Write Start\n\r");

	for(i = 0; i < Count; i++)
    	{
       	szBuff[i * 4] = MAKE32To8(data[0 + i ], 0);
       	szBuff[(i * 4) +1] = MAKE32To8(data[0 + i], 1);
       	szBuff[(i * 4) +2] = MAKE32To8(data[0 + i], 2);
       	szBuff[(i * 4) +3] = MAKE32To8(data[0 + i], 3);
    	}

    	ET_EEP_Write_TOTAL(SLAVE_ADD1, Addre, szBuff, Count * 4);

    	printf("EEPROM Write End\n\r");
}

void ET_INFO_SELEC_READ(int *data, unsigned short Addre, unsigned short Count)
{
	unsigned char  szBuff[100];
	unsigned char i = 0;

	printf("<<f_SENS_INFO_GET>>\r\n");

	ET_EEP_read_i2c_Main(SLAVE_ADD1, Addre, szBuff, Count*4);

	for(i = 0; i < Count; i++)
	{
		data[i] = (unsigned int)szBuff[(i*4)+3]<<24 | (unsigned int)szBuff[(i*4)+2]<<16 | (unsigned int)szBuff[(i*4)+1]<<8 | (unsigned int)szBuff[i*4];
	}

    	printf("\n\r");
}

void ET_INFO_SEQ_READ(void)
{
	unsigned char  szBuff[255];
	unsigned char i;
	printf("<<f_SENS_INFO_GET>>\r\n");

	ET_EEP_read_i2c_Main(SLAVE_ADD1, NVRamAddress_Base, szBuff, 255);
    	lpETInfoValue pPacket = (lpETInfoValue)szBuff;

	for(i = 0; i < 4; i++)
	{
		ETInfo.ZeroCalADC_mA[i] = pPacket->ZeroCalADC_mA[i];
		ETInfo.Pos1_IrefmA[i] =  (float)pPacket->Pos1_Iref_mA[i] / 100;
		ETInfo.Pos1_ADC_mA[i] = pPacket->Pos1_ADC_mA[i];
		ETInfo.Pos1_a_valmA[i] = (float)pPacket->Pos1_a_val_mA[i] /10000000;
		ETInfo.Pos2_IrefmA[i] =  (float)pPacket->Pos2_Iref_mA[i] / 100;
		ETInfo.Pos2_ADC_mA[i] = pPacket->Pos2_ADC_mA[i];
		ETInfo.Pos2_a_valmA[i] = (float)pPacket->Pos2_a_val_mA[i] /10000000;
		ETInfo.Pos3_IrefmA[i] =  (float)pPacket->Pos3_Iref_mA[i] / 100;
		ETInfo.Pos3_ADC_mA[i] = pPacket->Pos3_ADC_mA[i];
		ETInfo.Pos3_a_valmA[i] = (float)pPacket->Pos3_a_val_mA[i] /10000000;
		ETInfo.ZeroCalADC_uA[i] = pPacket->ZeroCalADC_uA[i];
		ETInfo.Pos1_IrefuA[i] =  (float)pPacket->Pos1_Iref_uA[i] / 100;
		ETInfo.Pos1_ADC_uA[i] = pPacket->Pos1_ADC_uA[i];
		ETInfo.Pos1_a_valuA[i] = (float)pPacket->Pos1_a_val_uA[i] /10000000;
	}
	ETInfo.chack_Sum = pPacket->chack_Sum;

	printf("ZeroCalADC_mA = %d, %d, %d, %d \n\r", ETInfo.ZeroCalADC_mA[0], ETInfo.ZeroCalADC_mA[1], ETInfo.ZeroCalADC_mA[2], ETInfo.ZeroCalADC_mA[3]);
	printf("chack_Sum = 0x%x \n\r", ETInfo.chack_Sum);
    printf("\n\r");
}

void ET_TEMP_I2C_ONOFF(unsigned char onoff)
{
	if(onoff == _ON)
	{
		printf("ET TEMP I2C ON\r\n");
		TEMP_SCL_HIGH;  
		TEMP_SDA_HIGH;  
	}
	else
	{
		printf("ET TEMP I2C OFF\r\n");
		TEMP_SCL_LOW;
		TEMP_SDA_OUT_SET;
		TEMP_SDA_LOW;
	}
}


void ET_EEPROM_I2C_ONOFF(unsigned char onoff)
{
	if(onoff == _ON)
	{
		printf("ET EEPROM I2C ON\r\n");
		ET_EEPROM_I2C_SCL_HIGH;  //C1
		ET_EEPROM_I2C_SDA_HIGH;  //C2
	}
	else
	{
		printf("ET EEPROM I2C OFF\r\n");
		ET_EEPROM_I2C_SCL_LOW;
		ET_EEPROM_I2C_OUTPUT;
		ET_EEPROM_I2C_SDA_LOW;
	}
}
void TI_ADC_SPI_ONOFF(unsigned char onoff)
{
	if(onoff == _ON)
	{
		printf("TI_ADC SPI ON\r\n");
		TI_SPI_SCK_HIGH;  //D2
		TI_SPI_MOSI_HIGH;  //D3
		TI_SPI_MISO_INPUT;  //D12
		TI_ADC_CS_HIGH;
	}
	else
	{
		printf("TI_ADC SPI OFF\r\n");
		TI_SPI_SCK_LOW;  //D2
		TI_SPI_MOSI_LOW;  //D3
		TI_SPI_MISO_OUTPUT;  //D12
		TI_SPI_MISO_LOW; //D12
		TI_ADC_CS_LOW;
	}
}
void REDRIVER_I2C_ONOFF(unsigned char onoff)
{
	if(onoff == _ON)
	{
		REDRIVER_I2C_SCL_HIGH;
		REDRIVER_I2C_SDA_HIGH;
		ET_RDV_I2C_SCL_HIGH; 
		ET_RDV_I2C_SDA_HIGH;
	} 
	else 
	{
		REDRIVER_I2C_SCL_LOW;
		REDRIVER_I2C_SDA_LOW;
		ET_RDV_I2C_SCL_LOW;
		ET_RDV_I2C_SDA_LOW;
	}
}

void PID_ADC_ONOFF(unsigned char onoff)
{
	if(onoff == _ON)
	{
		//PID_ADC_IN;
		PID_ADC_Init();
	}
	else
	{
		//PID_ADC_OUT;
		//PID_ADC_LOW;		
	}
}


#if 1
double Get_BsyncValue(int channel_num)
{
    //f_DP_WRITE->(ALL, 1, 0x31, 0x09, 0x10, 0x01, 0x00, 0x00, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);  
    //f_DP_WRITE->(ALL, 1, 0x31, 0x0F, 0x20, 0x03, 0x01);     
    //DP_Write(0x31, 12, 0x09, 0x10, 0x01, 0x00, 0x00, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00);  
    //DP_Write(0x31, 4, 0x0F, 0x20, 0x03, 0x01);  
    
    return 120;
}

void Get_ModuleBarcodeValue(int channel_num)
{

}

double Get_ModuleTemperture(int channel_num)
{
    return 25.0;
}


void Get_DVDD(double voltage, double current, int channel_num)
{
    voltage = 1.0;
    current = 0.0;
}

void Get_DVDDL(double voltage, double current, int channel_num)
{
    voltage = 1.0;
    current = 0.0;
}

void Get_VBAT(double voltage, double current, int channel_num)
{
    voltage = 3.85;
    current = 500;
}

void Get_VCI(double voltage, double current, int channel_num)
{
    voltage = 1.0;
    current = 0.0;
}

void Get_VDD(double voltage, double current, int channel_num)
{
    voltage = 1.0;
    current = 0.0;
}

void Get_VDDEL(double voltage, double current, int channel_num)
{
    voltage = 1.0;
    current = 0.0;
}

void Get_VPP(double voltage, double current, int channel_num)
{
    voltage = 6; //VPP_Voltage;
    current = 0.0;
}

void Get_VSSEL(double voltage, double current, int channel_num)
{
    voltage = 0.0;
    current = 0.0;
}

void TurnOff_VPPVoltage(int channel_num)
{
    printf("power.off vpp");
    float VPP_Voltage = 0;
}
void TurnOn_VPPVoltage(int channel_num)
{
    printf("power.vpp.level 5.5");
    printf("power.on vpp");
    float VPP_Voltage = 6;
}

double Get_ModuleTemperture_From_External_Sensor(int channel_num)
{
    return 0;
}

void Get_VDD_DP(double voltage, double current, int channel_num)
{
    voltage = 0.0;
    current = 0.0;
}

void Get_AVDDH(double voltage, double current, int channel_num)
{
    voltage = 0.0;
    current = 0.0;
}

void Get_VGL(double voltage, double current, int channel_num)
{
    voltage = 0.0;
    current = 0.0;
}

/*void Get_VSSEL(double voltage, double current, int channel_num, int sel_resistance)
{
    voltage = 0.0;
    current = 0.0;
}*/

#endif

/* *****************************************************************************
 End of File
 */
