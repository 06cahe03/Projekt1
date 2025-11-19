/*
* Name: Projekt1
* Author: Carl Hellström Laxing
* Date: 2025-11-08
* Description: This project uses a ds3231 to measure time and displays the time to an 1306 oled display, 
* Further, it measures temprature and displays a mapped value to a 9g-servo-motor
*/

// Include libs
#include <RTClib.h>
#include <U8glib.h>
#include <Servo.h>

// Set defines
#define SERVO_PIN 9

// Construct objects
RTC_DS3231 rtc;
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK | U8G_I2C_OPT_FAST);
Servo servo;

void setup() {
  // Init serial
  Serial.begin(250000);

  // Init hardware stuff
  rtc.begin();
  servo.attach(SERVO_PIN);

  // Init oled font
  u8g.setFont(u8g_font_helvR10);
  u8g.setFontPosTop();

  // Reset time if power lost
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}

void loop() {
  // Fetch all the data
  DateTime ts = rtc.now();
  String time = getTime(ts);
  String date = getDate(ts);
  float temp = getTemp();

  // Write to screen and servo
  // The degree symbol was behaving incredibly weirdly, so this will have to do
  oledWrite(time + "\n" + date + "\n" + String(temp) + String((char) 0xB0) + "C");
  servoWrite(temp);

  // Wait a moment before next loop
  delay(50);
}

/*
* This function reads date from an DS3231 module and package the date as a String
* Parameters: void
* Returns: date in DD MMM. YYYY as String
*/
String getDate(DateTime ts) {
  char buf[13] = "DD MMM. YYYY";
  rtc.now().toString(buf);
  return String(buf);
}

/*
* This function reads time from an DS3231 module and package the time as a String
* Parameters: void
* Returns: time in hh:mm:ss as String
*/
String getTime(DateTime ts) {
  char buf[9] = "hh:mm:ss";
  rtc.now().toString(buf);
  return String(buf);
}

/*
* This function takes temperature from an DS3231 and returns as a float
* Parameters: void
* Returns: temperature as float
*/
float getTemp() {
  return rtc.getTemperature();
}

/*
* This function takes a string and draws it to an oled display
* Parameters: - text: String to write to display
* Returns: void
*/
void oledWrite(String text) {
  u8g.firstPage();
  do {
    int y = 0;
    int off = 0;
    // Loop iterating over each line in string
    while (true) {
      // Find next newline character
      int idx = text.indexOf('\n', off);
      // No more newlines
      if (idx == -1) {
        // Write the rest if anything left
        if (off < text.length()) {
          u8g.drawStr(0, y, text.substring(off).c_str());
        }
        break;
      }
      // Draw current line at the specified y line
      u8g.drawStr(0, y, text.substring(off, idx).c_str());
      // Increment y and set offset to old index
      y += 14;
      off = idx + 1;
    }
  } while (u8g.nextPage());
}

/*
* Takes a temperature value and maps it to corresponding degree on a servo
* Parameters: - value: temperature as float
* Returns: void
*/
void servoWrite(float value) {
  int val = map(value * 4, 10 * 4, 50 * 4, 0, 180);
  servo.write(val);
}
