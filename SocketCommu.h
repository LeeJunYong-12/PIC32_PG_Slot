#define 	EEPROM_ADDRESS	0xA0
#define	JIGINFORAddr		0X00	// 0X00~0X1F
#define	BARCODEAddr		0X20	// 0X20~0X7F
#define	JIGNgOkAddr		0X80	// 0X80~0X85

#define PUC_READ_SIZE  (57600 *2)
#define PUC_SEND_SIZE  (57600 *2)//5000 // 3072

#define MCS_LEN      1934
#define NLA_LEN  	 1584
#define PUCDATA_LEN  626652
#define PUCT1_LEN    24192
#define PUCT3_LEN    46080
#define CHK_LEN      10
#define GAMMA_LEN    57600

#define D970_OB			1
#define X4022			2

#define CH_POS_MAX   	24

enum{
	BIT_SHIFT_0	= 0,
	BIT_SHIFT_1,
	BIT_SHIFT_2,
	BIT_SHIFT_3,
	BIT_SHIFT_4,
	BIT_SHIFT_5,
	BIT_SHIFT_6,
	BIT_SHIFT_7,
};

enum PACKET_TYPE{
	E_PACKET=0,
	E_FUN_PACKET,
	E_ACK_PACKET,
	E_FPACKET,
	E_DPACKET,
	E_VIPACKET,				// 5
	E_WPACKET,
	E_FW_FUN_PACKET,
	E_FW_WR_PACKET,
	E_FW_ACK_PACKET,
	E_FW_RD_PACKET,		// 10
	E_PTN_PACKET,
	E_MSG_PACKET ,
	E_DBG_PACKET,
	E_FW_RD_PACKET32,
	E_VER_PACKET,			// 15
	E_MR_PACKET = 20,
	E_CPU_WR_PACKET = 21,	//21
	E_FW_RD_PACKET16 = 22,
	E_CPU_RD_PACKET = 23,
	E_TOUCH_RD_PACKET = 24,
	E_DP_WR_PACKET = 27,
	E_DP_RD_PACKET = 28,
	E_DP_ACK_PACKET = 29,
	E_DIRECT_LONG_PACKET = 37,
	E_FW_RD_PACKET2 = 48,
	E_SEND_SN_PACKET = 52,
	E_CAMERA_RD_PACKET = 53,
	E_TaimenTOUCH_RD_PACKET = 60,
	E_TOUCH_VIPACKET = 61,
	E_CARRIER_PACKET = 62,
	E_POCB_PACKET = 66,
	E_C_PACKET = 67,	
	E_POCB_BMP_PACKET = 68,
	E_FW_FLOAT_PACKET = 70,
	E_TOUCHFW_DOWNLOAD_PACKET = 71,
	E_BCRLONGRD_PACKET=72,
	E_OTP_RD_PACKET = 73,
	E_FLASH_VER_RD_PACKET = 74,
	E_POWER_CAL_PACKET = 75,
	E_POCB_NEWVIPACKET = 76,
	E_VI_LIMITPACKET = 77, 
	E_VI_D99XVIPACKET = 78, 	
	E_VI_LIMIT_D99X = 79,
	E_VDDD_VIPACKET = 91,
	E_GAMMA_PACKET = 92,
	E_FLASH_WR_PACKET = 92, 
	E_FLASH_RE_PACKET = 93, 
	E_PNC_RE_PACKET = 96,
	E_OC_WR_PACKET = 99,
	E_OC_ACK_PACKET = 100,
	E_OC_RD_PACKET = 101,
	E_DUAL_BOX_PACKET = 102,
	E_OC_FS_WR_PACKET = 103,
	E_CIRCLE_PTN_PACKET = 104,
	E_CIRCLE6_PTN_PACKET = 105,
	E_CIRCLE7_PTN_PACKET = 106,
	E_IMAGE_FFR_PACKET = 107,
	E_VI_X4022VIPACKET = 108,
	E_STRIPE_BOX_PTN_PACKET = 109,
	E_OC_SRAM_WR_PACKET = 110,
	E_OC_LIMITPACKET = 197, 
    E_OC_VI_PACKET = 199,
	E_OC_TEMP_PACKET = 200,
	E_WRDATA_BULK_PACKET = 201,
	E_CIRCLE8_PTN_PACKET = 202,
	E_BOXES_PTN_PACKET = 203,
};

