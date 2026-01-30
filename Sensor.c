
#include <stdio.h>
#include <stdlib.h>
#include "app.h"
#include "io_define.h"
#include "Delay_control.h"
#include "ExternalControl.h"
#include "Uart_Community.h"
#include "I2C.h"
#include <time.h>  


float Main_con[8] = {0,};
float Sub_con[8] = {0,};
unsigned char Main_Vacuum = 0;
unsigned char Sub_Vacuum = 0;
 
unsigned char temp = 0;
unsigned char Read = 0;
unsigned char CH_Check = 0;

//GlobalSetting1.Debug1 = 1;


#if 0
#define POLYNOMIAL 0x07

void generate_crc8_table(unsigned char table[256]) {
    for (int i = 0; i < 256; i++) {
        unsigned char crc = i;
        for (int j = 0; j < 8; j++) {
            if (crc & 0x80)
                crc = (crc << 1) ^ POLYNOMIAL;
            else
                crc <<= 1;
        }
        table[i] = crc;
    }
}

int main() {
    unsigned char crc8_table[256];
    generate_crc8_table(crc8_table);

    printf("const unsigned char crc8_table[256] = {\n    ");
    for (int i = 0; i < 256; i++) {
        printf("0x%02X", crc8_table[i]);
        if (i != 255) printf(", ");
        if ((i + 1) % 16 == 0) printf("\n    ");
    }
    printf("};\n");

    return 0;
}
#endif


const unsigned char crc8_table[256]= //CRC table (Please don't change this value)
{
	// 0x00 ~0x0F
	0x00, 0x07, 0x0E, 0x09, 0x1C, 0x1B, 0x12, 0x15, 0x38, 0x3F, 0x36, 0x31, 0x24, 0x23, 0x2A, 0x2D,
	// 0x10 ~0x1F
	0x70, 0x77, 0x7E, 0x79, 0x6C, 0x6B, 0x62, 0x65, 0x48, 0x4F, 0x46, 0x41, 0x54, 0x53, 0x5A, 0x5D,
	// 0x20 ~0x2F
	0xE0, 0xE7, 0xEE, 0xE9, 0xFC, 0xFB, 0xF2, 0xF5, 0xD8, 0xDF, 0xD6, 0xD1, 0xC4, 0xC3, 0xCA, 0xCD,
	// 0x30 ~0x3F
	0x90, 0x97, 0x9E, 0x99, 0x8C, 0x8B, 0x82, 0x85, 0xA8, 0xAF, 0xA6, 0xA1, 0xB4, 0xB3, 0xBA, 0xBD,
	// 0x40 ~0x4F
	0xC7, 0xC0, 0xC9, 0xCE, 0xDB, 0xDC, 0xD5, 0xD2, 0xFF, 0xF8, 0xF1, 0xF6, 0xE3, 0xE4, 0xED, 0xEA,
	// 0x50 ~0x5F
	0xB7, 0xB0, 0xB9, 0xBE, 0xAB, 0xAC, 0xA5, 0xA2, 0x8F, 0x88, 0x81, 0x86, 0x93, 0x94, 0x9D, 0x9A,
	// 0x60 ~0x6F
	0x27, 0x20, 0x29, 0x2E, 0x3B, 0x3C, 0x35, 0x32, 0x1F, 0x18, 0x11, 0x16, 0x03, 0x04, 0x0D, 0x0A,
	// 0x70 ~0x7F
	0x57, 0x50, 0x59, 0x5E, 0x4B, 0x4C, 0x45, 0x42, 0x6F, 0x68, 0x61, 0x66, 0x73, 0x74, 0x7D, 0x7A,
	// 0x80 ~0x8F
	0x89, 0x8E, 0x87, 0x80, 0x95, 0x92, 0x9B, 0x9C, 0xB1, 0xB6, 0xBF, 0xB8, 0xAD, 0xAA, 0xA3, 0xA4,
	// 0x90 ~0x9F
	0xF9, 0xFE, 0xF7, 0xF0, 0xE5, 0xE2, 0xEB, 0xEC, 0xC1, 0xC6, 0xCF, 0xC8, 0xDD, 0xDA, 0xD3, 0xD4,
	// 0xA0 ~0xAF
	0x69, 0x6E, 0x67, 0x60, 0x75, 0x72, 0x7B, 0x7C, 0x51, 0x56, 0x5F, 0x58, 0x4D, 0x4A, 0x43, 0x44,
	// 0xB0 ~0xBF
	0x19, 0x1E, 0x17, 0x10, 0x05, 0x02, 0x0B, 0x0C, 0x21, 0x26, 0x2F, 0x28, 0x3D, 0x3A, 0x33, 0x34,
	// 0xC0 ~0xCF
	0x4E, 0x49, 0x40, 0x47, 0x52, 0x55, 0x5C, 0x5B, 0x76, 0x71, 0x78, 0x7F, 0x6A, 0x6D, 0x64, 0x63,
	// 0xD0 ~0xDF
	0x3E, 0x39, 0x30, 0x37, 0x22, 0x25, 0x2C, 0x2B, 0x06, 0x01, 0x08, 0x0F, 0x1A, 0x1D, 0x14, 0x13,
	// 0xE0 ~0xEF
	0xAE, 0xA9, 0xA0, 0xA7, 0xB2, 0xB5, 0xBC, 0xBB, 0x96, 0x91, 0x98, 0x9F, 0x8A, 0x8D, 0x84, 0x83,
	// 0xF0 ~0xFF
	0xDE, 0xD9, 0xD0, 0xD7, 0xC2, 0xC5, 0xCC, 0xCB, 0xE6, 0xE1, 0xE8, 0xEF, 0xFA, 0xFD, 0xF4, 0xF3 
};

