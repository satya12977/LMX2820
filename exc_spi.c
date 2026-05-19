/*
 * rt222dig_spi.c
 *
 *  Created on: 21-Mar-2019
 *      Author: rajeshkhanna
 */

/***************************** Library Declaration *****************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sleep.h>

#include "exc_spireg.h"
#include "platform_config.h"

volatile int global_flag ;
volatile int count;

//extern lmx_freq_reg_data freq_regdata[1001];
/********************************************************************************/
/**
* Initialize LMK SPI Interface
********************************************************************************/
void lmk_spi_init()
{
	const reg_with_name_t* reg;
	u8 access_write,access_delay;

	// LMK04828 Register Dump
	for(reg = lmk04828_regs; reg->name; reg++ )
	{
		access_write = (reg->access_type & 0x2)>>1;
		if(access_write == Success )
		{
			spi_write(Reg_spi_lmk_base, reg->addr, reg->data);
			mdly(10);
		}
		else
		{
			access_delay = (reg->access_type & 0x80)>>7;
			if(access_delay == Success)
			{
				mdly(reg->data);
			}
		}
	}
//	xil_printf("Write operation done\n\r");

//
//	#ifdef USRDEBUG
//		u8 access_read;
//		unsigned int rdata;
//		xil_printf("---- LMK04828 Registers Read ---------\n\r");
//		xil_printf("Addr  Rdata	Name\n\r");
//		for(reg = lmk04828_regs; reg->name; reg++ )
//		{
//			access_read = (reg->access_type & 0x1);
//			if(access_read == Success )
//			{
//				rdata = spi_read(Reg_spi_lmk_base, reg->addr);
//				xil_printf( "0x%03X 0x%02X  %s\n\r", reg->addr, rdata, reg->name);
//			}
//			else
//			{
//				access_delay = (reg->access_type & 0x80)>>7;
//				if(access_delay == Success)
//				{
//					mdly(reg->data);
//				}
//			}
//		}
//	#endif
}

/********************************************************************************/
/**
* Initialize LMX LO SPI Interface
********************************************************************************/
void lmx1_spi_init(int code)
{
	const reg_with_name_t* reg;
	const reg_with_name_t* temp_reg;
	u8 access_write,access_delay;

	//////////////////////////////////////

		if(code == 1)                            // default 7.32ghz
					{
				write_reg(reg_freq2, 0x0);
				write_reg(0xF0, 0x00000000);
				temp_reg = lmx_7320GHz;
					}

		   else if(code == 2)                   //calib force regs
				{

				  temp_reg = lmx2820_cal_regs;
				  xil_printf("calib forces regs done");
					}

		   else if(code == 3)                   //lmx 7.32ghz
		   	   	   {
			   	   temp_reg = lmx__L_7320GHz;
			   	   xil_printf("done 1 freq 7.32ghz");
		  		}


		  	else if(code == 4)                  //mux sel and lmx enb for rtl config
		  		{

		  			write_reg(reg_freq2, 0x1);
		  		    write_reg(0xF0, 0x00000001);
		  		    xil_printf("enable_cmd_went:\n\r");
		  					}

		  	else if(code == 5)                  // lmx 7.38ghz
		  			{

		  				temp_reg = lmx_7380GHz;
		  					xil_printf("done 3 freq");

		  			}

		  	else if(code == 6)
		  			{

		  				  temp_reg = lmx_7440GHz;
		  				  xil_printf("done 4 freq");


		  			}

		  	else if(code == 7)
		  			{

		  				 temp_reg = lmx_7500GHz;
		  				 xil_printf("done 5 freq");


		  			}




			else
			xil_printf("\n\r Not a valid code to generate the frequency\n\r");
	for(reg = temp_reg; reg->name; reg++ )
	{
		access_write = (reg->access_type & 0x2)>>1;
		if(access_write == Success )
		{
			spi_write(Reg_spi_lmx1_base, reg->addr, reg->data);
			mdly(10);
//			xil_printf( "0x%03X 0x%04X  %s\n\r", reg->addr, reg->data, reg->name);
		}
		else
		{
			access_delay = (reg->access_type & 0x80)>>7;
			if(access_delay == Success)
			{
				mdly(reg->data);
			}
		}
	}
	xil_printf( "Write Operation done\n\r");

//	if(pulse_count==1)
//	{
//		flage =1;
//	}
//	else
//		flage=0;





//#ifdef USRDEBUG
//		u8 access_read;
//		unsigned int rdata;
//		xil_printf("---- LMX2820-1 Registers Read ---------\n\r");
//		xil_printf("Addr  Rdata	Name\n\r");
//
//		for(reg = temp_reg; reg->name; reg++ )
//		{
//
//			access_read = (reg->access_type & 0x1);
//		    if(access_read == Success )
//				{
//						rdata = spi_read(Reg_spi_lmx1_base, reg->addr);
//						xil_printf( "0x%03X 0x%04X  %s\n\r", reg->addr, rdata, reg->name);
//				}
//			else
//				{
//						access_delay = (reg->access_type & 0x80)>>7;
//						if(access_delay == Success)
//							{
//								mdly(reg->data);
//							}
//				}
//
//		}
//#endif

}

