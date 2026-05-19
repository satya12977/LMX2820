/*
 * Copyright (C) 2009 - 2019 Xilinx, Inc.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
 * SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT
 * OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
 * OF SUCH DAMAGE.
 *
 */


#include <stdio.h>
#include <string.h>
#include "platform_config.h"
#include "xiic.h"
#include "sleep.h"
#include "xgpio.h"
#include "lwip/udp.h"
#include "lwip/err.h"
#if defined (__arm__) || defined (__aarch64__)
#include "xil_printf.h"
#endif

/***************************** Variable Declaration ************************************/
/* gpio variables */
XGpio Gpio0,Gpio1,Gpio2;

/* tcp-ip variables */
struct tcp_pcb *pcb_var;
struct tcp_pcb *tpcb1;
err_t err1;
unsigned int udp_len;
unsigned int rcvr_buf[1500];
unsigned int trns_buf[1500];
int temp;
static unsigned rxperf_server_running = 0;   // driver
///////////////////////////////////////
int auto_seq=0;
int seq_count=0;

////////////////////////////////
u16_t local_port_exciter  = 51081;
u16_t dest_port_rascid 	  = 51010;
ip_addr_t dest_ip;

#define SEND_COUNT 10
u8 ReadBuffer[256];
u8 WriteBuffer[256];

/* IIC interface */
XIic 	IicInstance;
#define IIC_DEVICE_ID 				XPAR_AXI_IIC_0_DEVICE_ID
#define SLAVE_ADDRESS 				0x48


int WriteI2CBuffer(XIic *InstancePtr, unsigned char device, void * source, int len);
int ReadI2CBuffer(XIic *InstancePtr, unsigned char device, void * destination, int len);

int transfer_data() {

	return 0;
}

void print_app_header()
{
#if (LWIP_IPV6==0)
	xil_printf("\n\r\n\r-----Exciter Application ------\n\r");
#else
	xil_printf("\n\r\n\r-----lwIPv6 TCP echo server ------\n\r");
#endif
}

//err_t recv_callback(void *arg, struct tcp_pcb *tpcb,
//                               struct pbuf *p, err_t err)
//{
//	/* do not read the packet if we are not in ESTABLISHED state */
//	if (!p) {
//		tcp_close(tpcb);
//		tcp_recv(tpcb, NULL);
//		return ERR_OK;
//	}
//
//	/* indicate that the packet has been received */
//	tcp_recved(tpcb, p->len);
//
//	/* echo back the payload */
//	/* in this case, we assume that the payload is < TCP_SND_BUF */
//	if (tcp_sndbuf(tpcb) > p->len) {
//		err = tcp_write(tpcb, p->payload, p->len, 1);
//	} else
//		xil_printf("no space in tcp_sndbuf\n\r");
//
//	/* free the received pbuf */
//	pbuf_free(p);
//
//	return ERR_OK;
//}
//
//err_t accept_callback(void *arg, struct tcp_pcb *newpcb, err_t err)
//{
//	static int connection = 1;
//
//	/* set the receive callback for this connection */
//	tcp_recv(newpcb, recv_callback);
//
//	/* just use an integer number indicating the connection id as the
//	   callback argument */
//	tcp_arg(newpcb, (void*)(UINTPTR)connection);
//
//	/* increment for subsequent accepted connections */
//	connection++;
//
//	return ERR_OK;
//}


//int start_application()
//{
//	struct tcp_pcb *pcb;
//	err_t err;
//	unsigned port = 51005;
//
//	/* create new TCP PCB structure */
//	pcb = tcp_new_ip_type(IPADDR_TYPE_ANY);
//	if (!pcb) {
//		xil_printf("Error creating PCB. Out of Memory\n\r");
//		return -1;
//	}
//
//	/* bind to specified @port */
//	err = tcp_bind(pcb, IP_ANY_TYPE, port);
//	if (err != ERR_OK) {
//		xil_printf("Unable to bind to port %d: err = %d\n\r", port, err);
//		return -2;
//	}
//
//	/* we do not need any arguments to callback functions */
//	tcp_arg(pcb, NULL);
//
//	/* listen for connections */
//	pcb = tcp_listen(pcb);
//	if (!pcb) {
//		xil_printf("Out of memory while tcp_listen\n\r");
//		return -3;
//	}
//
//	/* specify callback to use for incoming connections */
//	tcp_accept(pcb, accept_callback);
//
//	xil_printf("TCP echo server started @ port %d\n\r", port);
//
//	return 0;
//}


