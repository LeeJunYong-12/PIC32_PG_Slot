//------------------------------------------------------------------------------
//		DDM SPI Control
//------------------------------------------------------------------------------
#define Data_Header           12
#define FlashEraseTimeOut           300
#define FlashWriteTimeOut           150 //200

#define    HW_STS       0//0//1
#define    DP_Time      300//2//10

extern unsigned char read_table[500];
extern unsigned char DP_Status[4];


enum POCB_CBX_TYPE{
    P_REG1 = 0,
	P_NLA,	       // 1
	P_PUCC,        // 2
	P_PUCT1,       // 3
	P_PUCT2,       // 4
	P_PUCT3,	   // 5
	P_CHKSUM,      // 6
	P_MAX
};

enum POCB_FLASH_TYPE{
    F_REG1 = 0,
	F_NLA,	      // 1
	F_PUC,        // 2
	F_PUC_1X1,    // 3
	F_PUC_1X3,	  // 4
	F_PUC_CHK,    // 5
	F_GAMMA,      // 6
	F_IRA,        // 7
	F_HXT,        // 8
	F_SHXT,       // 9
	F_MAX
};



void DDM_write_SPI_multi(unsigned short address, unsigned short length, unsigned char *data);
unsigned char DDM_read_SPI_multi(unsigned short address, unsigned short length, unsigned char *data);
void LCM_WR_Seq_Register(unsigned char Mode, unsigned char Command, unsigned char *data, unsigned char Length);
void LCM_RE_Seq_Register(unsigned char Mode, unsigned char Address, unsigned char *data, unsigned char Length);
void LCM_RE_Seq_Register_V2C(unsigned char Mode, unsigned char Address, unsigned char *data, unsigned char Length);
void LCM_DirectControl(unsigned char Mode, unsigned char *BufferPage);
unsigned char POCB_BMP_DATA_Write(unsigned char* pBuff, unsigned short nSize);

unsigned char DPM_Status_read(void);
void DPM7K_Status_Read_Fun(void);
unsigned char DpReadForPNCStatus(void);


void Write_Command_SPI(unsigned char tCMD);
void Write_Data_SPI(unsigned char tValue);
void DP_DirectControl(unsigned char Mode, unsigned char *BufferPage);
void DP_SPI_Write(unsigned short tx_data);

void DP_Write_ACK(unsigned int reg, ...);
void DP_Read_Pointer(unsigned char reg, unsigned short cnt,  unsigned char *data);
unsigned char DP_Write_Pointer(unsigned char reg, unsigned short cnt,  unsigned char *data);


void DP_WR_Seq_Register(unsigned char Command, unsigned char *data, unsigned short Length);
void DP_RE_Seq_Register(unsigned char Address, unsigned char *data);
unsigned char spi8_read(void);

unsigned short DPM7K_read(unsigned char cdata1,unsigned char cdata2,unsigned char cdata3,unsigned char cdata4);

void DPM7K_Read_Fun(unsigned char Address,unsigned char cdata,unsigned short Length);
void OC_DP_Read_Fun(unsigned char Address,unsigned char cdata,unsigned short Length);


unsigned char D99X_EEP_QRCode_Read(unsigned char *Result);
void D99X_EEP_Carrier_Jig_Read(unsigned char *Result);
unsigned char D99X_EEP_uFlex_Read(unsigned char *Result);

unsigned char D99X_CHIP_ERASE(void);
void FWrite_Init(void);
void FWrite_CheckSum(void);


void FLASH_Write_Ack(void);

void POCB_FlashMemoryWrite(unsigned char *Result);
char OC_FLASH_DATA_Write(unsigned char* pBuff, unsigned int nSize);
char OC_SRAM_DATA_Write(unsigned char* pBuff, unsigned int nSize);


void ALPM_Enable(void);
void ALPM_Disable(void); 
void DP_DBV_Change(int DBV);
void DP_VVB(int Hz);
void DP_XSYNC_EN(void);

void SDPLineMode_En(void);
void SDPFrameMode_En(void);

void IDLE_Enable(void);
void IDLE_Disable(void);
void IDLE_Interval(unsigned char *pData);

void FWrite_Init(void);
void FWrite_CheckSum(void);

void DPM7K_CIRCLE3(void);
void CIRCLE3_W511_BGR131(void);
void CIRCLE3_W511_BGR373(void);
void CIRCLE3_W511_BGR200(void);
void CIRCLE3_W374(char hv);
void CIRCLE3_W511(char hv);




void DPM7K_CIRCLE6(char h0, char h1, char w0, char w1, char w2, char w3);
void DPM7K_CIRCLE8(char h0, char h1, char w0, char w1, char w2, char w3);


void DPM7K_ALIGN_X(void);
void DPM7K_ALIGN_Y(void);
void DPM7K_ALIGN_XY(void);
void CIRCLE7_INIT(void);
void DPM7K_BOX2(void);
void DPM7K_BOX_DUAL(void);
void DPM7K_BOXES(void);
void DPM7K_FFR(int r0, int g0, int b0, int r1, int g1, int b1, int bw, int bh, int step, int frame);
void DPM7K_MONO_PTN(int R, int G, int B);



#if 0
#define	aux.config				0x00100000
#define	dp.video				0x01100000
#define	dp.config				0x02100000
#define	dp.video.enable			0x04100000
#define	dp.video.disable		0x04100100
#define	dp.link.enable			0x04100200
#define	dp.link.disable			0x04100300
#define	dp.lane.enable			0x06100000
#define	dp.lane.disable			0x06100100
#define	dp.lane.swap			0x06100200
#define	dp.pn.swap.enable		0x06100400
#define	dp.pn.swap.disable		0x06100500
#define	dp.aux.pn.swap.enable	0x06100600
#define	dp.aux.pn.swap.disable	0x06100700
#define	dp.alpm.enable			0x08100000
#define	dp.alpm.disable			0x08100100
#define	dp.alpm.timing			0x08100A00
#define	dp.alpm.pattern			0x08100300
#define	dp.alpm.pattern			0x08100800
#define	dp.xsync				0x09100000
#define	dp.tsc					0x09100100
#define	dp.bsync				0x09100200
#define	dp.vvb					0x0A100000
#define	dp.vvb.repeat			0x0A10
#define	dp.vrr0					0x0A110000
#define	dp.vrr.dbv.md			0x0A110100
#define	dp.training.config		0x0B100000
#define	dp.training				0x0B100100
#define	dp.redriver				0x0D104000
#define	dp.main.signal			0x0D108000
#define	dp.wait.on.pd			0x0E100000
#define	dp.monitor.pd			0x0E100100
#define	gpio2.sync.enable		0x0F2002
#define	gpio3.sync.enable		0x0F2003
#define	gpio4.sync.enable		0x0F2004
#define	gpio5.sync.enable		0x0F2005
#define	gpio6.sync.enable		0x0F2006
#define	gpio7.sync.enable		0x0F2007
#define	gpio2.sync.disable		0x0F201200
#define	gpio3.sync.disable		0x0F201300
#define	gpio4.sync.disable		0x0F201400
#define	gpio5.sync.disable		0x0F201500
#define	gpio6.sync.disable		0x0F201600
#define	gpio7.sync.disable		0x0F201700
#define	dp.write				0x002000
#define	dp.read					0x002001
#define	dp.write.cl				0x002002
#define	dp.read.cl				0x002003
#define	dp.write.md				0x002004
#define	dp.read.md				0x002005
#define	dp.sdp.write			0x002006
#define	dp.sdp.md.write			0x002007
#define	dp.mwrite				0x00500000
#define	dp.ppa on				0x00500000
#endif



