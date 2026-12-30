/*******************************************************************************
  MPLAB Harmony Project Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for an MPLAB Harmony project.

  Description:
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "system/common/sys_module.h"   // SYS function prototypes
#include "io_define.h"
#include "app.h"
#include "SocketCommu.h"
#include "Delay_control.h"
#include "ExternalControl.h"
#include "Uart_Community.h"
#include "I2C.h"
#include <sys/time.h>

int gettimeofday(struct timeval *tp, void *tzp)
{
    (void)tzp;
    if (tp)
    {
        tp->tv_sec = 0;
        tp->tv_usec = 0;
    }

    return 0;
}


//const static unsigned char appVersioin[4] = {19,5,10,0};
extern unsigned char versend_Flag;
//char TempBuf[128] = {0};
unsigned char CylinderFlag = 0;
unsigned char CylinderDownFlag = 0;
unsigned char CylinderUpFlag = 0;
unsigned char VacuumSensFlag = 0;

extern unsigned int Current_measure_On;
extern unsigned int Temp_meas_On;

extern unsigned int Current_measure_Type;
extern unsigned int TP_measure_On;
extern float VI_Value[26];
extern float Single_V_Val;
extern float Single_I_Val;

extern unsigned short MIIData;

extern unsigned char touch_model;

extern unsigned int PACKET_MAX_cnt;
extern uint32_t Timer_Loop1;

APP_DATA appData;

// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

void Port_Init(void);
void TOTAL_Initialized(void);
void POWER_HW_LIMIT_SET(void);


int main ( void )
{

    /* Initialize all MPLAB Harmony modules, including application(s). */
    delay_m(100);
    SYS_Initialize ( NULL );

	POWER_HW_LIMIT_SET();

    Port_Init();
    TOTAL_Initialized();
    //Init_ADVRx();

	//setup_pins();
	PID_ADC_Init();
	MeasADC_Type();

	delay_m(100);
    TI_ADC_RESET_HIGH;

	//InitRandom();

    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
		SYS_Tasks();

#if SYNC_ADC	

        if(ETInfo.ET_Current_chk == 1 && Current_measure_Type == 4) // 3: single , 4:continue
        {
        	AD_measure_SINGLE(8, PocbSetting.gm_Sen_Type); 
			sendSingeVIPack();
			//Current_measure_Type = 4;
        }	

#else
        if(ETInfo.ET_Current_chk == 1 && Current_measure_On == 1)	// 1: Window f_current_measure2, 0:debugging
        {
        	//TEST_LED_LOW;
            if (Current_measure_Type == 1){
				AD_measure(4);

				if(PocbSetting.gm_MODEL_NAME == X4022)	sendX4022VIPack();
				else									sendD99XVIPack();
           	}
            else{
				AD_meaure_HW_Limit(8);
				chkCurrentLimit();
				chkVoltageLimit();
				//D99X_sendLimitVIPack();
           	}
			ETInfo.ET_Current_chk = 0;
			//TEST_LED_HIGH;
        }

#endif
		if(ETInfo.ET_Temp_chk == 1) 	// 1: Window f_current_measure2, 0:debugging
        {
            if(Temp_meas_On == 1)
			{
				if(PocbSetting.gm_MODEL_TYPE == 3)
				{
					MLX90614_Temp_ALL(0x07, 0); // carrier temp
					MLX90614_Temp_ALL(0x07, 1); // et temp
				}
				else
				{
					if(PocbSetting.gm_TEMP_CHANNEL > 0)
					{
						// 1: High  2: Middle  3: Low 
						TCA9544A_Sel_CH(PocbSetting.gm_TEMP_CHANNEL - 1);
						MLX90614_Temp(0x07, 0);
					}
					else
					{
						// PocbSetting.gm_MODEL_TYPE == 0 AT CARRIER, 1 AT ET
						MLX90614_Temp(0x07, PocbSetting.gm_MODEL_TYPE); 
					}
					
					printf("Temp : %.2f\r\n", GlobalSetting1.C_Temp);
				}
            }
			ETInfo.ET_Temp_chk = 0;
        }

    }
    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}

void POWER_HW_LIMIT_SET(void) // uart2 disable => gpio enable
{
	ANSELBbits.ANSB14 = 0;	 // 아날로그 기능 OFF
	U2MODEbits.ON = 0;

    // 2. PPS 해제
    RPG6R = 0;     // UART2 TX (RG6) unmap
    U2RXR = 0;     // UART2 RX (RB14) unmap

	CNPDBbits.CNPDB14 = 1;   // Pull Down
}