unsigned int std_response(unsigned int len)
{
	unsigned int txbuffer2[6];
	unsigned int i;

	// perform byte swap before sending the Ethernet data
	for(i=0;i<len;i++)
	{
		txbuffer2[i] = bswap(rcvr_buf[i]);
//		xil_printf("%08x\n\r",txbuffer2[i]);
	}

//	err1 		= tcp_write(pcb_var, txbuffer2, (len*4), 1);
	udpsend(txbuffer2, (len*4), UDP_RASCID);

	return 1;
}


/********************************************************************************/
/**
* set temperature limits function
*********************************************************************************/
int set_temp_limits()
{
	u8 id;

	//	read_temp_reg(0xFE);
	id = read_temp_reg(0xFE);
	xil_printf("Manufacturing ID is %x \r\n",id);

	// write the reg 0x09 for range from -64 to +127
	write_temp_reg(0x09, 0x04);

	return XST_SUCCESS;
}

/********************************************************************************/
/**
* display temperature function
*********************************************************************************/
int displaytemp(void)
{
	u8 local_temp,local_temp1,ext_temp,ext_temp1;
	int result;
	int localT,remoteT;
	u8 id;

	id = 0;
	id = read_temp_reg(0xFE);
//	xil_printf("Manufacturing ID is %x \r\n",id);

	// initialize the temperature
	local_temp  = 0;
	local_temp1 = 0;
	ext_temp    = 0;
	ext_temp1   = 0;

	local_temp 	= read_temp_reg(0x00);
	local_temp1 = read_temp_reg(0x15);
	ext_temp    = read_temp_reg(0x01);
	ext_temp1   = read_temp_reg(0x10);

	localT	    = local_temp - 64;
	remoteT     = ext_temp - 64;

	xil_printf("Local Temperature is %d \r\n",localT);
//	xil_printf("FPGA Temperature %d \r\n",remoteT);
	result      = (localT);

	return result;
}

/********************************************************************************/
/**
* write iic register function
********************************************************************************/
int write_temp_reg(unsigned char reg, unsigned char value)
{
	int Status;

	WriteBuffer[0] = reg;
	WriteBuffer[1] = value;

	// Start the IIC device.
	Status = XIic_Start(&IicInstance);
	if (Status != XST_SUCCESS)
	{
		xil_printf("Failed to start the IIC device\r\n");
		return XST_FAILURE;
	}

	//Write Data to IIC
	Status = WriteI2CBuffer(&IicInstance, SLAVE_ADDRESS, WriteBuffer, 2);
	Status = XIic_Stop(&IicInstance);
	if (Status != XST_SUCCESS)
	{
		return XST_FAILURE;
	}

	return XST_SUCCESS;
}

/********************************************************************************/
/**
* read iic register function
*********************************************************************************/
unsigned char read_temp_reg(unsigned char reg)
{
	int Status;
	WriteBuffer[0] = reg;  // Register Address First byte

	// Start the IIC device.
	Status = XIic_Start(&IicInstance);
	if (Status != XST_SUCCESS)
	{
		xil_printf("Failed to start the IIC device\r\n");
		return XST_FAILURE;
	}

	//Write Data to IIC
	Status = WriteI2CBuffer(&IicInstance, SLAVE_ADDRESS, WriteBuffer, 1);

	//Read Data from IIC
	Status = ReadI2CBuffer(&IicInstance, SLAVE_ADDRESS, ReadBuffer, 1);

	// Stop the IIC device.
	Status = XIic_Stop(&IicInstance);
	if (Status != XST_SUCCESS)
	{
		xil_printf("Failed to stop the IIC device\r\n");
		return XST_FAILURE;
	}

	return *ReadBuffer;
}

/********************************************************************************/
/**
* write iic buffer function
*********************************************************************************/
int WriteI2CBuffer(XIic *InstancePtr, unsigned char device, void * source, int len)
{
    // Local Variable
    unsigned int count;
    unsigned char * ptr;

    // Setup source pointer
    ptr = source;

    // Write data on I2C bus
    count = XIic_Send(InstancePtr->BaseAddress, device, ptr, len, XIIC_STOP);

    // Test writing
    if(count != len)
    {
    	// No more data
    	count = -1;
    }
    else
    {
        // OK
   	count = 0;
    }

    // Exit
    return count;
}

/********************************************************************************/
/**
* read iic buffer function
*********************************************************************************/
int ReadI2CBuffer(XIic *InstancePtr, unsigned char device, void * destination, int len)
{
    // Local Variable
    unsigned int count;
    unsigned char * ptr;

    // Setup destination pointer
    ptr = destination;

    // Read data on I2C bus
    count = XIic_Recv(InstancePtr->BaseAddress, device, ptr, len, XIIC_STOP);

    // Test reading
    if(count != len)
    {
    	// No more data
    	count = -1;
    }
    else
    {
        // Ok
        count = 0;
    }

    // Exit
    return count;
}


