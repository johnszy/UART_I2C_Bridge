/**
  Author:
   John Szymanski  johnszy@icloud.com

  File Name:
    main.c

  Summary:
    This is the main file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  Description:
    This code configures a PIC16F1619 as a UART to I2C bridge which is 
 *  used to test I2C connectivity from a UART.  The UART bus (115200) is polled in the 
 *  main while loop. The I2C is using interrupts at 100kHz. 
 *  
 *  Pinouts:
 *         PIN 6 I2C SDA
 *         PIN 7 I2C SCL
 *         PIN 9 UART RX
 *         PIN10 UART TX
 * 
 *         PIN 1 VCC
 *         PIN 20 GND
 *         
*/


#include "mcc_generated_files/mcc.h"
#include "mcc_generated_files/examples/i2c_master_example.h"
#include "uart_cmd_proc.h"
/*
                         Main application
 */
void main(void)
{
    // initialize the device
    SYSTEM_Initialize();
    
    PWR_LED_SetHigh();
    printf("\n/> ");
    // When using interrupts, you need to set the Global and Peripheral Interrupt Enable bits
    // Use the following macros to:

    // Enable the Global Interrupts
    INTERRUPT_GlobalInterruptEnable();

    // Enable the Peripheral Interrupts
    INTERRUPT_PeripheralInterruptEnable();

    // Disable the Global Interrupts
    //INTERRUPT_GlobalInterruptDisable();

    // Disable the Peripheral Interrupts
    //INTERRUPT_PeripheralInterruptDisable();

    while (1)
    {
        UART_CommandProcess();
        // Add your application code
    }
}
/**
 End of File
*/