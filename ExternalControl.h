/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.h

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

typedef signed   char          INT8;
typedef signed   short         INT16;
typedef signed   int           INT32;
typedef signed   long long     INT64;
//typedef unsigned char          UINT8;
typedef unsigned short         UINT16;
typedef unsigned int           UINT32;
typedef unsigned long long     UINT64;


#define Input_PORT0 		0x00
#define Input_PORT1 		0x01
#define Output_PORT0 		0x02
#define Output_PORT1 		0x03
#define Polar_Invers_PORT0  0x04
#define Polar_Invers_PORT1  0x05
#define Config_PORT0 		0x06
#define Config_PORT1 		0x07

#define SLAVE_ADD1     			0xA0
#define NVRamAddress_Base  		0x0000
#define E2P_ZeroCalADC_mA_Addr	0x0000  // Range mA, Zero Cal ADC
#define E2P_Pos1Iref_mA_Addr	0x0010  // Pos1 Iref mA
#define E2P_Pos1ADC_mA_Addr		0x0020  // Pos1 ADC mA
#define E2P_Pos1avol_mA_Addr	0x0030  // pos1 a vol mA
#define E2P_Pos2Iref_mA_Addr	0x0040  // Pos2 Iref mA
#define E2P_Pos2ADC_mA_Addr		0x0050  // Pos2 ADC mA
#define E2P_Pos2avol_mA_Addr	0x0060  // pos2 a vol mA
#define E2P_Pos3Iref_mA_Addr	0x0070  // Pos3 Iref mA
#define E2P_Pos3ADC_mA_Addr		0x0080  // Pos3 ADC mA
#define E2P_Pos3avol_mA_Addr	0x0090  // pos3 a vol mA

#define E2P_ZeroCalADC_uA_Addr	0x00A0  // Range uA, Zero Cal ADC
#define E2P_Pos1Iref_uA_Addr	0x00B0  // Pos1 Iref uA
#define E2P_Pos1ADC_uA_Addr		0x00C0  // Pos1 ADC uA
#define E2P_Pos1avol_uA_Addr	0x00D0  // pos1 a vol uA

#define E2P_ChackSum_Addr		0x00E0  // ChackSum

#define RM_PAGE_WRITE_LEN    32

#define ET_LTC1859_CH0		0x8C00
#define ET_LTC1859_CH1		0xCC00
#define ET_LTC1859_CH2		0x9C00
#define ET_LTC1859_CH3		0xDC00
#define ET_LTC1859_CH4		0xA000
#define ET_LTC1859_CH5		0xE000
#define ET_LTC1859_CH6		0xB800
#define ET_LTC1859_CH7		0xF800

#define LTC1859_CH0_new		0x8C00 //intput range 0 ~ +10v //VDDEL V
#define LTC1859_CH1_new		0xC800 //intput range 0 ~ +5v //VDDEL I
#define LTC1859_CH2_new		0x9C00 //intput range 0 ~ +10v  //DDVDH V
#define LTC1859_CH3_new		0xD800 //intput range 0 ~ +5v //DDVDH I
#define LTC1859_CH4_new		0xA000 //intput range -5 ~ +5v //VSSEL V
#define LTC1859_CH5_new		0xE800 //intput range 0 ~ +5v //VSSEL I
#define LTC1859_CH6_new		0xB800 //intput range 0 ~ +10v  //VDDD V
#define LTC1859_CH7_new		0xF800 //intput range 0 ~ +5v //VDDD I

#define BURST_ADC   1

#define _mA_Rg				1
#define _uA_Rg				0


#define Debug_En	    0
#define AD_Debug		0

#define E2P_WR_EN       0
#define Limit_Debug     0


enum MODEL_TYPE{
	D993_Model = 0,
	D994_Model = 1,
	MAX_Model
};