typedef struct
{
	unsigned char	PacketType; 	//  0: HEADER_PACKET
    unsigned char   Dataleng;
} HEADER_PACKET, *lpHEADER_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	char			FunName[20];
	unsigned int	Para1;
	unsigned int	Para2;
	unsigned int	Para3;
	unsigned int	Para4;
} FUN_PACKET, *lpFUN_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	char			FunName[20];
	unsigned int	Para1;
	unsigned int	Para2;
	unsigned int	Para3;
	unsigned char	Para4[20];
	unsigned char	Paraleng;
} WR_PACKE, *lpWR_PACKE;

typedef struct {
	   unsigned char	type;     // 21(E_CPU_WR_PACKET)
	   unsigned char	flag;      // PC? ??? ?? ??? ??, Device? ??? ?? ?? Packet? ??
	   char			FunName[20];
	   unsigned int		Para1;
	   unsigned int		Para2;
	   unsigned int		Para3;
	   unsigned char	Para4[140];
	   unsigned char	ParaLength;
} CPU_WR_PACKET, *lpCPU_WR_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned char	RtnFlag;
} ACK_PACKE , *lpACK_PACKE;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned char	RtnFlag;
} OC_ACK_PACKET , *lpOC_ACK_PACKET;


typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned char	Para1[20];
	unsigned char	ParaLength;
} RD_PACKE , *lpRD_PACKE;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned int	Para1[128];
	unsigned char	ParaLength;
} RD_PACKE32 , *lpRD_PACKE32;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	char			AppName[20];
	unsigned char	Version[4];
} VER_PACKET , *lpVER_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned char	Channel;
	unsigned short ParaLength;
	unsigned char Para1[128];
} MR_PACKET, *lpMR_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	char			FunName[20];
	unsigned char	Para1;
	unsigned char	Para2[80];
	unsigned char	Paraleng;
} SEND_SN_PACKET, *lpSEND_SN_PACKET;


typedef struct {
	unsigned char PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char Dataleng;
	unsigned char	Channel;
	float Para1[8];//sensor, 0~7 channel
	unsigned char ParaLength;
} FLOAT_PACKE , *lpFLOAT_PACKE;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned short  Fan_mode;
	float           Temp_val;
} TMEP_SEND_PACKET , *lpTEMP_SEND_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned char mode;
	unsigned char keepflag;
	unsigned int  ParaLength;
	//unsigned char Para1[59940];
} POCB_ACKPACKET , *lpPOCB_ACKPACKET;


typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET
    unsigned char   Dataleng;
	unsigned char 	mode;   //  1st , 2nd select
	unsigned char   flag;   // 
	unsigned int	Addr; 	//  h1/h2 addr
	unsigned int    ParaLength;
	//unsigned char   Para1[64000]; 
} OC_FR_WE_PACKET , *lpOC_FR_WE_PACKET;


typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned char	Channel;
	unsigned short ParaLength;
	unsigned char Para1[255];
} POCB_PACKET, *lpPOCB_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	char			FunName[20];
	char 		Para1; //range
	char 		Para2; //Position
	float 		Para3[24]; //Iref
} CALINFO_PACKET, *lpCALINFO_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	float 	V_P1;
	float 	I_P1;
	float 	V_P2;
	float 	I_P2;
	float 	V_P3;
	float 	I_P3;
	float 	V_P4;
	float 	I_P4;
	float 	V_P5;
	float 	I_P5;
	float 	V_P6;
	float 	I_P6;
	float 	V_P7;
	float 	I_P7;
	float 	V_P8;
	float 	I_P8;
	unsigned char Over_High;
	unsigned char Over_Low;
}VI_PACKE , *lpVI_PACKE;