void Port_Init(void)
{
    ETH_OUTPUT;
	UTIL_PWR_EN_OUTPUT;
	
    VSYSTEM_ON_OUTPUT; //VSYSTEM_POWER_ON;
	DPM_POWER_EN_OUTPUT;

    LED1_Toggle_OUTPORT;
    LED2_Toggle_OUTPORT;

    SOL1_TRIS_OUTPUT;
    SOL2_TRIS_OUTPUT;
    SOL3_TRIS_OUTPUT;
    SOL4_TRIS_OUTPUT;

	GPIO_SW_SEL0_OUTPUT;
	GPIO_SW_SEL1_OUTPUT;

	S_EXTP1_OUTPUT;
	S_EXTP2_OUTPUT;

	M_GPIO1_OUTPUT;
	M_GPIO2_OUTPUT;
	M_GPIO3_OUTPUT;
	M_GPIO4_OUTPUT;
	M_GPIO5_OUTPUT;
	M_GPIO6_OUTPUT;

	UP_BUSY2_INPUT; // GPIO8 D99X NC / MAX22005 Ready2

    KEY_BACK_INPUT;
    KEY_ESC_INPUT;
    KEY_NEXT_INPUT;
    KEY_SEND_INPUT;

    VACUUM_SENS_READ_SET;
    CYLINDER_DOWN_READ_SET;
    CYLINDER_UP_READ_SET;

    POT_SPI_CS_OUTPUT;
    POT_SPI_SCL_OUTPUT;
    POT_SPI_SDO_OUTPUT;

	PID_SEL_EN_OUTPUT;
	VLEVEL_EN_OUTPORT;

    SLOT_ID0_INPUT;
    SLOT_ID1_INPUT;
    SLOT_ID2_INPUT;
    SLOT_ID3_INPUT;

    SPI_SWITCH_OUTPUT;
    SLOT_EEP_I2C_SDA_OUTPUT;	// EEP_SDA
	SLOT_EEP_I2C_SCL_OUTPUT;	// EEP_SCL
	SLOT_EEP_WP_OUTPUT;			// EEP_WP

	//ADS8686S Line
	TI_ADC_RESET_OUTPUT;
	TI_ADC_CS_OUTPUT;
    TI_SPI_MOSI_OUTPUT;
    TI_CONVST_OUTPUT;
    TI_SPI_SCK_OUTPUT;	
	
	TI_BUSY_INPUT; 	// AD Busy
    TI_SPI_MISO_INPUT;

	DPM7K_SPI_CS_OUTPUT;
	DPM7K_SPI_CLK_OUTPUT;
	DPM7K_SPI_SDO_OUTPUT;
    DPM7K_SPI_SDI_INPUT;
	DPM_SPI_STATUS_INPUT;

	SW_IN2_OUTPUT;	// SW_IN2

    ET_EEPROM_I2C_SCL_OUTPUT;
    ET_EEPROM_I2C_OUTPUT;

	REDRIVER_I2C_SCL_OUTPUT; // REDRIVER & TEMP SENSOR
	REDRIVER_I2C_SDA_OUTPUT;

	EXT_TEMP_I2C_SCL_OUTPUT;
	EXT_TEMP_I2C_SDA_OUTPUT;

	TI_ADC_RESET_LOW;
	//TI_ADC_CS_HIGH;

	POWER_OVER_INPUT;
	SLOT_OVER_OUTPORT;

	SLOT_OVER_LOW;
/////////// D970 ADD ///////////////
	UTIL_3V3_GPIO2_OUT;
	PP12V0_5V0_UTIL_EN_OUTPUT;
	PP16V0_UTIL_EN_OUTPUT;
	FPGA_RESETB_3V3_OUTPUT;
	UTIL_3V3_GPIO5_OUT;
	VSSEL_EN_OUTPUT;
/////////// D970 ADD ///////////////

	GPIO_SW_SEL0_HIGH;
	//GPIO_SW_SEL1_LOW;    // CP-BD
	GPIO_SW_SEL1_HIGH; // OC

	VSYSTEM_ON_HIGH;
	DPM_POWER_EN_HIGH;
	VLEVEL_EN_LOW;
	UTIL_PWR_EN_OFF;

	// POTENTIOMETER SPI LINE
	POT_SPI_SDO_LOW;
	POT_SPI_SCL_LOW;
	POT_SPI_CS_HIGH;

	SPI_SWITCH_LOW;

	// DDM-S SPI LINE
	DPM7K_SPI_SDO_LOW;
	DPM7K_SPI_CLK_LOW;
	DPM7K_SPI_CS_HIGH;

	// SOL Reset
	SOL1_LOW;
	SOL2_LOW;
	SOL3_LOW;
	SOL4_LOW;

	S_EXTP1_LOW;
	S_EXTP1_LOW;

	M_GPIO1_LOW;
	M_GPIO2_LOW;
	M_GPIO3_LOW;
	M_GPIO4_LOW;
	M_GPIO5_LOW;
	M_GPIO6_LOW;

	// ReDrive I2C LINE
	REDRIVER_I2C_SCL_LOW;
	REDRIVER_I2C_SDA_LOW;

    // OC TEST
	EXT_TEMP_I2C_SCL_LOW;
	EXT_TEMP_I2C_SDA_LOW;
	
	// TO EEPROM TEST 
	//EXT_TEMP_I2C_SCL_HIGH;
	//EXT_TEMP_I2C_SDA_HIGH;

	//EEPROM_WP_LOW;
	PID_SEL_EN_HIGH;  // HIGH  : 1.2V ( PP1VX : 1.05V / Oribit )
	
	//ET_ELVSS_Range_uA_LOW; // mA Range	

	//EEPROM_I2C_SEL_LOW; //EEPROM I2C SEL -> H: cal, L: carrier
	ET_EEPROM_I2C_SCL_LOW;
	ET_EEPROM_I2C_SDA_LOW;

	//SW_IN2_HIGH; // TE ON
	SW_IN2_LOW; // TE OFF // GPIO2 OUPUT

	LED1_LOW;
	
/////////// D970 ADD ///////////////
	UTIL_3V3_GPIO2_LOW; 
	UTIL_3V3_GPIO5_LOW; 
	PP12V0_5V0_UTIL_EN_LOW; //	PP12V0_UTIL_ON_LOW; VCC_PWR_5V0_EN_LOW;
	PP16V0_UTIL_EN_LOW;     //	PN16V0_UTIL_EN_LOW;	PP16V0_UTIL_EN_LOW; 
	UTIL_PWR_EN_OFF;          //PP3V3_UTIL_EN_LOW; PP1V8_UTIL_EN_LOW; //VCC_5V_ON   == PWR_16V_EN_LOW;
	FPGA_RESETB_3V3_LOW;
	VSSEL_EN_LOW;
/////////// D970 ADD ///////////////

	TEST_LED_OUTPUT;
	TEST_LED_LOW;


}

