#include "NEUQ_lib_include.h"

LCD200_Config_Struct  LCD200_Config={0};


void NEUQ_LCD200_WriteCommand(uint8_t lcd_command){
	NEUQ_Hard_SPI_wait_idle(LCD200_SPI_USE);
	NEUQ_GPIO_write(LCD200_DC_USE,GPIO_Low);//	DC引脚输出低，代表写指令
	NEUQ_Hard_SPI_write_byte(LCD200_SPI_USE,LCD200_CS_USE,lcd_command);// 发送数据
	NEUQ_Hard_SPI_wait_idle(LCD200_SPI_USE);//	等待通信完成
	NEUQ_GPIO_write(LCD200_DC_USE,GPIO_High);//	DC引脚输出高，代表写数据		
}

void NEUQ_LCD200_WriteData_8bit(uint8_t lcd_data){
	NEUQ_Hard_SPI_write_byte(LCD200_SPI_USE,LCD200_CS_USE,lcd_data);// 发送数据
}

void NEUQ_LCD200_WriteData_16bit(uint16_t lcd_data){
	NEUQ_Hard_SPI_write_2byte(LCD200_SPI_USE,LCD200_CS_USE,lcd_data);// 发送数据
}

void NEUQ_LCD200_WriteData_16bit_in_8bit_mode(uint16_t lcd_data){
	NEUQ_Hard_SPI_write_byte(LCD200_SPI_USE,LCD200_CS_USE,lcd_data>>8);// 发送高字节
	NEUQ_Hard_SPI_write_byte(LCD200_SPI_USE,LCD200_CS_USE,lcd_data);// 发送低字节
}

void NEUQ_LCD200_WriteBuff(uint16_t *DataBuff, uint16_t DataSize){
	NEUQ_Hard_SPI_switch_to_16bit_mode(LCD200_SPI_USE);
	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_Low);

	NEUQ_Hard_SPI_write_16bit_data(LCD200_SPI_USE,LCD200_CS_USE,DataBuff,DataSize);
	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_High);

	NEUQ_Hard_SPI_wait_idle(LCD200_SPI_USE);//	等待通信完成
	NEUQ_Hard_SPI_switch_to_8bit_mode(LCD200_SPI_USE);
}

void NEUQ_LCD200_init(void){
	NEUQ_Hard_SPI_init(LCD200_SPI_USE,LCD200_SCK_USE,LCD200_SDA_USE,LCD200_CS_USE);
    HAL_Delay(10);               // 屏幕刚完成复位时（包括上电复位），需要等待5ms才能发送指令


	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_Low);	// 片选拉低，使能IC，开始通信

 	NEUQ_LCD200_WriteCommand(0x36);       // 显存访问控制 指令，用于设置访问显存的方式
	NEUQ_LCD200_WriteData_8bit(0x00);     // 配置成 从上到下、从左到右，RGB像素格式

	NEUQ_LCD200_WriteCommand(0x3A);			// 接口像素格式 指令，用于设置使用 12位、16位还是18位色
	NEUQ_LCD200_WriteData_8bit(0x05);     // 此处配置成 16位 像素格式

