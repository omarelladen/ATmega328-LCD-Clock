#include <LiquidCrystal.h>

#include "defines.h"

#include "date.h"
#include "chrono.h"
#include "timer.h"
#include "alarm.h"


LiquidCrystal lcd(PIN_LCD_RS,
                  PIN_LCD_EN,
                  PIN_LCD_D4,
                  PIN_LCD_D5,
                  PIN_LCD_D6,
                  PIN_LCD_D7);

Date   g_date;
Timer  g_timer;
Chrono g_chrono;
Alarm  g_alarm(&g_date);

bool g_light_is_on = true;
screen_t g_current_screen = S_DATE_TIME;
button_t g_prev_bt = BT_IDLE;
int8_t g_pos_cursor = 0;
unsigned long g_last_bt_press = 0;


void setup()
{
    pinMode(PIN_LCD_LIGHT,  INPUT);
    pinMode(PIN_SHIELD_BTS, INPUT);
    pinMode(LED_BUILTIN,    OUTPUT);

    digitalWrite(LED_BUILTIN, LOW);

    lcd.begin(16, 2);
}

void toggleLight()
{
    if (g_light_is_on)
    {
        pinMode(PIN_LCD_LIGHT, OUTPUT);
        digitalWrite(PIN_LCD_LIGHT, LOW);
        g_light_is_on = false;
    }
    else
    {
        pinMode(PIN_LCD_LIGHT, INPUT);
        g_light_is_on = true;
    }
}

void screenIncrement()
{
    g_current_screen = static_cast<screen_t>(static_cast<int>(g_current_screen) - 1);
}

void screenDecrement()
{
    g_current_screen = static_cast<screen_t>(static_cast<int>(g_current_screen) + 1);
}

void btLeft()
{
    if (g_current_screen == S_DATE ||
        g_current_screen == S_TIME ||
        g_current_screen == S_CHRONO ||
        g_current_screen == S_TIMER)
    {
        if (g_pos_cursor == 8)
        {
            g_pos_cursor = 0;
            lcd.clear();
        }
        else if (g_pos_cursor > 8)
        {
            if (g_pos_cursor == 11 || g_pos_cursor == 14)
                g_pos_cursor -= 2;
            else
                g_pos_cursor--;
            lcd.clear();
        }
    }
    else if (g_current_screen == S_ALARM)
    {
        if (g_pos_cursor == 3)
        {
            g_pos_cursor = 0;
            lcd.clear();
        }
        else if (g_pos_cursor > 2)
        {
            if (g_pos_cursor == 6 || g_pos_cursor == 9)
                g_pos_cursor -= 2;
            else if (g_pos_cursor == 13)
                g_pos_cursor -= 3;
            else
                g_pos_cursor--;
            lcd.clear();
        }
    }
}

void btRight()
{
    if (g_current_screen == S_DATE ||
        g_current_screen == S_TIME ||
        g_current_screen == S_CHRONO ||
        g_current_screen == S_TIMER)
    {
        if (g_pos_cursor == 0)
        {
            g_pos_cursor = 8;
            lcd.clear();
        }
        else if (g_pos_cursor < 15)
        {
            if (g_pos_cursor == 9 || g_pos_cursor == 12)
                g_pos_cursor += 2;
            else
                g_pos_cursor++;
            lcd.clear();
        }
    }
    else if (g_current_screen == S_ALARM)
    {
        if (g_pos_cursor == 0)
        {
            g_pos_cursor = 3;
            lcd.clear();
        }
        else if (g_pos_cursor < 14)
        {
            if (g_pos_cursor == 4 || g_pos_cursor == 7)
                g_pos_cursor += 2;
            else if (g_pos_cursor == 10)
                g_pos_cursor += 3;
            else
                g_pos_cursor++;
            lcd.clear();
        }
    }
}

