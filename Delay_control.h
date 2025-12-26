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
void delay_u(int count);
void delay_uu(int count);

void delay_m(int count);
///////////////////////////////////////////////
//extern void delayUs(unsigned int delayTime);
//extern void delayMs(unsigned int delayTime);

extern void DelayUs(unsigned int us);
extern void DelayMs(unsigned int ms);



extern long gTimerRunning;

extern int MS1cnt;
extern unsigned int delayTick;

/* *****************************************************************************
 End of File
 */
