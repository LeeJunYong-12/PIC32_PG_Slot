

#ifndef __Sensor_H__
#define __Sensor_H__

extern float Main_con[8];
extern float Sub_con[8];

#endif



extern void MLX90614_PEC_READ(unsigned char CMD, unsigned char CH);

void PEC_Calculator(unsigned char CMD, unsigned char data1, unsigned char data2);
void MLX_EEP_Unlock_Init( unsigned char CH );

void MLX90614_Em_Calculator( float E_new );
void MLX90614_emissivity_Write( float E, unsigned char CH );
void MLX90614_emissivity(       unsigned char   Em_Val, unsigned char CH);

extern void InitRandom();
extern void MLX90614_Temp(unsigned char CMD, unsigned char CH);
extern void MLX90614_Temp_ALL(unsigned char CMD, unsigned char CH);

extern void MLX90614_emissivity_Read(void);
extern void MLX90614_Factory_Reset(void);


//void FAN_TEST( void )