/********************************************************************************/
/**
Sync Configuration command
********************************************************************************/
unsigned int cmd_decode()
{
	unsigned int synq_stage;

	// Extract the synq step code.
	synq_stage   = rcvr_buf[4];

	xil_printf("synq_stage code =%08x \n\r", synq_stage);

	/* request to send pulses*/
	if(synq_stage == 0xAAAAAAAA)
	{
		write_reg(reg_racsid_mux,0x1);

		// cfg the lmk
		lmk_spi_init();
		xil_printf("LMK configuration Completed \n\r");

		mdly(100);
		lmx1_spi_init(def_cmd);
		lmx2_spi_init(def_cmd);
	}

	/* request to send sysref continous*/
	else if(synq_stage == 0xBBBBBBBB)
	{
		write_reg(reg_psyclr, 0x1);
		write_reg(reg_psyclr, 0x0);

		// cfg lmk
		spi_write(Reg_spi_lmk_base, 0x13E, 0x01);
		xil_printf("SYSREF Pulses Sent \n\r");

//		// send the ack to racsid
//		sleep(1);
		mdly(100);
	}

	else if(synq_stage == 0xCCCCCCCC)
	{
		write_reg(reg_psyclr, 0x1);
		write_reg(reg_psyclr, 0x0);
		// cfg lmk
		spi_write(Reg_spi_lmk_base, 0x139, 0x03);
		xil_printf("SYSREF MADE Continuous  \n\r");

//		// send the ack to racsid
//		sleep(1);
		mdly(100);
	}

	else if(synq_stage == 0xDDDDDDDD)
	{
		write_reg(reg_psyclr, 0x1);
		write_reg(reg_psyclr, 0x0);
		// cfg lmk
		spi_write(Reg_spi_lmk_base, 0x139, 0x02);
		xil_printf("SYSREF changed to pulser \n\r");

//		// send the ack to racsid
//		sleep(1);
		mdly(100);
	}
	else if(synq_stage == 0xEEEEEEEE)
	{
		write_reg(reg_psyclr, 0x1);
		write_reg(reg_psyclr, 0x0);

		// cfg lmk
		spi_write(Reg_spi_lmk_base, 0x13E, 0x01);
		xil_printf("SYSREF pulses sent and ACK SENT \n\r");

		// send the ack to racsid
//		sleep(1);
		mdly(100);
	}

//	 send response
	std_response(6);

	return 1;

}

/********************************************************************************/
/**
frequency configuration based on command
********************************************************************************/
unsigned int frq_cfg()
{
	unsigned int frqcode;

	// Extract the command code/length for processing.
	frqcode   = (rcvr_buf[4] & 0x000000FF);
	xil_printf("freq code =%d \n\r", frqcode);

//	if(frqcode==3)
//	{
//		auto_seq=1;
//		xil_printf("auto_seq =%d \n\r", auto_seq);
//		seq_count=3;
//	}
//	else
//	{
//		auto_seq =0;
//		seq_count = frqcode;
//	}
//	if(auto_seq=1)
//	{
//		seq_count = frqcode;
//	}
	//xil_printf("freq code =%d \n\r", frqcode);
	mdly(1000);
	xil_printf("entering LMx2820 PLL1 configuration\n\r");

	lmx1_spi_init(frqcode);
	xil_printf("LMx2820 PLL1 configuration done\n\r");
	mdly(1000);

	xil_printf("entering LMx2820 PLL2 configuration\n\r");
	lmx2_spi_init(frqcode);
	mdly(1000);
	xil_printf("LMx2820 PLL2 configuration done\n\r");

//	if(auto_seq == 1 && seq_count <6)
//	{
//		seq_count++;
//		frqcode = seq_count;
//	}

	return 0;
}