void lmx2_spi_init(int code)
{
	const reg_with_name_t* reg;
	const reg_with_name_t* temp_reg;
	u8 access_write,access_delay;


	//////////////////////////////////////

	if(code == 1)                            // default 7.32ghz
				{
			write_reg(reg_freq2, 0x0);
			write_reg(0xF0, 0x00000000);
			temp_reg = lmx_7320GHz;
				}

	   else if(code == 2)                   //calib force regs
			{

			  temp_reg = lmx2820_cal_regs;
			  xil_printf("calib forces regs done");
				}

	   else if(code == 3)                   //lmx 7.32ghz
	   	   	   {
		   	   temp_reg = lmx__L_7320GHz;
		   	   xil_printf("done 1 freq 7.32ghz");
	  		}


	  	else if(code == 4)                  //mux sel and lmx enb for rtl config
	  		{

	  			write_reg(reg_freq2, 0x1);
	  		    write_reg(0xF0, 0x00000001);
	  		    xil_printf("enable_cmd_went:\n\r");
	  					}

	  	else if(code == 5)                  // lmx 7.38ghz
	  			{

	  				temp_reg = lmx_7380GHz;
	  					xil_printf("done 3 freq");

	  			}

	  	else if(code == 6)
	  			{

	  				  temp_reg = lmx_7440GHz;
	  				  xil_printf("done 4 freq");


	  			}

	  	else if(code == 7)
	  			{

	  				 temp_reg = lmx_7500GHz;
	  				 xil_printf("done 5 freq");


	  			}




			else
			xil_printf("\n\r Not a valid code to generate the frequency\n\r");
	for(reg = temp_reg; reg->name; reg++ )
	{
		access_write = (reg->access_type & 0x2)>>1;
		if(access_write == Success )
		{
			spi_write(Reg_spi_lmx2_base, reg->addr, reg->data);
			mdly(10);
//			xil_printf( "0x%03X 0x%04X  %s\n\r", reg->addr, reg->data, reg->name);
		}
		else
		{
			access_delay = (reg->access_type & 0x80)>>7;
			if(access_delay == Success)
			{
				mdly(reg->data);
			}
		}
	}
	xil_printf( "Write Operation done\n\r");



	//mdly(10000);

//#ifdef USRDEBUG
//		u8 access_read;
//		unsigned int rdata;
//		xil_printf("---- LMX2820-2 Registers Read ---------\n\r");
//		xil_printf("Addr  Rdata	Name\n\r");
//
//		for(reg = temp_reg; reg->name; reg++ )
//		{
//
//			access_read = (reg->access_type & 0x1);
//		    if(access_read == Success )
//				{
//						rdata = spi_read(Reg_spi_lmx2_base, reg->addr);
//						xil_printf( "0x%03X 0x%04X  %s\n\r", reg->addr, rdata, reg->name);
//				}
//			else
//				{
//						access_delay = (reg->access_type & 0x80)>>7;
//						if(access_delay == Success)
//							{
//								mdly(reg->data);
//							}
//				}
//
//		}
//#endif
//

//#ifdef USRDEBUG
//		u8 access_read;
//		unsigned int rdata;
//		unsigned int ld_enb;
//		xil_printf("---- LMX2820-2 Registers Read ---------\n\r");
//		xil_printf("Addr  Rdata	Name\n\r");
//		while(1){
//
//			ld_enb = read_reg(ld_enb_addr);
//			xil_printf("ld_enb= %d\n\r ", ld_enb);
//		if(ld_enb == 1 )
//		{
//			xil_printf("Ld detected\n\r");
//			for(reg = temp_reg; reg->name; reg++ )
//		     {
//
//				access_read = (reg->access_type & 0x1);
//				if(access_read == Success )
//					{
//						rdata = spi_read(Reg_spi_lmx2_base, reg->addr);
//						xil_printf( "0x%03X 0x%04X  %s\n\r", reg->addr, rdata, reg->name);
//					}
//				else
//					{
//						access_delay = (reg->access_type & 0x80)>>7;
//						if(access_delay == Success)
//							{
//								mdly(reg->data);
//							}
//				}
//		}
//
//		//break;
//		}
//		}
//#endif



}


void lmx_calib_force_spi_init()
{
	const reg_with_name_t* reg;
	u8 access_write,access_delay;

	// LMX2592 ADC Register Dump
	for(reg = Reg_spi_lmx2_base; reg->name; reg++ )
	{
		access_write = (reg->access_type & 0x2)>>1;
		if(access_write == Success )
		{
			spi_write(Reg_spi_lmx2_base, reg->addr, reg->data);
		}
		else
		{
			access_delay = (reg->access_type & 0x80)>>7;
			if(access_delay == Success)
			{
				mdly(reg->data);
			}
		}
	}
	xil_printf( "----------lmx write done---------\n");

	#ifdef USRDEBUG
		u8 access_read;
		unsigned int rdata;
		xil_printf("---- LMX2594 LO Registers Read ---------\n\r");
		xil_printf("Addr  Rdata	Name\n\r");
		for(reg = Reg_spi_lmx2_base; reg->name; reg++ )
		{
			access_read = (reg->access_type & 0x1);
			if(access_read == Success )
			{
				rdata = spi_read(Reg_spi_lmx2_base, reg->addr);
				xil_printf( "0x%03X 0x%04X  %s\n\r", reg->addr, rdata, reg->name);
			}
			else
			{
				access_delay = (reg->access_type & 0x80)>>7;
				if(access_delay == Success)
				{
					mdly(reg->data);
				}
			}

		}
		xil_printf( "----------lmx read done---------\n");
	#endif
}



