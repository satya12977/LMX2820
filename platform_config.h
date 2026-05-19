#ifndef __PLATFORM_CONFIG_H_
#define __PLATFORM_CONFIG_H_


#define PLATFORM_EMAC_BASEADDR XPAR_XEMACPS_0_BASEADDR

#define PLATFORM_ZYNQ 

/***************************** Macro Definitions   *****************************************/
#define USRDEBUG						0x0
#define ld_enb_addr 					0xA0
#define Success							0x1
#define Failure							0x0
#define	DecEn							0x1
#define	DecDisEn						0x0

/***************************** Decoder GPIO Definitions ************************************/
#define	DEC_BASE_WADDR					XPAR_DEC_WR_BASEADDR
#define	DEC_BASE_WDATA					XPAR_DEC_WR_BASEADDR + 0x8
#define DEC_BASE_RADDR					XPAR_DEC_RD_BASEADDR
#define	DEC_BASE_RDATA					XPAR_DEC_RD_BASEADDR + 0x8
#define	DEC_BASE_WE						XPAR_DEC_EN_BASEADDR
#define	DEC_BASE_RE						XPAR_DEC_EN_BASEADDR + 0x8

/***************************** Register Definitions ************************************/
#define reg_temp		                0x0
#define reg_exc_tdata					0x8
#define reg_exc_ten						0x10
#define reg_mux 						0x18
#define reg_psyclr 						0x20
#define reg_racsid_mux					0x28
#define reg_freq_clr					0x30
#define reg_clk_config                  0x40
#define reg_send_pulse					0x48
#define reg_sys_cont					0x50
#define reg_sys_pulsar					0x58
#define reg_two_pulse					0x60
#define reg_freq_done   				0x68
#define reg_freq_word   				0x70
#define reg_freq1						0xC0
#define reg_freq2						0xC8
#define reg_freq3						0xD0
#define reg_freq4						0xD8
#define reg_freq5						0xE0
#define reg_read_enable					0xE8

#define Reg_spi_lmk_base                0x1008
#define Reg_spi_lmx1_base               0x1028
#define Reg_spi_lmx2_base               0x1048


/***************************** Constants ************************************/
#define def_cmd   						1
#define frqcfg							0x0106
#define synq                            0x0105

/****************UDP declaration*********************/
# define UDP_RASCID     1
/***************************** Data structure Declaration ************************************/
typedef struct
{
	unsigned int addr;
	char access_type; // bit[0]=1: read; bit[1]=1: write; bit[7]=1: data is delay time in 1us. only applicable during init
	unsigned int data;
	unsigned int por_default;
	const char* name;
} reg_with_name_t;

/***************************** Function Declaration ************************************/
// initialization
unsigned int init_device();
unsigned int lmk_init();

// general functions
void write_reg(unsigned int addr, unsigned int data);
unsigned int read_reg(unsigned int addr);
unsigned int mdly(unsigned int val);
unsigned int udly(unsigned int val);
unsigned int sdly(unsigned int val);
unsigned int spi_read(unsigned int spi_base, unsigned int chip_addr);
unsigned int spi_write(unsigned int spi_base, unsigned int chip_addr, unsigned int chip_data);
unsigned int bswap(unsigned int val);

//unsigned int std_response(unsigned int cmdcode, unsigned int sts);

//spi function
void lmk_spi_init();
void lmx1_spi_init(int);
void lmx2_spi_init(int);

// application function
unsigned int frq_cfg();
unsigned int frq_switch();
unsigned int cmd_decode();
void synq_seq();

int write_temp_reg(unsigned char reg, unsigned char value);
unsigned int std_response(unsigned int len);
unsigned char read_temp_reg(unsigned char reg);

void udpsend(unsigned *dta,unsigned int len,unsigned char dest);


#endif
