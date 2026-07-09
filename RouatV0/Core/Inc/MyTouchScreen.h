#if !defined(__MY_TOUCHSCREEN_H)
#define __MY_TOUCHSCREEN_H
#include "stm32f4xx_hal.h"

#define LCD_PAGE0_DISP_CoilHeight         (uint16_t)0x4100
#define LCD_PAGE0_DISP_UpwardRevValue     (uint16_t)0x4102 
#define LCD_PAGE0_DISP_RealTimeLocation   (uint16_t)0x4104
#define LCD_PAGE0_DISP_DownWardRevValue   (uint16_t)0x4106 
#define LCD_PAGE0_DISP_NumberOfCoils      (uint16_t)0x4108   
#define LCD_PAGE0_DISP_WindingSpeed       (uint16_t)0x410A  
#define LCD_PAGE0_DISP_WireSpeed          (uint16_t)0x410C 

#define LCD_PAGE0_DISP_MPB1               (uint16_t)0x410E
#define LCD_PAGE0_DISP_MPB2               (uint16_t)0x4110
#define LCD_PAGE0_DISP_MPB3               (uint16_t)0x4112
#define LCD_PAGE0_DISP_MPB4               (uint16_t)0x4114

#define LCD_PAGE0_DISP_OperationMode      (uint16_t)0x5100
#define LCD_PAGE0_DISP_CableWorkSt        (uint16_t)0x5101
#define LCD_PAGE0_DISP_CableRunDir        (uint16_t)0x5102
#define LCD_PAGE0_DISP_ApproachSwitchSt   (uint16_t)0x5103
#define LCD_PAGE0_DISP_PutteSt            (uint16_t)0x5107
#define LCD_PAGE0_DISP_WindMachWorkSt     (uint16_t)0x5104
#define LCD_PAGE0_DISP_WindMachRunDir     (uint16_t)0x5105
#define LCD_PAGE0_DISP_LimitSwitchSt      (uint16_t)0x5106

typedef struct
{ 
 	uint8_t isNewData;//0:no, 1:yes
	uint16_t iDATA;//
 }PAGE_0_Show_DATA;

typedef struct
{
	uint8_t isNewData;//0:no, 1:yes
	uint8_t iSTATE;
}PAGE_0_STATE_DATA;

typedef struct
{
		PAGE_0_Show_DATA    CoilHeight_data;
		PAGE_0_Show_DATA    UpwardRevValue_data; 
		PAGE_0_Show_DATA   	RealTimeLocation_data; 
		PAGE_0_Show_DATA    DownWardRevValue_data; 
		PAGE_0_Show_DATA    NumberOfCoils_data; 
		PAGE_0_Show_DATA    WindingSpeed_data; 
		PAGE_0_Show_DATA    WireSpeed_data; 
	
		PAGE_0_Show_DATA    MPB1_data; 
		PAGE_0_Show_DATA    MPB2_data; 
		PAGE_0_Show_DATA    MPB3_data; 
		PAGE_0_Show_DATA    MPB4_data;
	
		PAGE_0_Show_DATA    OperationMode_data; 
		PAGE_0_Show_DATA    CableWorkSt_data; 
		PAGE_0_Show_DATA    CableRunDir_data; 
		PAGE_0_Show_DATA    ApproachSwitchSt_data; 
		PAGE_0_Show_DATA    PutteSt_data; 
		PAGE_0_Show_DATA    WindMachWorkSt_data; 	
		PAGE_0_Show_DATA    WindMachRunDir_data; 
		PAGE_0_Show_DATA    LimitSwitchSt_data; 
}TOUCH_SCREEN_PAGE_0;

extern uint8_t s_TxFrame[30];

void CreateTxFrame(uint16_t lcdaddr,uint8_t instruction, uint32_t showdata, uint8_t datalen);
void LcdPage0Init(void);
static void FlushLcddata(uint16_t lcdaddr, uint16_t showdata, uint8_t datalen);
static void FlushLcdState(uint16_t lcdaddr, uint16_t showstate, uint8_t datalen);
void FlushLcdPage0(void);
void CHENG_lcdPige(uint8_t uPige);

extern void LcdPage0Init(void);
extern void FlushLcdPage0(void );
extern void CHENG_lcdPige(uint8_t uPige); 

extern volatile TOUCH_SCREEN_PAGE_0 g_page0Infos; 
#endif