#if 0
void MLX90614_PEC_READ(unsigned char CMD, unsigned char CH)
{
	unsigned char MLX_data[3] = {0,};
	unsigned char pec_array[5] = {0,};
	unsigned char i = 0;

	GlobalSetting1.PEC = 0;
	
	MLX_I2C_Read(MLX90614, CMD, MLX_data, 3);

	if(GlobalSetting1.Debug1 == 1)
	{
		for(i = 0; i < 3; i++){
			printf("MLX90614 Read [0x%2X][%d] : 0x%02X\r\n", CMD, i, MLX_data[i]);
		}
	}
	
	pec_array[0] = 0xB4; // MLX90614 Slave_ADDR(0x5A) Write
	pec_array[1] = CMD; // Commend Ram ADDR, EEPROM 0x20 + ADDR
	pec_array[2] = 0xB5; // MLX90614 Slave_ADDR(0x5A) Read
	pec_array[3] = MLX_data[0]; // LSB
	pec_array[4] = MLX_data[1]; // MSB

	if(GlobalSetting1.Debug1 == 1)
	{
		printf("MLX90614 LSB:0x%02X, MSB:0x%02X\r\n", pec_array[3], pec_array[4]);
	}

    for(i=0; i<5; i++)
    {
        GlobalSetting1.PEC = crc8_table[(GlobalSetting1.PEC ^ pec_array[i])];
    }
	//printf("MLX90614 CRC8 READ SUM : 0x%04X\r\n", GlobalSetting1.PEC);
}

void PEC_Calculator(unsigned char CMD, unsigned char data1, unsigned char data2)
{
	unsigned char pec_array[5] = {0,};
	unsigned char i = 0;

	GlobalSetting1.PEC_CAL = 0;

	pec_array[0] = 0xB4; // MLX90614 Slave_ADDR(0x5A) Write
	pec_array[1] = CMD; // Commend Ram ADDR, EEPROM 0x20 + ADDR
	pec_array[2] = data1; // LSB
	pec_array[3] = data2; // MSB

	//printf("\r\n pec_array[0]: 0x%02X, [1]: 0x%02X, [2]: 0x%02X, [3]: 0x%02X\r\n", pec_array[0], pec_array[1], pec_array[2], pec_array[3]);
	//printf("\r\n");

	for(i=0; i<4; i++){
		GlobalSetting1.PEC_CAL = crc8_table[(GlobalSetting1.PEC_CAL ^ pec_array[i])];	
	}
	printf("MLX90614 CRC8 WRITE SUM : 0x%04X\r\n", GlobalSetting1.PEC_CAL);
}