void btUp()
{
    if (g_pos_cursor == 0)
    {
        if (g_current_screen != S_DATE_TIME)
        {
            screenIncrement();
            lcd.clear();
        }
    }
    else
    {
        switch (g_current_screen)
        {
        case S_DATE:
            g_date.curUpDate(g_pos_cursor);
            break;
        case S_TIME:
            g_date.curUpTime(g_pos_cursor);
            break;
        case S_CHRONO:
            g_chrono.curUp(g_pos_cursor);
            break;
        case S_TIMER:
            g_timer.curUp(g_pos_cursor);
            break;
        case S_ALARM:
            g_alarm.curUp(g_pos_cursor);
            break;
        default:
            break;
        }
    }
}

void btDown()
{
    if (g_pos_cursor == 0)
    {
        if (g_current_screen != S_ALARM)
        {
            screenDecrement();
            lcd.clear();
        }
    }
    else
    {
        switch (g_current_screen)
        {
        case S_DATE:
            g_date.curDownDate(g_pos_cursor);
            break;
        case S_TIME:
            g_date.curDownTime(g_pos_cursor);
            break;
        case S_CHRONO:
            g_chrono.curDown(g_pos_cursor);
            break;
        case S_TIMER:
            g_timer.curDown(g_pos_cursor);
            break;
        case S_ALARM:
            g_alarm.curDown(g_pos_cursor);
            break;
        default:
            break;
        }
    }
}

void btSelect()
{
    // Selection action for each screen
    switch (g_current_screen)
    {
    case S_DATE_TIME:
        toggleLight();
        break;
    case S_CHRONO:
        g_chrono.toggle();
        break;
    case S_TIMER:
        g_timer.toggle();
        break;
    default:
        break;
    }
}

void btReleased(button_t bt)
{
    if (bt == BT_DOWN)
        btDown();
    else if (bt == BT_UP)
        btUp();
    else if (bt == BT_SELECT)
        btSelect();
    else if (bt == BT_LEFT)
        btLeft();
    else if (bt == BT_RIGHT)
        btRight();
}

int8_t checkButtonPress()
{
    button_t bt;
    const int16_t bt_analog_value = analogRead(PIN_SHIELD_BTS);

    if (bt_analog_value < TH_RIGHT)
        bt = BT_RIGHT;
    else if (bt_analog_value < TH_DOWN)
        bt = BT_UP;
    else if (bt_analog_value < TH_UP)
        bt = BT_DOWN;
    else if (bt_analog_value < TH_LEFT)
        bt = BT_LEFT;
    else if (bt_analog_value < TH_SEL)
        bt = BT_SELECT;
    else
        bt = BT_IDLE;

    return bt;
}

void handleButtonPress(const button_t bt)
{
    if ((millis() - g_last_bt_press) > BT_DEBOUNCE_MS)
    {
        if ((bt == BT_IDLE) && (g_prev_bt != BT_IDLE))
        {
            btReleased(g_prev_bt);
            g_last_bt_press = millis();
        }
    }
    g_prev_bt = bt;
}


void loop()
{
    // Event Management
    const int8_t bt_pressed = checkButtonPress();
    handleButtonPress(bt_pressed);

    // Print current screen
    switch (g_current_screen)
    {
    case S_DATE_TIME:
        g_date.printDateAndTime(&lcd);
        break;
    case S_DATE:
        g_date.printDate(&lcd);
        break;
    case S_TIME:
        g_date.printTime(&lcd);
        break;
    case S_CHRONO:
        g_chrono.print(&lcd);
        break;
    case S_TIMER:
        g_timer.print(&lcd);
        break;
    case S_ALARM:
        g_alarm.print(&lcd);
        break;
    default:
        break;
    }

    // Print cursor
    if (g_pos_cursor != 0)
    {
        lcd.setCursor(g_pos_cursor, 1);
        lcd.print(F("-"));
    }

    // Execute on background
    g_date.execute();
    g_chrono.execute();
    g_timer.execute();
    g_alarm.execute();
}