enum Sensing_model_type
{
	SENSING_D854 = 0,
	SENSING_D954_CLT = 1,  // CLT
	SENSING_D954_BD = 2,  // BD
	SENSING_D954_AMI = 3,  // AMI
	SENSING_D954_FT = 4,  // FT
	SENSING_MODEL_MAX
};

enum Sensing_model2_type
{
	SENSING_D96X = 0,
	SENSING_D96X_CLT = 1, // CLT
	SENSING_D96X_BD = 2,  // BD
	SENSING_D96X_AMI = 3, // AMI
	SENSING_D96X_FT = 4,  // FT
	SENSING_D96X_HPK = 5, // HPK
};

enum {
	POWER_OFF = 0,
	POWER_ON
};
	

enum {
	ERR_NONE = 0,
	ERR_V_LOW,
	ERR_V_HIGH,
	ERR_I_LOW,
	ERR_I_HIGH
};


#define TI_ADC  2
#define MAX_ADC 1
#define LTC_ADC 0

typedef struct {
	int MeasAdcType;
	int MeasOnOff;
}OTHERS_PACKET;

OTHERS_PACKET gOthers;

////////////////////////////////////////////////////////////////////////////
// The header file contents:
// ADS8686 ADC Register definitions
#define  ADC_READ          (0x00)
#define  ADC_WRITE         (0x80)

#define  ADC_REG_CONFIG    (0x02 <<1)
#define  ADC_REG_CH_SEL    (0x03 <<1)
#define  ADC_REG_RNG_A1    (0x04 <<1)
#define  ADC_REG_RNG_A2    (0x05 <<1)
#define  ADC_REG_RNG_B1    (0x06 <<1)
#define  ADC_REG_RNG_B2    (0x07 <<1)
#define  ADC_REG_STATUS    (0x08 <<1)
#define  ADC_REG_ORS_A     (0x0A <<1)
#define  ADC_REG_LPF_CONF  (0x0D <<1)
#define  ADC_REG_DEV_ID    (0x10 <<1)

// SEQUENCE STACT NUM
#define  ADC_REG_SEQ_STK_0 (0x20 <<1)
#define  ADC_REG_SEQ_STK_1 (0x21 <<1)
#define  ADC_REG_SEQ_STK_2 (0x22 <<1)
#define  ADC_REG_SEQ_STK_3 (0x23 <<1)
#define  ADC_REG_SEQ_STK_4 (0x24 <<1)
#define  ADC_REG_SEQ_STK_5 (0x25 <<1)
#define  ADC_REG_SEQ_STK_6 (0x26 <<1)
#define  ADC_REG_SEQ_STK_7 (0x27 <<1)
#define  ADC_REG_SEQ_STK_8 (0x28 <<1)
#define  ADC_REG_SEQ_STK_9 (0x29 <<1)
#define  ADC_REG_SEQ_STK_10 (0x2A <<1)

#define  ADC_IN_RNG_2P5    0x01 // +- 2.5 V Range
#define  ADC_IN_RNG_5      0x02 // +- 5 V Range
#define  ADC_IN_RNG_10     0x03 // +- 10 V Range

#define  LPF_39KHz         0x00 // 39KHz : ��10V ��12V, 33KHz : ��5V ��2.5V ��6V ��3V
#define  LPF_15KHz         0x01 // 15KHz : All Range
#define  LPF_376KHz        0x02 // 376KHz: All Range

// ADC_REG_SEQ_STK_? Regs:
#define  ADC_CH_A0         0x00
#define  ADC_CH_A1         0x01
#define  ADC_CH_A2         0x02
#define  ADC_CH_A3         0x03
#define  ADC_CH_A4         0x04
#define  ADC_CH_A5         0x05
#define  ADC_CH_A6         0x06
#define  ADC_CH_A7         0x07

#define  ADC_CH_B0         0x00
#define  ADC_CH_B1         0x10
#define  ADC_CH_B2         0x20
#define  ADC_CH_B3         0x30
#define  ADC_CH_B4         0x40
#define  ADC_CH_B5         0x50
#define  ADC_CH_B6         0x60
#define  ADC_CH_B7         0x70