void MLX_EEP_Unlock_Init( unsigned char CH )
{
	unsigned char Unlock[2];
	unsigned char i, Unlock_PEC;
	unsigned char Un_PEC[1];

	Unlock[0] = MLX90614;
	Unlock[1] = 0x60; // 0x0F Unlock Command

	for(i=0; i<2; i++)	{
		Unlock_PEC = crc8_table[(Unlock_PEC^Unlock[i])];		
	}
	printf("MLX90614 CRC8 Unlock SUM : 0x%04X\r\n", Unlock_PEC);
	Un_PEC[0] = Unlock_PEC;
	
	MLX_I2C_Write(MLX90614, 0x60, Un_PEC, 1);
}

void MLX90614_Em_Calculator( float E_new )
{
	GlobalSetting1.NEW_Em = 0;
	GlobalSetting1.NEW_Em_DATA = 0;
	
	GlobalSetting1.NEW_Em = (float)((65536*E_new)-1); // EEPROM 0x04 Emissivity
	//printf("OLD_Em : %d, OLD_Em_data : %d, NEW_Em : %d\r\n", GlobalSetting1.OLD_Em, GlobalSetting1.OLD_Em_DATA, GlobalSetting1.NEW_Em);
	GlobalSetting1.NEW_Em_DATA = ((float)GlobalSetting1.OLD_Em/(float)GlobalSetting1.NEW_Em)*GlobalSetting1.OLD_Em_DATA; // EEPROM 0x0F data
	//printf("New Emissivity[0x04] : 0x%04X, [0x0F] : 0x%04X \r\n", GlobalSetting1.NEW_Em, GlobalSetting1.NEW_Em_DATA);
}

void MLX90614_emissivity_Write( float E, unsigned char CH )
{
	float New_E = 0;
	unsigned char EEP_CLR[3] = {0,};
	unsigned char MLX_Em[3] = {0,};
	unsigned char MLX_Em_data[3] = {0,};
	
	New_E = E*0.01;

	printf("New_E : %.4f\r\n", New_E);

	MLX90614_Em_Calculator(New_E);

	MLX_Em[0] = GlobalSetting1.NEW_Em;  // LSB
	MLX_Em[1] = GlobalSetting1.NEW_Em>>8; // MSB
	MLX_Em_data[0] = GlobalSetting1.NEW_Em_DATA; // LSB
	MLX_Em_data[1] = GlobalSetting1.NEW_Em_DATA>>8; // MSB

	//printf("MLX_Em[LSB] : 0x%02X, MLX_Em[MSB] : 0x%02X \r\n", MLX_Em[0], MLX_Em[1]);
	//printf("MLX_Em_data[LSB] : 0x%02X, MLX_Em_data[MSB] : 0x%02X \r\n", MLX_Em_data[0], MLX_Em_data[1]);

	#if 1
	//MLX_EEP_Unlock_Init();
	PEC_Calculator(Em_eep_CMD, 0x00, 0x00);
	//printf("Em_eep_CLR_PEC : 0x%2X\r\n",GlobalSetting1.PEC_CAL);
	EEP_CLR[0] = 0x00;
	EEP_CLR[1] = 0x00;
	EEP_CLR[2] = GlobalSetting1.PEC_CAL;
	//printf("EEP_CLR[0] : 0x%02X, EEP_CLR[1] : 0x%02X, EEP_CLR[2] : 0x%02X\r\n",EEP_CLR[0], EEP_CLR[1], EEP_CLR[2]);
	MLX_I2C_Write(MLX90614, Em_eep_CMD, EEP_CLR, 3);
	delay_m(10);
	
	PEC_Calculator(Em_eep_CMD, MLX_Em[0], MLX_Em[1]);
	//printf("Em_eep_NEW_PEC : 0x%2X\r\n",GlobalSetting1.PEC_CAL);
	MLX_Em[2] = GlobalSetting1.PEC_CAL;
	//printf("MLX_Em[0] : 0x%02X, MLX_Em[1] : 0x%02X, MLX_Em[2] : 0x%02X\r\n",MLX_Em[0], MLX_Em[1], MLX_Em[2]);
	MLX_I2C_Write(MLX90614, Em_eep_CMD, MLX_Em, 3);
	delay_m(10);
	
	PEC_Calculator(Em_data_CMD, 0x00, 0x00);
	//printf("Em_data_CLR_PEC : 0x%2X\r\n",GlobalSetting1.PEC_CAL);
	EEP_CLR[0] = 0x00;
	EEP_CLR[1] = 0x00;
	EEP_CLR[2] = GlobalSetting1.PEC_CAL;
	//printf("EEP_CLR[0] : 0x%02X, EEP_CLR[1] : 0x%02X, EEP_CLR[2] : 0x%02X\r\n",EEP_CLR[0], EEP_CLR[1], EEP_CLR[2]);
	MLX_I2C_Write(MLX90614, Em_data_CMD, EEP_CLR, 3);

	delay_m(10);
	
	PEC_Calculator(Em_data_CMD, MLX_Em_data[0], MLX_Em_data[1]);
	//printf("Em_data_NEW_PEC : 0x%2X\r\n",GlobalSetting1.PEC_CAL);
	MLX_Em_data[2] = GlobalSetting1.PEC_CAL;
	//printf("MLX_Em_data[0] : 0x%02X, MLX_Em_data[1] : 0x%02X, MLX_Em_data[2] : 0x%02X\r\n",MLX_Em_data[0], MLX_Em_data[1], MLX_Em_data[2]);
	MLX_I2C_Write(MLX90614, Em_data_CMD, MLX_Em_data, 3);

	delay_m(10);

	#endif
}

