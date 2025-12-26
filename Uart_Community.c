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
#include <stdio.h>
#include <stdarg.h>
#include "system/common/sys_module.h"   // SYS function prototypes
#include "system_definitions.h"
#include "app.h"
#include "io_define.h"
#include "Delay_control.h"
#include "ExternalControl.h"
#include "Uart_Community.h"

void _mon_putc(char c)
{
    while(U1STAbits.UTXBF);
    U1TXREG = c;
}

void putsUART2(char* c)
{
    short    i = 0;
    short Count = 0;

    //for(Count = 0; c[Count] != NULL ; Count++){;}
    for(Count = 0; c[Count] != '\0' ; Count++){;} 

    retry:
    while((U2STA & 0x00000100) == 0);
    while(U2STAbits.UTXBF);

    while(i < Count)
    {
        U2TXREG = c[i++];
        if((i % 9) == 0){break;}
    }

    if(i < Count){goto retry;}
}

void putcUART2(char c)
{
    while((U2STA & 0x00000100) == 0);
    while(U2STAbits.UTXBF);

    U2TXREG = c;
}

void RS_TransUart2(unsigned short nCOUNTN,unsigned char *RS_Buff)
{
	unsigned short i;

//	printf("\r\nTran_DATA=");
	for(i = 0; i < nCOUNTN; i++)
	{
		putcUART2(RS_Buff[i]);
//		printf("%d,",RS_Buff[i]);
	}
}

void UART2_printf(char *print_1, ...)
{
	char  	list[1000];

	va_list   chr_ap;
	va_start(chr_ap, print_1);
	vsprintf(list, print_1, chr_ap);
    putsUART2(&list[0]);
    va_end(chr_ap);
}

void RS_DataClear(void)
{
	memset(RX_DATA, 0, sizeof(RX_DATA));
	buff_full = 0;
    Rx_Count = 0;
}

/*void printf1(char *format, ...)
{
	char bufStr[256];
	va_list v_args;

	va_start(v_args, format);
	(void)vsnprintf((char *)&bufStr[0], (size_t )sizeof(bufStr), (char const *)format, v_args);
	va_end(v_args);

	puts1(bufStr);
}

void putchar1(char dat)
{
    while(U1STAbits.UTXBF);
    U1TXREG = dat;
}


void puts1(char *s)
{
  	while (*s != '\0')
  	{
    		putchar1(*s);
    		s++;
  	}
}*/

/* *****************************************************************************
 End of File
 */