typedef struct {
	unsigned char	PacketType; //E_OC_VI_PACKET = 201
	unsigned char	Dataleng;
	unsigned char   Mode;       // Single(0), Continue(1)
	unsigned char   Type;       // VBAT(0),PP1VX_DIG(1),PP1V2_IO(2),PP1V24_DIG(3),VSSEL(4),AVDDH(5),VGL(6),VDDEL(7),VGLO(8)
	float 			Volt;
	float 			Ampare;
}SYNC_VI_PACKE , *lpSYNC_VI_PACKE;

typedef struct {
	unsigned char	PacketType; //E_OC_VI_PACKET = 201
	unsigned char	Dataleng;
	
	unsigned int State_High;
	unsigned int state_Low;
}LIMIT_VI_PACKE , *lpLIMIT_VI_PACKE;


typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	float 	V_P1;
	float 	I_P1;
	float 	V_P2;
	float 	I_P2;
	float 	V_P3;
	float 	I_P3;
	float 	V_P4;
	float 	V_P5;
	float 	V_P21;
	float 	V_P22;
	float 	V_P23;
	float 	V_P24;
	float 	I_P25;
	float 	I_P26;
	float 	I_P27;
	float 	I_P28;
} POCB_NEWVIPACKET , *lpPOCB_NEWVIPACKET;

typedef struct {	
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE 
	unsigned char	Dataleng;
	float 	VBAT_V;   //V_P1;
	float 	VBAT_I;   //I_P1;
	float 	PP1VX_V;  //V_P2;
	float 	PP1VX_I;  //I_P2;
	float 	PP1V2_V;  //V_P3;
	float 	PP1V2_I;  //I_P3;
	float 	PP1V24_V; //V_P4;
	float 	PP1V24_I; //V_P5;
	float 	VSSEL_V;  //V_P21;
	float 	VSSEL_I;  //V_P22;
	float 	AVDDH_V;  //V_P23;
	float 	AVDDH_I;  //V_P24;
	float 	VGL_V;    //I_P25;
	float 	VGL_I;    //I_P26;
	float 	VDDEL_V;  //I_P27;
	float 	NC;       //I_P28;
	float 	VGLO_V;   //V_P29;
	float 	VGLO_I;   //I_P29;
} D99X_VIPACKET , *lpD99X_VIPACKET;


typedef struct {	
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE 
	unsigned char	Dataleng;
	float 	VBAT_V;   //V_P1;
	float 	VBAT_I;   //I_P1;
	float 	PP1VX_V;  //V_P2;
	float 	PP1VX_I;  //I_P2;
	float 	PP1V2_V;  //V_P3;
	float 	PP1V2_I;  //I_P3;
	float 	PP1V24_V; //V_P4;
	float 	PP1V24_I; //V_P5;
	float 	VSSEL_V;  //V_P21;
	float 	VSSEL_I;  //V_P22;
	float 	AVDDH_V;  //V_P23;
	float 	AVDDH_I;  //V_P24;
	float 	VGL_V;    //I_P25;
	float 	VGL_I;    //I_P26;
	float 	VDDEL_V;  //I_P27;
	float 	NC;       //I_P28;
	float 	VGLO_V;   //V_P29;
	float 	VGLO_I;   //I_P29;
	
	unsigned int Over_High;
	unsigned int Over_Low;
}VI_LIMIT_D99X , *lpVI_LIMIT_D99X;