void MLX90614_emissivity(       unsigned char   Em_Val, unsigned char CH)
{
	unsigned char Em[3] = {0,};
	unsigned char Em_data[3] = {0,};
	unsigned short Em_Result = 0;
	unsigned short Em_data_Result = 0;

	MLX_I2C_Read(MLX90614, Em_eep_CMD, Em, 3); MLX90614_PEC_READ(Em_eep_CMD, 1);

	if(GlobalSetting1.PEC == Em[2])
	{
		GlobalSetting1.OLD_Em = (Em[1]<<8 | Em[0]);
		printf("MLX90614 OLD Emissivity : 0x%04X\r\n", GlobalSetting1.OLD_Em);
	}
	else
	{
		printf("MLX90614 OLD Emissivity NG : 0x%04X\r\n", GlobalSetting1.OLD_Em);
	}

	MLX_I2C_Read(MLX90614, Em_data_CMD, Em_data, 3); MLX90614_PEC_READ(Em_data_CMD, 1);

	if(GlobalSetting1.PEC == Em_data[2])
	{
		GlobalSetting1.OLD_Em_DATA = (Em_data[1]<<8 | Em_data[0]);
		printf("MLX90614 OLD Emissivity DATA : 0x%04X\r\n", GlobalSetting1.OLD_Em_DATA);
	}
	else
	{
		printf("MLX90614 OLD Emissivity DATA NG \r\n");
	}

	MLX90614_emissivity_Write(Em_Val, 1);

	printf("MLX90614 Emissivity Result\r\n");

	MLX_I2C_Read(MLX90614, Em_eep_CMD, Em, 3); MLX90614_PEC_READ(Em_eep_CMD, 1);
	
	if(GlobalSetting1.PEC == Em[2])
	{
		Em_Result = (Em[1]<<8 | Em[0]);
		printf("0x04 : 0x%04X\r\n", Em_Result);
	}
	else
	{
		printf("0x04 : NG\r\n");
	}

	MLX_I2C_Read(MLX90614, Em_data_CMD, Em_data, 3); MLX90614_PEC_READ(Em_data_CMD, 1);

	if(GlobalSetting1.PEC == Em_data[2])
	{
		Em_data_Result = (Em_data[1]<<8 | Em_data[0]);
		printf("0x0F : 0x%04X\r\n", Em_data_Result);
	}
	else
	{
		printf("0x0F : NG\r\n");
	}
	printf("\r\n");
	
}


void MLX90614_Temp(unsigned char CMD, unsigned char CH)
{
	unsigned int Tempdata;
	unsigned char MLX_Temp[3] = {0,};
	int Temp_Value;

	MLX_I2C_Read(MLX90614, CMD, MLX_Temp, 3); 
	MLX90614_PEC_READ(CMD, 1);

	if(GlobalSetting1.PEC == MLX_Temp[2])
	{
		Tempdata = (MLX_Temp[1]<<8 | MLX_Temp[0]);
		//printf("TEMP_DATA : 0x%04X\r\n", Tempdata);
		GlobalSetting1.C_Temp = (Tempdata * 0.02) -273.15;
		 
		//printf("Temp1 : %.2f\r\n", GlobalSetting1.C_Temp);
	}
	else{
		GlobalSetting1.C_Temp = 0;

		/*Temp_Value = rand() % 10000;
		GlobalSetting1.C_Temp = (float)Temp_Value / 100;

		printf("Random_Temp : %.2f\r\n", GlobalSetting1.C_Temp);*/
	}
	SendTempPack(0, GlobalSetting1.C_Temp);
}

