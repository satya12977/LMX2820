/*
 * lllr_gen.c
 *
 *  Created on: 21-Mar-2019
 *      Author: rajeshkhanna
 */

/***************************** Library Declaration ******************************/
#include <stdio.h>
#include <sleep.h>
#include "platform_config.h"

/***************************** sleep definitions ******************************/
#define milliseconds	2350 *12
#define microseconds	13
#define seconds			1000*milliseconds

/********************************************************************************/
/**
* Decoder Write function
********************************************************************************/
void write_reg(unsigned int addr, unsigned int data)
{
	Xil_Out32(DEC_BASE_WDATA, data);
	Xil_Out32(DEC_BASE_WADDR, addr);

	usleep(1);

	Xil_Out32(DEC_BASE_WE, DecEn);
	Xil_Out32(DEC_BASE_WE, DecDisEn);
}

/********************************************************************************/
/**
* Decoder Read function
********************************************************************************/
unsigned int read_reg(unsigned int addr)
{
	unsigned int rdata;

	Xil_Out32(DEC_BASE_RADDR, addr);

	usleep(1);

	rdata = Xil_In32(DEC_BASE_RDATA);

	return rdata;
}

/********************************************************************************/
/**
* spi write transaction function
********************************************************************************/
unsigned int spi_write(unsigned int spi_base, unsigned int chip_addr, unsigned int chip_data)
{
	// write the address to write
	write_reg(spi_base+0x8, chip_addr);

	// write the data to write
	write_reg(spi_base+0x10, chip_data);

	// enable the spi transaction.
	write_reg(spi_base, 0x1);
	write_reg(spi_base, 0x0);

	return 0;
}

/********************************************************************************/
/**
* spi read transaction function
********************************************************************************/
unsigned int spi_read(unsigned int spi_base, unsigned int chip_addr)
{
	unsigned int read_data;

	// write the address to read
	write_reg(spi_base+0x8, chip_addr);

	// enable the spi transaction.
	write_reg(spi_base, 0x3);
	write_reg(spi_base, 0x0);

	mdly(10);

	// read the register
	read_data = read_reg(spi_base+0x18);

	return read_data;
}

/********************************************************************************/
/**
* sleep calibrated for 1 ms
********************************************************************************/
unsigned int mdly(unsigned int val)
{
	unsigned int i,j,a;

	a = 0;
	for(i=0;i<milliseconds;i++)
	{
		for(j=0;j<val;j++)
		{
			a++;
		}
	}

	return a;
}

/********************************************************************************/
/**
* sleep calibrated for 1 us
********************************************************************************/
unsigned int udly(unsigned int val)
{
	unsigned int i,a;

	a = 0;
	for(i=0;i<microseconds;i++)
	{
		a++;
	}

	return a;
}

/********************************************************************************/
/**
* sleep calibrated for 1 second
********************************************************************************/
unsigned int sdly(unsigned int val)
{
	unsigned int i,j,a;

	a = 0;
	for(i=0;i<seconds;i++)
	{
		for(j=0;j<val;j++)
		{
			a++;
		}
	}

	return a;
}

///********************************************************************************/
///**
//* Performs LED Blink
//********************************************************************************/
//unsigned int lblink(unsigned int val)
//{
//
//	Xil_Out32(XPAR_LED_GPIO_BASEADDR, 0x1);
//	mdly(val);
//
//	Xil_Out32(XPAR_LED_GPIO_BASEADDR, 0x0);
//	mdly(val);
//
//	return 0;
//}

/********************************************************************************/
/**
* Performs Byte Swap for Ethernet packets
********************************************************************************/
unsigned int bswap(unsigned int val)
{
	unsigned int a,b,c,d,e;

	a = (val & 0xFF000000)>>24;
	b = (val & 0x00FF0000)>>16;
	c = (val & 0x0000FF00)>>8;
	d = (val & 0xFF);

	e = (d<<24)+(c<<16)+(b<<8)+a;

	return e;
}