typedef struct {	
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE 
	unsigned char	Dataleng;
	float 	VBAT_V;   //V_P1;
	float 	VBAT_I;   //I_P1;
	float 	PP1VX_V;  //V_P2;
	float 	PP1VX_I;  //I_P2;
	float 	PP1V2_V;  //V_P3;
	float 	PP1V2_I;  //I_P3;
	float 	PP1V24_V; //V_P4;
	float 	PP1V24_I; //V_P5;
	float 	VSSEL_V;  // AB_DISPLAY_VSSEL_I_MEAS_P 	// mCH = 4
	float 	VSSEL_I;  
	float 	VDDEL_V;  // AB_DISPLAY_VDDEL_I_MEAS_P 	// mCH = 5
	float 	VDDEL_I;  
	float 	AVDDH1_V; // AB_DISPLAY_AVDDH1_I_MEAS_P	// mCH = 6
	float 	AVDDH1_I;    
	float 	AVDDH2_V; // AB_DISPLAY_AVDDH2_I_MEAS_P	// mCH = 7
	float 	AVDDH2_I;       
	float 	VGL1_V;   // AB_DISPLAY_VGL1_I_MEAS_P	// mCH = 8
	float 	VGL1_I;  
	float 	VGL2_V;   // AB_DISPLAY_VGL2_I_MEAS_P	// mCH = 9
	float 	VGL2_I;  
	float 	VGL3_V;   // AB_DISPLAY_VGL3_I_MEAS_P	// mCH = 10
	float 	VGL3_I;     
	float 	VGH1_V;   // AB_DISPLAY_VGH1_I_MEAS_P	// mCH = 11
	float 	VGH1_I;
	float 	VGH2_V;   // AB_DISPLAY_VGH2_I_MEAS_P	// mCH = 12
	float 	VGH2_I; 	
} X4022_VIPACKET , *lpX4022_VIPACKET;


typedef struct {	
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE 
	unsigned char	Dataleng;
	float 	VBAT_V;   //V_P1;
	float 	VBAT_I;   //I_P1;
	float 	PP1VX_V;  //V_P2;
	float 	PP1VX_I;  //I_P2;
	float 	PP1V2_V;  //V_P3;
	float 	PP1V2_I;  //I_P3;
	float 	PP1V24_V; //V_P4;
	float 	PP1V24_I; //V_P5;
	float 	VSSEL_V;  // AB_DISPLAY_VSSEL_I_MEAS_P 	// mCH = 4
	float 	VSSEL_I;  
	float 	VDDEL_V;  // AB_DISPLAY_VDDEL_I_MEAS_P 	// mCH = 5
	float 	VDDEL_I;  
	float 	AVDDH1_V; // AB_DISPLAY_AVDDH1_I_MEAS_P	// mCH = 6
	float 	AVDDH1_I;    
	float 	AVDDH2_V; // AB_DISPLAY_AVDDH2_I_MEAS_P	// mCH = 7
	float 	AVDDH2_I;       
	float 	VGL1_V;   // AB_DISPLAY_VGL1_I_MEAS_P	// mCH = 8
	float 	VGL1_I;  
	float 	VGL2_V;   // AB_DISPLAY_VGL2_I_MEAS_P	// mCH = 9
	float 	VGL2_I;  
	float 	VGL3_V;   // AB_DISPLAY_VGL3_I_MEAS_P	// mCH = 10
	float 	VGL3_I;     
	float 	VGH1_V;   // AB_DISPLAY_VGH1_I_MEAS_P	// mCH = 11
	float 	VGH1_I;
	float 	VGH2_V;   // AB_DISPLAY_VGH2_I_MEAS_P	// mCH = 12
	float 	VGH2_I; 	
	
	unsigned int Over_High;
	unsigned int Over_Low;
}VI_LIMIT_X4022 , *lpVI_LIMIT_X4022;


typedef struct
{
	int ZeroCalADC_mA[4];

	int Pos1_Iref_mA[4];
	int Pos1_ADC_mA[4];
	int Pos1_a_val_mA[4];

	int Pos2_Iref_mA[4];
	int Pos2_ADC_mA[4];
	int Pos2_a_val_mA[4];

	int Pos3_Iref_mA[4];
	int Pos3_ADC_mA[4];
	int Pos3_a_val_mA[4];

	int ZeroCalADC_uA[4];

	int Pos1_Iref_uA[4];
	int Pos1_ADC_uA[4];
	int Pos1_a_val_uA[4];

	int chack_Sum;

	float Pos1_IrefmA[4];
	float Pos1_a_valmA[4];

	float Pos2_IrefmA[4];
	float Pos2_a_valmA[4];

	float Pos3_IrefmA[4];
	float Pos3_a_valmA[4];

	float Pos1_IrefuA[4];
	float Pos1_a_valuA[4];

	int ZeroCalADC_Vssel_uA;
	int ZeroCalADC_Vssel_mA;
	int ZeroCalADC_AVDDH;
	int ZeroCalADC_VGL;

    char ET_Current_chk;
	char ET_Temp_chk;
    
} ETInfoValue, *lpETInfoValue;