// ê°œì„ ëœ MLX90614_Temp (ì¤‘ë³µ ì½ê¸° ì œê±° + PEC ê³„ì‚° ë‚´ìž¥)
void MLX90614_Temp(unsigned char CMD, unsigned char CH)
{
    unsigned int Tempdata;
    unsigned char MLX_Temp[3] = {0,};
    unsigned char pec_array[5] = {0,};
    int i;

	if(PocbSetting.gm_MODEL_TYPE == 0){
	    if (MLX_I2C_Read(MLX90614, CMD, MLX_Temp, 3) != 0) 
		{
	        GlobalSetting1.C_Temp = 0;
	        SendTempPack(0, GlobalSetting1.C_Temp);
	        return;
	    }
	}
	else
	{
	    if (EXT_MLX_I2C_Read(MLX90614, CMD, MLX_Temp, 3) != 0) 
		{
	        GlobalSetting1.C_Temp = 0;
	        SendTempPack(0, GlobalSetting1.C_Temp);
	        return;
	    }
	}

    // PEC ê³„ì‚°
    pec_array[0] = 0xB4; // write address
    pec_array[1] = CMD;
    pec_array[2] = 0xB5; // read address
    pec_array[3] = MLX_Temp[0]; // LSB
    pec_array[4] = MLX_Temp[1]; // MSB

    GlobalSetting1.PEC = 0;
    for (i = 0; i < 5; i++) {
        GlobalSetting1.PEC = crc8_table[(GlobalSetting1.PEC ^ pec_array[i])];
    }

    if (GlobalSetting1.PEC == MLX_Temp[2]) {
        Tempdata = (MLX_Temp[1] << 8) | MLX_Temp[0];
        GlobalSetting1.C_Temp = (Tempdata * 0.02) - 273.15;
    } else {
        GlobalSetting1.C_Temp = 0;
    }

	//printf("Temp1 : %.2f\r\n", GlobalSetting1.C_Temp);
    SendTempPack(0, GlobalSetting1.C_Temp);
}


void MLX_EEP_READ_TEST(void)
{
	unsigned char EEP_READ[3] = {0,};
	unsigned char i = 0;

	if(PocbSetting.gm_MODEL_TYPE == 0)
	{
		for(i = 0x20; i <0x40; i++)
		{
			MLX_I2C_Read(MLX90614, i, EEP_READ, 3);
			printf("EEP READ[0x%02X] = 0x%02X, 0x%02X, 0x%02X\r\n", i, EEP_READ[0], EEP_READ[1], EEP_READ[2]);
		}
	}
	else
	{
		for(i = 0x20; i <0x40; i++)
		{
			EXT_MLX_I2C_Read(MLX90614, i, EEP_READ, 3);
			printf("EEP READ[0x%02X] = 0x%02X, 0x%02X, 0x%02X\r\n", i, EEP_READ[0], EEP_READ[1], EEP_READ[2]);
		}
	}
	printf("\r\n");
}

#else

void InitRandom()
{
    srand(time(NULL)); // ½Ãµå ÃÊ±âÈ­´Â ´Ü ÇÑ ¹ø¸¸ ¼öÇà
}

//------------------------------------------------------
// Unified MLX90614 I2C Access (Internal/External Auto Select)
//------------------------------------------------------
int MLX_Read(unsigned char addr, unsigned char cmd, unsigned char* data, unsigned char size)
{
    if (PocbSetting.gm_MODEL_TYPE == 0)
        return MLX_I2C_Read(addr, cmd, data, size); // CARRIER
    else
        return EXT_MLX_I2C_Read(addr, cmd, data, size); // ET
}

int MLX_Read_ALL(unsigned char CH, unsigned char addr, unsigned char cmd, unsigned char* data, unsigned char size)
{
    if (CH == 0)
        return MLX_I2C_Read(addr, cmd, data, size);
    else
        return EXT_MLX_I2C_Read(addr, cmd, data, size);
}