// 接下来很多都是电压设置指令，直接使用厂家给设定值
 	NEUQ_LCD200_WriteCommand(0xB2);			
	NEUQ_LCD200_WriteData_8bit(0x0C);
	NEUQ_LCD200_WriteData_8bit(0x0C); 
	NEUQ_LCD200_WriteData_8bit(0x00); 
	NEUQ_LCD200_WriteData_8bit(0x33); 
	NEUQ_LCD200_WriteData_8bit(0x33); 			

	NEUQ_LCD200_WriteCommand(0xB7);		   // 栅极电压设置指令	
	NEUQ_LCD200_WriteData_8bit(0x35);     // VGH = 13.26V，VGL = -10.43V

	NEUQ_LCD200_WriteCommand(0xBB);			// 公共电压设置指令
	NEUQ_LCD200_WriteData_8bit(0x19);     // VCOM = 1.35V

	NEUQ_LCD200_WriteCommand(0xC0);
	NEUQ_LCD200_WriteData_8bit(0x2C);

	NEUQ_LCD200_WriteCommand(0xC2);       // VDV 和 VRH 来源设置
	NEUQ_LCD200_WriteData_8bit(0x01);     // VDV 和 VRH 由用户自由配置

	NEUQ_LCD200_WriteCommand(0xC3);			// VRH电压 设置指令  
	NEUQ_LCD200_WriteData_8bit(0x12);     // VRH电压 = 4.6+( vcom+vcom offset+vdv)
				
	NEUQ_LCD200_WriteCommand(0xC4);		   // VDV电压 设置指令	
	NEUQ_LCD200_WriteData_8bit(0x20);     // VDV电压 = 0v

	NEUQ_LCD200_WriteCommand(0xC6); 		// 正常模式的帧率控制指令
	NEUQ_LCD200_WriteData_8bit(0x0F);   	// 设置屏幕控制器的刷新帧率为60帧    

	NEUQ_LCD200_WriteCommand(0xD0);			// 电源控制指令
	NEUQ_LCD200_WriteData_8bit(0xA4);     // 无效数据，固定写入0xA4
	NEUQ_LCD200_WriteData_8bit(0xA1);     // AVDD = 6.8V ，AVDD = -4.8V ，VDS = 2.3V

	NEUQ_LCD200_WriteCommand(0xE0);       // 正极电压伽马值设定
	NEUQ_LCD200_WriteData_8bit(0xD0);
	NEUQ_LCD200_WriteData_8bit(0x04);
	NEUQ_LCD200_WriteData_8bit(0x0D);
	NEUQ_LCD200_WriteData_8bit(0x11);
	NEUQ_LCD200_WriteData_8bit(0x13);
	NEUQ_LCD200_WriteData_8bit(0x2B);
	NEUQ_LCD200_WriteData_8bit(0x3F);
	NEUQ_LCD200_WriteData_8bit(0x54);
	NEUQ_LCD200_WriteData_8bit(0x4C);
	NEUQ_LCD200_WriteData_8bit(0x18);
	NEUQ_LCD200_WriteData_8bit(0x0D);
	NEUQ_LCD200_WriteData_8bit(0x0B);
	NEUQ_LCD200_WriteData_8bit(0x1F);
	NEUQ_LCD200_WriteData_8bit(0x23);

	NEUQ_LCD200_WriteCommand(0xE1);      // 负极电压伽马值设定
	NEUQ_LCD200_WriteData_8bit(0xD0);
	NEUQ_LCD200_WriteData_8bit(0x04);
	NEUQ_LCD200_WriteData_8bit(0x0C);
	NEUQ_LCD200_WriteData_8bit(0x11);
	NEUQ_LCD200_WriteData_8bit(0x13);
	NEUQ_LCD200_WriteData_8bit(0x2C);
	NEUQ_LCD200_WriteData_8bit(0x3F);
	NEUQ_LCD200_WriteData_8bit(0x44);
	NEUQ_LCD200_WriteData_8bit(0x51);
	NEUQ_LCD200_WriteData_8bit(0x2F);
	NEUQ_LCD200_WriteData_8bit(0x1F);
	NEUQ_LCD200_WriteData_8bit(0x1F);
	NEUQ_LCD200_WriteData_8bit(0x20);
	NEUQ_LCD200_WriteData_8bit(0x23);

	NEUQ_LCD200_WriteCommand(0x21);       // 打开反显，因为面板是常黑型，操作需要反过来

 // 退出休眠指令，LCD控制器在刚上电、复位时，会自动进入休眠模式 ，因此操作屏幕之前，需要退出休眠  
	NEUQ_LCD200_WriteCommand(0x11);       // 退出休眠 指令
    HAL_Delay(120);               // 需要等待120ms，让电源电压和时钟电路稳定下来

 // 打开显示指令，LCD控制器在刚上电、复位时，会自动关闭显示 
	NEUQ_LCD200_WriteCommand(0x29);       // 打开显示   	

	NEUQ_Hard_SPI_wait_idle(LCD200_SPI_USE);//	等待通信完成
	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_High);	// 片选拉高		

// 以下进行一些驱动的默认设置
	NEUQ_LCD200_SetDirection(LCD200_DIR_Cross);  	      //	设置显示方向
	NEUQ_LCD200_SetBackColor(LCD_WHITE);           // 设置背景色
    NEUQ_LCD200_SetPenColor(LCD_BLACK);               // 设置画笔色  
	NEUQ_LCD200_Clear();                           // 清屏

	// LCD_SetAsciiFont(&ASCII_Font24);       // 设置默认字体
	// LCD_ShowNumMode(Fill_Zero);	      	// 设置变量显示模式，多余位填充空格还是填充0

	// 全部设置完毕之后，打开背光	
	NEUQ_GPIO_write(LCD200_BL_USE,GPIO_High);  // 引脚输出高电平点亮背光
}

void NEUQ_LCD200_SetAddress(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2){
	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_Low);	// 片选拉低，使能IC
	
	NEUQ_LCD200_WriteCommand(0x2a);			//	列地址设置，即X坐标
	NEUQ_LCD200_WriteData_16bit_in_8bit_mode(x1+LCD200_Config.X_Offset);
	NEUQ_LCD200_WriteData_16bit_in_8bit_mode(x2+LCD200_Config.X_Offset);

	NEUQ_LCD200_WriteCommand(0x2b);			//	行地址设置，即Y坐标
	NEUQ_LCD200_WriteData_16bit_in_8bit_mode(y1+LCD200_Config.Y_Offset);
	NEUQ_LCD200_WriteData_16bit_in_8bit_mode(y2+LCD200_Config.Y_Offset);

	NEUQ_LCD200_WriteCommand(0x2c);			//	开始写入显存，即要显示的颜色数据
	
	NEUQ_Hard_SPI_wait_idle(LCD200_SPI_USE);//	等待通信完成
	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_High);	// 片选拉高	
}