typedef struct {
	unsigned char	type;     // 27(E_DP_WR_PACKET)
	unsigned char	flag;      // PC?? ????? ??? ????? ????, Device?? ????? ??? ???Packet?? ????
	char			FunName[20];
	unsigned char   Channel;
	unsigned char   Sub;
	unsigned char	Addr;
	unsigned char	Data[500];
	unsigned short 	ParaLength;
} DP_WR_PACKET, *lpDP_WR_PACKET;


typedef struct {
	unsigned char	PacketType;   
	unsigned char	flag;      
	char			FunName[20];
	unsigned int	Addr;
	unsigned char	region;
	unsigned char	Offset;	
	unsigned int 	ParaLength;
	unsigned char	Data[500];

} OC_WR_PACKET, *lpOC_WR_PACKET;


typedef struct {
	unsigned char	PacketType;     // 28(E_DP_RD_PACKET)
	unsigned char	Dataleng;
	unsigned char	Para1[500];	 //500
	unsigned short  ParaLength;
} OC_RD_PACKET , *lpOC_RD_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE 
	unsigned char	Dataleng;			
	char			FunName[20];
	unsigned char 	Para1; 		//0:OFF, 1:ON
	unsigned char 	Para2;  	//Value
	unsigned char 	Para3;  	//Value
	unsigned char 	Para4;  	//Value
	unsigned char 	Para5;  	//Value
} PNC_RE_PACKET, *lpPNC_RE_PACKET;


typedef struct {
	unsigned char	PacketType;     // 28(E_DP_RD_PACKET)
	unsigned char	Dataleng;
	unsigned char	Para1[500];	 //500
	unsigned short  ParaLength;
} DP_RD_PACKE , *lpDPRD_PACKE;

typedef struct {
	unsigned char PacketType;	//37: E_DIRECT_LONG_PACKET
	unsigned char flag;
	char FunName[20];	//f_DIRECT_CMD_SLOT
	unsigned int Para1;
	unsigned int Para2;
	unsigned char Para3[500];
} CMD_LONG_PACKET, *lpCMD_LONG_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned char mode;
	unsigned char keepflag;
	unsigned short ParaLength;
      unsigned char Para1[400];
} POCB_BMP_PACKET , *lpPOCB_BMP_PACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char Dataleng;
	unsigned char	Para1[1002];
	unsigned short ParaLength;
	unsigned char Result1;
	unsigned char Result2;
} RD_OTP_PACKE, *lpRD_OTP_PACKE;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng;
	unsigned short DummyData;
	unsigned int ParaLength;
	unsigned char	Para1[PUC_SEND_SIZE];
} POCB_GAMMAPACKET , *lpPOCB_GAMMAPACKET;

typedef struct {
	unsigned char	PacketType; 	//  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE
	unsigned char	Dataleng; // flag
	unsigned char	Para1[250];	 //500
	//unsigned char	Para2[32];	 //D-FLEX
	unsigned int	ParaLength;
} BCR_LONG_PACKE , *lpBCRLONGRD_PACKE;

typedef struct {	
	unsigned char	PacketType;    //  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE 
	unsigned char	Dataleng;      // flag
	char 			FunName[20];
	unsigned short  Mode;
	unsigned char	SN_D[200];	   // QR CODE 
	unsigned char	CARR_D[40];    // CARRIER JIG
	unsigned char	UFLEX_D[40];   // U-FLEX ID
}FLASH_WR_PACKE , *lpFLASH_WR_PACKE;

typedef struct {	
	unsigned char	PacketType;    //  0: HEADER_PACKET, 1 :  FUN_PACKET  2: WR_PACKE , 3 :ACK_PACKE ,4 :RD_PACKE 
	unsigned char	Dataleng;      // flag
	unsigned short  Mode;
	unsigned char	SN_D[200];	   // QR CODE 
	unsigned char	CARR_D[40];    // CARRIER JIG
	unsigned char	UFLEX_D[40];   // U-FLEX ID
	unsigned int    ParaLength;
}FLASH_RD_PACKE , *lpFLASH_RD_PACKE;