void MLX_Write(unsigned char addr, unsigned char cmd, unsigned char* data, unsigned char size)
{
    if (PocbSetting.gm_MODEL_TYPE == 0)     MLX_I2C_Write(addr, cmd, data, size);
    else									EXT_MLX_I2C_Write(addr, cmd, data, size);
}


//------------------------------------------------------
// CRC8 PEC Calculation
//------------------------------------------------------
unsigned char MLX_CalcPEC(unsigned char *arr, unsigned char len)
{
    unsigned char pec = 0;
    int i;
    for (i = 0; i < len; i++)
        pec = crc8_table[(pec ^ arr[i])];
    return pec;
}


//------------------------------------------------------
// Read PEC + Store Result
//------------------------------------------------------
void MLX90614_PEC_READ(unsigned char CMD)
{
    unsigned char buf[3];
    unsigned char arr[5];

    GlobalSetting1.PEC = 0;

    MLX_Read(MLX90614, CMD, buf, 3);

    // PEC array: Write Addr + CMD + Read Addr + LSB + MSB
    arr[0] = 0xB4;
    arr[1] = CMD;
    arr[2] = 0xB5;
    arr[3] = buf[0];
    arr[4] = buf[1];

    GlobalSetting1.PEC = MLX_CalcPEC(arr, 5);
}


//------------------------------------------------------
// PEC Calculator for EEPROM Write
//------------------------------------------------------
void PEC_Calculator(unsigned char CMD, unsigned char data1, unsigned char data2)
{
    unsigned char arr[4];

    arr[0] = 0xB4;
    arr[1] = CMD;
    arr[2] = data1;
    arr[3] = data2;

    GlobalSetting1.PEC_CAL = MLX_CalcPEC(arr, 4);
    printf("PEC write result : 0x%04X\r\n", GlobalSetting1.PEC_CAL);
}


//------------------------------------------------------
// Unlock EEPROM
//------------------------------------------------------
void MLX_EEP_Unlock_Init(void)
{
    unsigned char arr[2] = { MLX90614, 0x60 };
    unsigned char pec = MLX_CalcPEC(arr, 2);

    unsigned char pec_data[1] = { pec };

    printf("EEP Unlock PEC : 0x%02X\r\n", pec);

    MLX_Write(MLX90614, 0x60, pec_data, 1);
}


//------------------------------------------------------
// Emissivity Calculation
//------------------------------------------------------
void MLX90614_Em_Calculator(float E_new)
{
    GlobalSetting1.NEW_Em = (unsigned short)((65536 * E_new) - 1);
    GlobalSetting1.NEW_Em_DATA = 
        (float)GlobalSetting1.OLD_Em / (float)GlobalSetting1.NEW_Em * GlobalSetting1.OLD_Em_DATA;
}


//------------------------------------------------------
// Write Emissivity
//------------------------------------------------------
void MLX90614_emissivity_Write(float E)
{
    float New_E = E * 0.01f;

    unsigned char clr[3];
    unsigned char val1[3];
    unsigned char val2[3];

    MLX90614_Em_Calculator(New_E);

    val1[0] = (unsigned char)(GlobalSetting1.NEW_Em);
    val1[1] = (unsigned char)(GlobalSetting1.NEW_Em >> 8);

    val2[0] = (unsigned char)(GlobalSetting1.NEW_Em_DATA);
    val2[1] = (unsigned char)(GlobalSetting1.NEW_Em_DATA >> 8);

    // Clear EE 0x04
    PEC_Calculator(Em_eep_CMD, 0x00, 0x00);
    clr[0] = clr[1] = 0x00;
    clr[2] = GlobalSetting1.PEC_CAL;
    MLX_Write(MLX90614, Em_eep_CMD, clr, 3);
    delay_m(10);

    // Write EE 0x04
    PEC_Calculator(Em_eep_CMD, val1[0], val1[1]);
    val1[2] = GlobalSetting1.PEC_CAL;
    MLX_Write(MLX90614, Em_eep_CMD, val1, 3);
    delay_m(10);

    // Clear EE 0x0F
    PEC_Calculator(Em_data_CMD, 0x00, 0x00);
    clr[2] = GlobalSetting1.PEC_CAL;
    MLX_Write(MLX90614, Em_data_CMD, clr, 3);
    delay_m(10);

    // Write EE 0x0F
    PEC_Calculator(Em_data_CMD, val2[0], val2[1]);
    val2[2] = GlobalSetting1.PEC_CAL;
    MLX_Write(MLX90614, Em_data_CMD, val2, 3);
    delay_m(10);
}


