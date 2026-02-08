// User_Setup.h - 1.3寸TFT (无CS引脚)
#define USER_SETUP_INFO "1.3寸_TFT_240x240"

// 驱动芯片：可能是ST7789或ST7735
#define ST7789_DRIVER      // 大多数1.3寸用这个
// #define ST7735_DRIVER   // 如果ST7789不行换这个

// 屏幕尺寸（1.3寸通常是240x240或240x135）
#define TFT_WIDTH  240
#define TFT_HEIGHT 240     // 也可能是135

// 你的引脚定义（无CS引脚！）
#define TFT_MOSI 23   // SDA
#define TFT_SCLK 18   // SCL
#define TFT_CS   -1   // 重要：没有CS引脚，设为-1
#define TFT_DC   21   // DC
#define TFT_RST  22   // RES
#define TFT_BL   4    // BLK（背光）

// 屏幕方向（0-3，试试哪个正确）
#define TFT_ROTATION 1

// 颜色设置
#define TFT_BLACK   0x0000
#define TFT_BLUE    0x001F
#define TFT_RED     0xF800
#define TFT_GREEN   0x07E0
#define TFT_CYAN    0x07FF
#define TFT_MAGENTA 0xF81F
#define TFT_YELLOW  0xFFE0
#define TFT_WHITE   0xFFFF

// 启用功能
#define LOAD_GLCD   // 字体1
#define LOAD_FONT2  // 字体2
#define LOAD_FONT4  // 字体4
#define LOAD_FONT6  // 字体6
#define LOAD_FONT7  // 字体7
#define LOAD_FONT8  // 字体8
#define LOAD_GFXFF  // 免费字体

#define SMOOTH_FONT

// SPI设置
#define SPI_FREQUENCY  27000000  // 27MHz，如果闪屏就降低