typedef struct {
	unsigned char	PacketType;   
	unsigned char	flag; 
	unsigned char	cmdCount; 
	unsigned char	Para1[1024];
} WR_DATA_BULK_PACKE, *lpWR_DATA_BULK_PACKE;

typedef struct _OC_BOX_PACKET_
{
	unsigned char	type;		// 100
	unsigned char	flag;
	char			FunName[20];	
	
	int 	DUAL_BOX_X[4];
	int 	DUAL_BOX_Y[4];
	
	int 	DUAL_BOX_COLOR_R;
	int 	DUAL_BOX_COLOR_G;
	int 	DUAL_BOX_COLOR_B;

	int 	DUAL_BACK_COLOR_R;
	int 	DUAL_BACK_COLOR_G;
	int 	DUAL_BACK_COLOR_B;
	
} OC_BOX_PACKET, *lpOC_BOX_PACKET;

typedef struct _OC_CIRCLE_PACKET_
{
	unsigned char	type;		// 100
	unsigned char	flag;
	char			FunName[20];	

	int 	CIRCLE_COLOR[18];
	int     CIRCLE_XY[12];
	int     CIRCLE_Y4;
	int 	CIRCLE_W;
	int 	CIRCLE_HV[3];     // h/v, h/v, chess
	
} OC_CIRCLE_PACKET, *lpOC_CIRCLE_PACKET;

typedef struct _OC_CIRCLE6_PACKET_
{
	unsigned char	type;		// 100
	unsigned char	flag;
	char			FunName[20];	

	int 	CIRCLE_COLOR[15]; // r0g0b0 ~ r4g4b4 : 3 * 5
	int     CIRCLE_XY[4];     // x0,y0,rx0,ry0
	int 	CIRCLE_W[4];      // w00,w01,w10,w11
	int 	CIRCLE_HV[2];     // h/v, h/v
	int     CIRCLE_Y1;        // y1
	
} OC_CIRCLE6_PACKET, *lpOC_CIRCLE6_PACKET;


typedef struct _OC_CIRCLE7_PACKET_
{
	unsigned char	type;		
	unsigned char	flag;
	char			FunName[20];	

	int 	CIRCLE_COLOR[18]; // r0g0b0 ~ r5g5b5 // RGB[] ColorArray
	int     CIRCLE_XY[4];     // x0,y0,rx0,ry0   // UDIR_Circle_Area[] 
	int     CIRCLE_Y1;        // y1              // int y1
	
} OC_CIRCLE7_PACKET, *lpOC_CIRCLE7_PACKET;

typedef struct _OC_CIRCLE8_PACKET_
{
	unsigned char	type;		// 100
	unsigned char	flag;
	char			FunName[20];	

	int 	CIRCLE_COLOR[15]; 	// r0g0b0 ~ r4g4b4 : 3 * 5
	int     CIRCLE_XY[4];     	// x0,y0,rx0,ry0
	int 	CIRCLE_W[4];      	// w00,w01,w10,w11
	int 	CIRCLE_HV[2];     	// h/v, h/v
	int     CIRCLE_Y[2];     	// by0, by1
	
} OC_CIRCLE8_PACKET, *lpOC_CIRCLE8_PACKET;

typedef struct _OC_IMAGE_FFR_PACKET_
{
	unsigned char	type;		
	unsigned char	flag;
	char			FunName[20];	

	int 	BG_COLOR[3]; 		// r0g0b0 // Background R,G,B Value
	int 	BOX_COLOR[3]; 		// r1g1b1 // Box R,G,B Value
	int     BOX_SIZE[2];     	// Box width, height
	int     MOVING_DISTANCE;	// moving distance
	int     FRAME_INTERVAL;		// frame interval
	
} _OC_IMAGE_FFR_PACKET_, *lp_OC_IMAGE_FFR_PACKET_;