//------------------------------------------------------
// Read & Update Emissivity
//------------------------------------------------------
void MLX90614_emissivity(unsigned char Em_Val)
{
    unsigned char buf1[3], buf2[3];

    // Read old values
    MLX_Read(MLX90614, Em_eep_CMD, buf1, 3);
    MLX90614_PEC_READ(Em_eep_CMD);

    if (GlobalSetting1.PEC == buf1[2])
	{
        GlobalSetting1.OLD_Em = (buf1[1] << 8) | buf1[0];
    }

    MLX_Read(MLX90614, Em_data_CMD, buf2, 3);
    MLX90614_PEC_READ(Em_data_CMD);

    if (GlobalSetting1.PEC == buf2[2])
	{
        GlobalSetting1.OLD_Em_DATA = (buf2[1] << 8) | buf2[0];
		// If OLD_Em_DATA is 0, initialize to 1 to avoid zero multiplication
	    if(GlobalSetting1.OLD_Em_DATA == 0)
	    {
	        printf("OLD_Em_DATA is 0, initializing to 1 for emissivity calculation.\r\n");
	        GlobalSetting1.OLD_Em_DATA = 1; 
	    }
    }

    // Write new
    MLX90614_emissivity_Write(Em_Val);

    // Read again for result
    MLX_Read(MLX90614, Em_eep_CMD, buf1, 3);
    MLX90614_PEC_READ(Em_eep_CMD);

    MLX_Read(MLX90614, Em_data_CMD, buf2, 3);
    MLX90614_PEC_READ(Em_data_CMD);
}

void MLX90614_emissivity_Read(void)
{
    unsigned char buf1[3], buf2[3];

#if 0
    // Read old values
    MLX_Read(MLX90614, Fcty_Em_CMD, buf1, 3);
    MLX90614_PEC_READ(Fcty_Em_CMD);

    if (GlobalSetting1.PEC == buf1[2])
	{
        GlobalSetting1.OLD_Em = (buf1[1] << 8) | buf1[0];
		printf("factory Em_eep_CMD = 0x%02X, 0x%02X, 0x%02X\r\n", buf1[0], buf1[1], buf1[2]);
    }
	else
		printf("factory Em_eep_CMD pec mismatching\r\n");

    MLX_Read(MLX90614, Fcty_Em_DATA, buf2, 3);
    MLX90614_PEC_READ(Fcty_Em_DATA);

    if (GlobalSetting1.PEC == buf2[2])
    {
        GlobalSetting1.OLD_Em_DATA = (buf2[1] << 8) | buf2[0];
    	printf("factory Em_data_CMD = 0x%02X, 0x%02X, 0x%02X\r\n", buf2[0], buf2[1], buf2[2]);
    }
	else
		printf("factory Em_data_CMD pec mismatching\r\n");

#else
	// Read old values
    MLX_Read(MLX90614, Em_eep_CMD, buf1, 3);
    MLX90614_PEC_READ(Em_eep_CMD);

    if (GlobalSetting1.PEC == buf1[2])
        GlobalSetting1.OLD_Em = (buf1[1] << 8) | buf1[0];

	printf("Em_eep_CMD = 0x%02X, 0x%02X, 0x%02X\r\n", buf1[0], buf1[1], buf1[2]);

    MLX_Read(MLX90614, Em_data_CMD, buf2, 3);
    MLX90614_PEC_READ(Em_data_CMD);

    if (GlobalSetting1.PEC == buf2[2])
        GlobalSetting1.OLD_Em_DATA = (buf2[1] << 8) | buf2[0];

	printf("Em_data_CMD = 0x%02X, 0x%02X, 0x%02X\r\n", buf2[0], buf2[1], buf2[2]);
#endif
}


