#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "mcc_generated_files/mcc.h"
#include "uart_cmd_proc.h"
#include "mcc_generated_files/examples/i2c_master_example.h"

#define MAX_COMMAND_LEN 30
#define VERSION_DATE "v1.0.0 11-23-25"

// buffer for incoming characters
static char command[MAX_COMMAND_LEN];
static uint8_t cmd_index = 0;

// You will implement these somewhere else:
//extern void Motor_Start(uint16_t target_rpm);
//extern void Motor_Stop(void);
//extern void System_Reset(void);
//extern void Exit_CommandMode(void);

/**
 * @brief Call repeatedly in main() loop.
 * Assembles characters, calls executeCommand when '$' received.
 */
void UART_CommandProcess(void)
{
    char c = getch();

    if (c != '\n' && c != '\r')
    {
        command[cmd_index++] = c;
        if (cmd_index >= MAX_COMMAND_LEN)
            cmd_index = 0;
    }

    if (c == '$')    // end of command symbol
    {
        command[cmd_index] = '\0';
        cmd_index = 0;

        printf("received: %s\n", command);
        executeCommand(command);
    }
}


/**
 * Parse UART command strings and sends them to I2C bus
 *
 * example UART commands:
 *        
 *   /> r1,68,5$   -- read 1 byte from device: 0x68 register: 0x05
 *   /> r2,70,F$   -- read 2 bytes from device: 0x70 register: 0x0F
 *   /> w1,0A,1B$  -- read 1 byte from device: 0x0A register: 0x1B
 *   /> w2,7c,0c$   -- read 2 byte word from device: 0x7c register: 0x0c
 * 
 */
void executeCommand(char cmd[])
{
    // remove trailing '$'
    size_t len = strlen(cmd);
    if (len > 0)
        cmd[len-1] = '\0';

    // ----- motor commands -----
    // Read 1 byte of data
    if (strncmp(cmd, "r1,", 3) == 0)
    {
        
        char *p,*q;
        
        uint8_t dev_addr, reg_num, data;
        
        long int retval;
        
        p = strtok(cmd, ",");
        p = strtok(NULL, ","); // iterate to dev_addr
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            dev_addr = (uint8_t)retval;
            printf("Read device: %02x\n", dev_addr);
        }
        p = strtok(NULL, ",");  //iterate to reg_num
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            reg_num = (uint8_t)retval;
            printf("Read register: %02x\n", reg_num);
        }  
        data = I2C_Read1ByteRegister((i2c_address_t) dev_addr,  reg_num);
      
        printf("Data from device: %02x\n", data);
        printf("\n/> ");
        
        return;
    }
    // Read 2 bytes of data
    if (strncmp(cmd, "r2,", 3) == 0)
    {
        char *p,*q;
        uint8_t dev_addr, reg_num;
        uint16_t data;
        long int retval;
        
        p = strtok(cmd, ",");
        p = strtok(NULL, ","); // iterate to dev_addr
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            dev_addr = (uint8_t)retval;
            printf("Read device: %02x\n", dev_addr);
        }
        p = strtok(NULL, ",");  //iterate to reg_num
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            reg_num = (uint8_t)retval;
            printf("Read register: %02x\n", reg_num);
        } 
        data = I2C_Read2ByteRegister((i2c_address_t) dev_addr,  reg_num);
           
        printf("Data from device: %04x\n", data);
        printf("\n/> ");
        
        return;
    }
    
    // Write 1 Byte of data
    if (strncmp(cmd, "w1,", 3) == 0)
    {
        char *p,*q;
        uint8_t dev_addr, reg_num, data;
        long int retval;
        
        p = strtok(cmd, ",");
        p = strtok(NULL, ","); // iterate to dev_addr
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            dev_addr = (uint8_t)retval;
            printf("Read device: %02x\n", dev_addr);
        }
        p = strtok(NULL, ",");  //iterate to reg_num
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            reg_num = (uint8_t)retval;
            printf("Read register: %02x\n", reg_num);
        }
        
        p = strtok(NULL, ","); // iterate to data
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            data = (uint8_t)retval;
            printf("Data byte: %02x\n", data);
        }
        I2C_Write1ByteRegister((i2c_address_t) dev_addr, reg_num, data);

        printf("\n/> ");
        
        return;
    }
    // Write 2 Byte of data
    if (strncmp(cmd, "w2,", 3) == 0)
    {
        char *p,*q;
        uint8_t dev_addr, reg_num;
        uint16_t data;
        long int retval;
        
        p = strtok(cmd, ",");
        p = strtok(NULL, ","); // iterate to dev_addr
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            dev_addr = (uint8_t)retval;
            printf("Read device: %02x\n", dev_addr);
        }
        p = strtok(NULL, ",");  //iterate to reg_num
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            reg_num = (uint8_t)retval;
            printf("Read register: %02x\n", reg_num);
        }
        
        p = strtok(NULL, ","); // iterate to data
        if (p != NULL) {
            retval = strtol(p, &q, 16);
            data = (uint16_t)retval;
            printf("Data bytes: %04x\n", data);
        }
        I2C_Write2ByteRegister((i2c_address_t) dev_addr, reg_num, data);

        printf("\n/> ");
        
        return;
    }
    
    if (strcmp(cmd, "help") == 0)
    {
        printf("Commands all use hex values as args:\n");
        printf("Commands are terminated by '$' symbol and CR or LF.\n");
        
        printf("r1,dev_addr,reg_addr$  -- read 1 byte example:\n");
        printf("       r1,70,F$\n");
        printf("r2,dev_addr,reg_addr$  -- read 2 bytes\n");
        printf("w1,dev_addr,reg_addr,data_byte$  -- write 1 byte\n");
        printf("w2,dev_addr,reg_addr,data_word$  -- write 2 bytes\n");

        printf("\n/> ");
        return;
    }
    
    // ----- misc -----
    if (cmd[0] == 'v')
    {
        printf("version = %s\n", VERSION_DATE);
        printf("\n/> ");
        return;
    }

    if (cmd[0] == 'f')
    {
        printf("flush buffer received\n");
        printf("\n/> ");
        return;
    }

    printf("Unknown command: %s\n", cmd);
    printf("\n/> ");
}