void urxperf_recv_callback(void *arg, struct udp_pcb *tpcb, struct pbuf *p, struct ip_addr *addr, u16_t port)
{
	if(!p)
	{
		return ERR_OK;
	}

	// received udp payload
	const char *ipstr = p->payload;
	udp_len = p->len;

	/******************USER LOGIC********************/
	int i,l;
	unsigned char a,b,c,d;
	unsigned int size;
	unsigned int cmdcode,length,sfi,efi;
	unsigned int status;

	size    = udp_len/4;
	l 		= 0;
	status  = 0;

	// receive the Ethernet data packets
	for(i=0;i<size;i++)
	{
		a = ipstr[l]  	& 0xff;
		b = ipstr[l+1]	& 0xff;
		c = ipstr[l+2]	& 0xff;
		d = ipstr[l+3]	& 0xff;
		rcvr_buf[i] 	= ((a<<24)|(b<<16)|(c<<8)| d);
		l=l+4;
//		xil_printf("%08x\n\r",rcvr_buf[i]);
	}

	// Extract the command code/length for processing.
	cmdcode = rcvr_buf[0] & 0xFFFF;
	length  = (rcvr_buf[3] & 0xFFFF0000)>>16;
	sfi     = (rcvr_buf[0] & 0xFF000000)>>24;
	efi     = (rcvr_buf[(length/4+3)] & 0xFF);

	xil_printf("size:%d sfi=%d, efi=%d, len =%d, cmd_code=%04x\n\r",size,sfi,efi,length,cmdcode);

	// command processing
	if(sfi == 7 && efi == 8)
	{
		switch(cmdcode)
		{
			case frqcfg:
				xil_printf("Freq Cfg: 0x0106 \n\r");

				status = frq_cfg();

				// send response
				std_response(size);
			break;

			case synq:
				xil_printf("synq Cfg: 0x0105 \n\r");

				status = cmd_decode();

//				// send response
//				std_response(rcvr_buf,size);
			break;

			default:
				xil_printf("undefined command code received\n\r");
		}
	}
	else
	{
		xil_printf("cmdcode=%04x, length = %d, sfi =%d, efi =%d\n\r",cmdcode,length,sfi,efi);
//		std_response(cmdcode,0);
	}

	pbuf_free(p);

}

/********************************************************************************/
/**
* Initialize device peripherals
********************************************************************************/
unsigned int init_device()
{
	unsigned int Status;

	xil_printf("Start Init Device \n\r");

	/****************************GPIO Initialization***************************/
	// GPIO Initialization
	Status = XGpio_Initialize(&Gpio0, XPAR_DEC_WR_DEVICE_ID);
	if (Status != XST_SUCCESS)
	{
		xil_printf("Dec1 Initialization failed\n\r");
	}
	XGpio_SelfTest(&Gpio0);

	Status = XGpio_Initialize(&Gpio1, XPAR_DEC_RD_DEVICE_ID);
	if (Status != XST_SUCCESS)
	{
		xil_printf("Dec2 Initialization failed\n\r");
	}
	XGpio_SelfTest(&Gpio1);

	Status = XGpio_Initialize(&Gpio2, XPAR_DEC_EN_DEVICE_ID);
	if (Status != XST_SUCCESS)
	{
		xil_printf("Dec3 Initialization failed\n\r");
	}
	XGpio_SelfTest(&Gpio2);

	Status = XIic_Initialize(&IicInstance, XPAR_AXI_IIC_0_DEVICE_ID);
	if (Status != XST_SUCCESS) {
		xil_printf("%d IIC Init error\n\r",Status);
		return XST_FAILURE;
	}



	// set the temperature range limits
	  set_temp_limits();

	   lmk_spi_init();

	    write_reg(reg_freq2, 0x0);
		lmx1_spi_init(def_cmd);
		lmx2_spi_init(def_cmd);


//	// temperature sensor
	temp = displaytemp();

	write_reg(reg_temp, temp);
	write_reg(reg_racsid_mux,0x0);
	xil_printf("Init Configuration Done \n\r");
	xil_printf("----------------------------\n\r");
	return 0;
}


void udpsend(unsigned *dta, unsigned int len, unsigned char dest)
{
	signed char err;
	u16_t dest_port = dest_port_rascid;

    struct pbuf * p1 = pbuf_alloc(PBUF_TRANSPORT, len, PBUF_POOL);
    memcpy(p1->payload, dta, len);

    err = udp_sendto(tpcb1, p1, &dest_ip, dest_port);  //change port no

    pbuf_free(p1);
}

int start_application()
{
	struct udp_pcb *pcb;
	err_t err;
	u16_t LocalPort    = local_port_exciter;

	/* create new TCP PCB structure */
	pcb = udp_new();
	if (!pcb)
	{
		xil_printf("Error creating PCB. Out of Memory\r\n");
		return -1;
	}

	/* bind to iperf @port */
	err = udp_bind(pcb, IP_ADDR_ANY, LocalPort);
	if (err != ERR_OK)
	{
		xil_printf("Unable to bind to port %d: err = %d\r\n", LocalPort, err);
		return -2;
	}
	else if(err == ERR_OK)
	{
		xil_printf("bind successful to port %d\r\n", LocalPort);
	}

	// destination ip address
	IP4_ADDR(&dest_ip, 192,169,10,10);

	udp_recv(pcb, urxperf_recv_callback, NULL);

	tpcb1 = pcb;

	rxperf_server_running = 1;

	// initiate the device
	init_device();

	return 0;
}