// MLX90614 EEPROM Factory Reset
void MLX90614_Factory_Reset(void)
{
    unsigned char data[3] = {0,};
    unsigned char pec_array[5] = {0,};
    unsigned char i;
    unsigned char unlock_cmd = 0x60;
    unsigned char PEC = 0;

    // 1 Unlock EEPROM
    PEC = 0;
    pec_array[0] = MLX90614;       // Slave address Write 0x5A << 1
    pec_array[1] = unlock_cmd;      // Unlock command
    for(i=0; i<2; i++) {
        PEC = crc8_table[PEC ^ pec_array[i]];
    }
    data[0] = PEC;
    MLX_Write(MLX90614, unlock_cmd, data, 1); // Unlock EEPROM
    delay_m(10);

    // 2 Reset Emissivity EEPROM 0x04 to 1.0 (0xFFFF)
    data[0] = 0xFF; // LSB
    data[1] = 0xFF; // MSB
    PEC = 0;
    pec_array[0] = MLX90614;   // Slave Write
    pec_array[1] = 0x24;       // EEPROM 0x04
    pec_array[2] = (data[0]);  // LSB
    pec_array[3] = (data[1]);  // MSB
    for(i=0; i<4; i++){
        PEC = crc8_table[PEC ^ pec_array[i]];
    }
    data[2] = PEC;             // PEC
    MLX_Write(MLX90614, 0x24, data, 3);
    delay_m(10);

    // 3 Reset Emissivity Data EEPROM 0x0F to 0xFFFF
    data[0] = 0x00; 
    data[1] = 0x00;
    PEC = 0;
    pec_array[0] = MLX90614;
    pec_array[1] = 0x2F;
    pec_array[2] = data[0];
    pec_array[3] = data[1];
    for(i=0; i<4; i++){
        PEC = crc8_table[PEC ^ pec_array[i]];
    }
    data[2] = PEC;
    MLX_Write(MLX90614, 0x2F, data, 3);
    delay_m(10);

    printf("MLX90614 Factory Reset Done!\r\n");
}


//------------------------------------------------------
// Temperature Read (Simplified)
//------------------------------------------------------
void MLX90614_Temp(unsigned char CMD, unsigned char CH)
{
    unsigned char tbuf[3];
    unsigned char arr[5];
    unsigned int raw;

    if (MLX_Read(MLX90614, CMD, tbuf, 3) != 0) {
        GlobalSetting1.C_Temp = 0;
        SendTempPack(PocbSetting.gm_MODEL_TYPE, 0);
        return;
    }

    arr[0] = 0xB4;
    arr[1] = CMD;
    arr[2] = 0xB5;
    arr[3] = tbuf[0];
    arr[4] = tbuf[1];

    GlobalSetting1.PEC = MLX_CalcPEC(arr, 5);

    if (GlobalSetting1.PEC == tbuf[2]) {
        raw = (tbuf[1] << 8) | tbuf[0];
        GlobalSetting1.C_Temp = (raw * 0.02f) - 273.15f;
    } else {
        GlobalSetting1.C_Temp = 0;
    }

    SendTempPack(PocbSetting.gm_MODEL_TYPE, GlobalSetting1.C_Temp);
}

void MLX90614_Temp_ALL(unsigned char CMD, unsigned char CH)
{
    unsigned char tbuf[3];
    unsigned char arr[5];
    unsigned int raw;

    if (MLX_Read_ALL(CH, MLX90614, CMD, tbuf, 3) != 0) {
        GlobalSetting1.C_Temp = 0;
        SendTempPack(CH, 0);
        return;
    }

    arr[0] = 0xB4;
    arr[1] = CMD;
    arr[2] = 0xB5;
    arr[3] = tbuf[0];
    arr[4] = tbuf[1];

    GlobalSetting1.PEC = MLX_CalcPEC(arr, 5);

    if (GlobalSetting1.PEC == tbuf[2]) {
        raw = (tbuf[1] << 8) | tbuf[0];
        GlobalSetting1.C_Temp = (raw * 0.02f) - 273.15f;
    } else {
        GlobalSetting1.C_Temp = 0;
    }

    SendTempPack(CH, GlobalSetting1.C_Temp);
}



//------------------------------------------------------
// EEPROM Test Read
//------------------------------------------------------
void MLX_EEP_READ_TEST(void)
{
    unsigned char buf[3];
	unsigned char i;

    for (i = 0x20; i < 0x40; i++)
    {
        MLX_Read(MLX90614, i, buf, 3);
        printf("EEP[0x%02X] = 0x%02X, 0x%02X, 0x%02X\r\n",
               i, buf[0], buf[1], buf[2]);
    }

    printf("\r\n");
}


#endif

