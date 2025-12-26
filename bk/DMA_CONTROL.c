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
#include "app.h"
#include "io_define.h"
#include "Delay_control.h"
#include "DMA_CONTROL.h"
#include "Uart_Community.h"

extern __inline__ unsigned int __attribute__((always_inline)) virt_to_phys(const void* p) 
{ 
    return (int)p<0?((int)p&0x1fffffffL):(unsigned int)((unsigned char*)p+0x40000000L); 
}

void DMA0_Initialize(void)
{
    DCH0CONbits.CHEN = 0;                       // Turn off this channel
    
    DCH0ECON = 0;                               // Clear the DMA configuration settings 
    DCH0ECONbits.CHSIRQ = _PMP_VECTOR;          // Move data on PMP interrupt
    DCH0ECONbits.CHAIRQ = _PMP_ERROR_VECTOR;    // Abort on PMP error
    DCH0ECONbits.SIRQEN = 1;                    // Enable Start IRQ
    DCH0ECONbits.AIRQEN = 1;                    // Enable Abort IRQ

    DCH0CONbits.CHPRI = 3;                      // The priority of this channel is 3 (highest)
    DCH0CONbits.CHEN = 1;                       // DMA0 Channel is enabled
    DCH0CONbits.CHAEN = 0;                      // DMA0 Channel is disabled on block transfer complete

    IPC33bits.DMA0IP = 3;                       // Set DMA 0 interrupt priority to 3
    IPC33bits.DMA0IS = 1;                       // Set DMA 0 interrupt sub-priority to 1
    IFS4bits.PMPIF = 0;                         // Clear the PMP interrupt flag
    IEC4bits.PMPIE = 1;                         // Enable PMP interrupt
    IFS4bits.DMA0IF = 0;                        // Clear the DMA channel 0 interrupt flag
    IEC4bits.DMA0IE = 1;                        // Enable the DMA 0 interrupt
    DCH0INTbits.CHBCIE = 1;                     // Enable the Channel Block Transer Complete (CHBC) Interrupt
    DCH0INTbits.CHBCIF = _OK;
    
    DCH0ECONbits.CFORCE = 0;                    // Force the start of the transfer now

    DMACONbits.ON = 1;                          // DMA module is enabled
}

void DMA0_PMP_WRITE(unsigned short *buffer, int num_bytes)
{
    DCH0CONbits.CHEN = 0;                          // Disable DMA Channel 0
    
    DCH0SSA = virt_to_phys(buffer);                // Move the data from the [buffer] array
    DCH0DSA = virt_to_phys((const void*)&PMDIN);   // Move the data to the PMDIN register
    
    DCH0INTCLR = 0xFF00FF;                         // Clear all DMA Channel 0 interrupt enables and flags
    DCH0INTSET = 0x90000;                          // Enable the CHBCIE, CHERIE interrupt for DMA channel 0
    
    DCH0SSIZ = num_bytes;                          // Move num_bytes bytes of data in total
    DCH0CSIZ = 2;                                  // Move 2 bytes at a time
    DCH0DSIZ = 2;                                  // Destination size is 2 bytes

    DCH0CONbits.CHEN = 1;                          // Enable DMA Channel 0 
    
    IFS4bits.DMA0IF = 0;                           // Clear the DMA channel 0 interrupt flag
    IEC4bits.DMA0IE = 1;                           // Enable the DMA 0 interrupt
    
    DCH0ECONbits.CFORCE = 1;                       // A DMA0 transfer is forced to begin when this bit is written to a ?1?
}

void DMA_DATA_SEND(unsigned short *buffer, unsigned int nLen)
{
    if(1)      
    {
        memcpy(DMABuff, buffer, nLen);                   

       // PMP_WRITE_ADDRE(VIDEO_DATA_FIFO_Addr); 
        DMA0_PMP_WRITE(DMABuff,nLen);          

     }    

}

void DMA_VARIABLE_CLEAR(void)
{

}
/* *****************************************************************************
 End of File
 */
