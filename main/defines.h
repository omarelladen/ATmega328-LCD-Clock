// Serial pins
// #define PIN_D0  0
// #define PIN_D1  1

// #define PIN_D2  2
// #define PIN_D3  3

// LCD Shield pins
#define PIN_SHIELD_BTS  A0
#define PIN_LCD_D4      4
#define PIN_LCD_D5      5
#define PIN_LCD_D6      6
#define PIN_LCD_D7      7
#define PIN_LCD_RS      8
#define PIN_LCD_EN      9
#define PIN_LCD_LIGHT   10

// SPI pins
// #define PIN_MOSI  11
// #define PIN_MISO  12
// #define PIN_CLK   13


// Analog voltage in A0 for LCD Shield buttons
#define TH_SEL    800
#define TH_LEFT   600
#define TH_UP     400
#define TH_DOWN   200
#define TH_RIGHT  60

#define BT_DEBOUNCE_MS  50


// Buttons
typedef enum
{
    BT_IDLE,
    BT_SELECT,
    BT_LEFT,
    BT_RIGHT,
    BT_UP,
    BT_DOWN

} button_t;

// Screens
typedef enum
{
    S_DATE_TIME,
    S_DATE,
    S_TIME,
    S_CHRONO,
    S_TIMER,
    S_ALARM

} screen_t;