typedef struct _OC_STRIPE_BOX_PACKET_
{
	unsigned char	type;				
	unsigned char	flag;
	char			FunName[20];

	int 	BOX_RGB[3]; 	  		
	int     BG_RGB[3];				
	int 	POS_BOX_LEFT_TOP[2];      	
	int 	POS_BOX_RIGHT_BOT[2];    	
	int		EVEN_ODD;
	
} OC_STRIPE_BOX_PACKET, *lpOC_STRIPE_BOX_PACKET;

typedef struct _OC_IMAGE_BOXES_PACKET_
{
	unsigned char	type;		
	unsigned char	flag;
	char			FunName[20];	

	int 	BG0_COLOR[3]; 		// bg_r0,bg_g0,bg_b0
	int 	BG1_COLOR[3]; 		// bg_r1,bg_g1,bg_b1
	int 	BOX1_COLOR[3]; 		// box1_r, box1_g, box1_b 		// Box R,G,B Value
	int 	BOXES_COLOR[3]; 	// boxes_r, boxes_g, boxes_b 	// Boxes R,G,B Value
	int     BOX1_XY[4];     	// box1_x1, box1_x2, box1_y1, box1_y2	//the position of the box1 
	int     BOXES_X[2];         // x1, x2
	int     BOXES_Y[5];         // y1, y2, y3, y4, y5
	
} _OC_IMAGE_BOXES_PACKET_, *lp_OC_IMAGE_BOXES_PACKET_;

typedef struct {

	unsigned char	ipNum;
    unsigned char   Cal_Status;
	unsigned char    LED_Status;

} GlobalVariableSettingType2;

GlobalVariableSettingType2		GlobalSetting2;


typedef struct {
	int IlimitValue[CH_POS_MAX][2];
	int VlimitValue[CH_POS_MAX][2];

	unsigned short h_err;
	unsigned short l_err;
	
	int powerOnOff[CH_POS_MAX];
}SET_POWER_PACKET;


SET_POWER_PACKET gSetPower;

//extern unsigned int Total_Length;
extern unsigned char PocbDownloadStart;
ETInfoValue				ETInfo;

extern unsigned char ET_CAL_SENS_STATUS;
extern unsigned char I_VDDEL_RANGE;
extern unsigned char I_DVDDH_RANGE;
extern unsigned char I_VSSEL_RANGE;
extern unsigned char I_VDDD_RANGE;

void ExeScriptCommand(unsigned char* pBuff,  unsigned int nLen);
void VersionSend(void);
void AckPackSend(char cFlag);
void TCPIP_TCP_ArrayPut_Multi(unsigned char* data, unsigned int len);
extern void SendAckPack(char cFlag);
extern void sendVIPack(void);
void SendCameraResult(unsigned char *result);
void SendRDPack(unsigned char *rd_buffer, unsigned char a_length);
void SendRDPack2(unsigned char *rd_buffer, unsigned char a_length);
void SendRDPack32(unsigned int *rd_buffer, unsigned char a_length);

void SendCameraData(unsigned int *result, unsigned char length);
void SendCarrierReadPack(unsigned char *rd_buffer, unsigned char a_length);
extern void PinCheckSend(unsigned char nKey);
extern void KeyEventSend(unsigned char nKey);
extern unsigned char read_table[500];
extern unsigned char DP_Status[4];

void ET_sendVIPack(void);
void sendVIVDDDPack(void);
void sendSingeVIPack(void);

void sendLimitAckPack(void);


void SendDPRDPack(unsigned char *rd_buffer, unsigned short a_length);
void SendOCRDPack(unsigned char *rd_buffer, unsigned short a_length);

void SendBCRLONGPACKE(unsigned char *rd_buffer, unsigned char a_length, unsigned char Result);

void SendRDOTPPack(unsigned char *rd_buffer, unsigned short a_length, unsigned char result1, unsigned char result2);
void SendFLASHLONGPACKE(unsigned char *qr_rBuffer, unsigned char *carr_rBuffer, unsigned char *uFlex_rBuffer, unsigned int a_length, unsigned char Result);


void SendDPAckPack(char cFlag);
void SendOCAckPack(char cFlag);

//void GammaDataSend(unsigned char *rd_buffer, unsigned int a_length);

void SLOT_PWR_ON(void);
void SLOT_PWR_OFF(void);


/* *****************************************************************************
 End of File
 */