void TOTAL_Initialized(void)
{
	char i=0;
    //appData.state = APP_STATE_INIT;
    GlobalSetting1.TCP_SOCKET_STATUS = DISABLE;
    GlobalSetting2.ipNum = 0;
    GlobalSetting1.gm_Initialize_flag = 0;
	GlobalSetting2.LED_Status = 1;

    //ADCModeSel();

    RS_DataClear(); ///UART2 Clear

		//gOthers.runningLedStatus = RUN_LED_AVC_ON;

    GlobalSetting2.Cal_Status = 0;
    versend_Flag = 0;

    ET_CAL_SENS_STATUS = NG;
    Current_measure_Type = 0;
	I_VDDEL_RANGE = 1; // 1 : mA, 2 : uA
	I_DVDDH_RANGE = 1;  // 1 : mA, 2 : uA
	I_VSSEL_RANGE = 1;  // 1 : mA, 2 : uA
	I_VDDD_RANGE = 1;  // 1 : mA, 2 : uA

    ETInfo.ET_Current_chk = 0;
	ETInfo.ET_Temp_chk = 0;

	GlobalSetting1.DPM7K_Init_Flag = 0;
	GlobalSetting1.Hz_Flag = 0;

	//PWR_SHUT_DN_HIGH;
	for (i = 0; i < CH_POS_MAX; i++) {
		gSetPower.IlimitValue[i][0] = 0;
		gSetPower.IlimitValue[i][1] = 9999999;
		gSetPower.VlimitValue[i][0] = 0;
		gSetPower.VlimitValue[i][1] = 9999999;
	}
	PocbSetting.gm_MODEL_TYPE = 0; // Carrier Temp Sensor

	ModeInfo.gm_HSize_hbyte = 0;
	ModeInfo.gm_HSize_lbyte = 0;
	
	ModeInfo.gm_VSize_hbyte = 0;
	ModeInfo.gm_VSize_lbyte = 0;
    //Video_ON;
}

/*******************************************************************************
 End of File
*/