void NEUQ_LCD200_SetPenColor(uint32_t Color){
	uint16_t Red_Value = 0, Green_Value = 0, Blue_Value = 0; //各个颜色通道的值

	Red_Value   = (uint16_t)((Color&0x00F80000)>>8);   // 转换成 16位 的RGB565颜色
	Green_Value = (uint16_t)((Color&0x0000FC00)>>5);
	Blue_Value  = (uint16_t)((Color&0x000000F8)>>3);

	LCD200_Config.Pen_Color = (uint16_t)(Red_Value | Green_Value | Blue_Value);  // 将颜色写入全局LCD参数		
}

void NEUQ_LCD200_SetBackColor(uint32_t Color){
	uint16_t Red_Value = 0, Green_Value = 0, Blue_Value = 0; //各个颜色通道的值

	Red_Value   = (uint16_t)((Color&0x00F80000)>>8);   // 转换成 16位 的RGB565颜色
	Green_Value = (uint16_t)((Color&0x0000FC00)>>5);
	Blue_Value  = (uint16_t)((Color&0x000000F8)>>3);

	LCD200_Config.Background_Color = (uint16_t)(Red_Value | Green_Value | Blue_Value);	// 将颜色写入全局LCD参数			   	
}

void NEUQ_LCD200_SetDirection(LCD200_DIR_ENUM dir){
	LCD200_Config.Direction = dir;    // 写入全局LCD参数

	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_Low);	// 片选拉低，使能IC
			
   if( dir == LCD200_DIR_Cross )   // 横屏显示
   {
      NEUQ_LCD200_WriteCommand(0x36);    		// 显存访问控制 指令，用于设置访问显存的方式
      NEUQ_LCD200_WriteData_8bit(0x70);        // 横屏显示
      LCD200_Config.X_Offset   = 0;             // 设置控制器坐标偏移量
      LCD200_Config.Y_Offset   = 0;   
      LCD200_Config.Width      = LCD200_Height;		// 重新赋值长、宽
      LCD200_Config.Height     = LCD200_Width;		
   }
   else if( dir == LCD200_DIR_Parallel )
   {
      NEUQ_LCD200_WriteCommand(0x36);    		// 显存访问控制 指令，用于设置访问显存的方式
      NEUQ_LCD200_WriteData_8bit(0x00);        // 垂直显示
      LCD200_Config.X_Offset   = 0;              // 设置控制器坐标偏移量
      LCD200_Config.Y_Offset   = 0;     
      LCD200_Config.Width      = LCD200_Width;		// 重新赋值长、宽
      LCD200_Config.Height     = LCD200_Height;						
   }
   else if( dir == LCD200_DIR_Cross_Flip )
   {
      NEUQ_LCD200_WriteCommand(0x36);   			 // 显存访问控制 指令，用于设置访问显存的方式
      NEUQ_LCD200_WriteData_8bit(0xA0);         // 横屏显示，并上下翻转，RGB像素格式
      LCD200_Config.X_Offset   = 0;              // 设置控制器坐标偏移量
      LCD200_Config.Y_Offset   = 0;      
      LCD200_Config.Width      = LCD200_Height;		 // 重新赋值长、宽
      LCD200_Config.Height     = LCD200_Width;				
   }
   else if( dir == LCD200_DIR_Parallel_Flip )
   {
      NEUQ_LCD200_WriteCommand(0x36);    		// 显存访问控制 指令，用于设置访问显存的方式
      NEUQ_LCD200_WriteData_8bit(0xC0);        // 垂直显示 ，并上下翻转，RGB像素格式
      LCD200_Config.X_Offset   = 0;              // 设置控制器坐标偏移量
      LCD200_Config.Y_Offset   = 0;     
      LCD200_Config.Width      = LCD200_Width;		// 重新赋值长、宽
      LCD200_Config.Height     = LCD200_Height;				
   }   
   NEUQ_Hard_SPI_wait_idle(LCD200_SPI_USE);//	等待通信完成
   NEUQ_GPIO_write(LCD200_CS_USE,GPIO_High);	// 片选拉高			
}

void NEUQ_LCD200_Clear(void){
	NEUQ_LCD200_SetAddress(0,0,LCD200_Config.Width-1,LCD200_Config.Height-1);			//设置坐标	
	NEUQ_Hard_SPI_switch_to_16bit_mode(LCD200_SPI_USE);
	
	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_Low);	// 片选拉低，使能IC，开始通信
	
	for(int i=0;i<LCD200_Config.Width*LCD200_Config.Height;i++){
		NEUQ_LCD200_WriteData_16bit(LCD200_Config.Background_Color);
	}
	NEUQ_Hard_SPI_wait_idle(LCD200_SPI_USE);//	等待通信完成
	NEUQ_GPIO_write(LCD200_CS_USE,GPIO_High);;	// 片选拉高	
	
	NEUQ_Hard_SPI_switch_to_8bit_mode(LCD200_SPI_USE);
}