#define  ADC_CH_A_AVDD     0x08
#define  ADC_CH_B_AVDD     0x80

#define  ADC_CH_A_ALDO     0x09
#define  ADC_CH_B_ALDO     0x90

#define  ADC_CH_A_AAAA     0x0B
#define  ADC_CH_B_5555     0xB0

#define  SSREN             0x01

//Config Reg:
#define  SDEF              0x80
#define  BURSTEN           0x40
#define  SEQEN             0x20
// Bits 4-2: OSR
#define  OSR_0             (0x00 <<2)  // No oversampling / OS Disbaled
#define  OSR_2             (0x01 <<2)
#define  OSR_4             (0x02 <<2)
#define  OSR_8             (0x03 <<2)
#define  OSR_16            (0x04 <<2)
#define  OSR_32            (0x05 <<2)
#define  OSR_64            (0x06 <<2)
#define  OSR_128           (0x07 <<2)

#define  STATUSEN          0x02
//#define  CRCEN             0x01

void setup_pins(void);
unsigned int PID_ADC_SCAN(unsigned int *data);


void Buzz_Toggle(void);
unsigned char MAKE32To8(unsigned int nVAL,unsigned char vPOS);
unsigned char MAKE16To8(unsigned int nVAL,unsigned char vPOS);
unsigned short StringTonum(char cipher100, char cipher10, char cipher1);

unsigned short ET_LTC1859_ADC_Transmit(char devNum, unsigned short data);
extern void AD_measure(unsigned char cnt);
extern void AD_measure_SINGLE(unsigned char cnt, unsigned char Type);
extern void AD_meaure_HW_Limit(unsigned char cnt);


void MeasADC_Type(void);

void MAX22005_write_SPI_1Byte(unsigned char data);
void MAX22005_write_SPI_4byte(unsigned char dev_num, unsigned char Addr, unsigned int nRegData);

void ADS8686_write_SPI_1Byte(unsigned char data);
void ADS8686_write_SPI_2Byte(unsigned char dev_num, unsigned short nRegData);
extern int ADS8686_ADC_Scan_chkBusy(unsigned char dev_num);
unsigned short ADS8686_ADC_Transmit(char devNum, unsigned short data);
void ADS8686_Measure_D99X(unsigned char cnt);

void ADS8686_Measure_X4022(unsigned char cnt, unsigned char mCH);

void TI_VGLO_ConfigADC(void);
unsigned short TI_VGLO_ADC_ET(unsigned char  dev_num, unsigned char ch);

void MAX_Measure_D854(unsigned char cnt);

void Zero_cal_Func(char range);
void Revision_Func(char range, char pos_selec, float *calinfo);
void ET_EEP_i2c_Start(void);
void ET_EEP_i2c_Stop(void);
unsigned char ET_EEP_i2c_write(unsigned char data);
unsigned char ET_EEP_i2c_read(unsigned char ack);
void ET_EEP_write_i2c_Main(unsigned char slave_address, unsigned short address, unsigned char *command, unsigned short byte);
void  ET_EEP_read_i2c_Main(unsigned char slave_address, unsigned short address, unsigned char *buffer, unsigned short byte);
void ET_EEP_Write_TOTAL(unsigned char slave_address, unsigned short address, unsigned char *buffer, unsigned short count);
void ET_INFO_Sequens_Write(int *data, unsigned short Addre, char Count);
void ET_INFO_SELEC_READ(int *data, unsigned short Addre, unsigned short Count);
extern void ET_INFO_SEQ_READ(void);

void ET_TEMP_I2C_ONOFF(unsigned char onoff);
void ET_EEPROM_I2C_ONOFF(unsigned char mode);
void TI_ADC_SPI_ONOFF(unsigned char mode);
void REDRIVER_I2C_ONOFF(unsigned char onoff);
void PID_ADC_ONOFF(unsigned char onoff);


/* *****************************************************************************
 End of File
 */
