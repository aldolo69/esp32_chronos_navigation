/*
   MIT License

  Copyright (c) 2024 Felix Biego

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
  SOFTWARE.

  ______________  _____
  ___  __/___  /_ ___(_)_____ _______ _______
  __  /_  __  __ \__  / _  _ \__  __ `/_  __ \
  _  __/  _  /_/ /_  /  /  __/_  /_/ / / /_/ /
  /_/     /_.___/ /_/   \___/ _\__, /  \____/
                              /____/

*/
#include <Arduino.h>
#include <U8g2lib.h>
#include <ChronosESP32.h>

U8G2_ST7565_ERC12864_ALT_F_4W_SW_SPI u8g2(U8G2_R0, /* clock=*/ 26, /* data=*/ 27, /* cs=*/ 32, /* dc=*/ 25, /* reset=*/ 33);

#define debug_to_serial
/************************
   SETUP GRAPHICS
*/

void u8g2_prepare(void) {
  u8g2.setFont(u8g2_font_10x20_mf);
  u8g2.setFontRefHeightExtendedText();
  u8g2.setDrawColor(1);
  u8g2.setFontPosTop();
  u8g2.setFontDirection(0);
}



ChronosESP32 watch("Chronos Nav"); // set the bluetooth name

bool change = false;

void connectionCallback(bool state)
{
  Serial.print("Connection state: ");
  Serial.println(state ? "Connected" : "Disconnected");
}

void notificationCallback(Notification notification)
{
  Serial.print("Notification received at ");
  Serial.println(notification.time);
  Serial.print("From: ");
  Serial.print(notification.app);
  Serial.print("\tIcon: ");
  Serial.println(notification.icon);
  Serial.println(notification.title);
  Serial.println(notification.message);

}



void display_icon(void )
{
  Navigation nav = watch.getNavigation();
  if (nav.hasIcon == false) return;
  u8g2.drawBitmap(0, 0, 6, 48, nav.icon);


  //  for (int y = 0; y < 48; y++)
  //  {
  //    Serial.println("");
  //    for (int x = 0; x < 6; x++)
  //    {
  //      int bits = nav.icon[x + y * 6];
  //
  //      for (int bitmapbits = 128; bitmapbits != 0; bitmapbits = bitmapbits / 2)
  //      {
  //        if ((bits & bitmapbits) != 0) {
  //          Serial.print("X");
  //        }
  //        else
  //        {
  //          Serial.print(".");
  //        }
  //      }
  //    }
  //  }

}

/*****************************


   48

   64
 *****************************/

void get_str_from(String i_str, int i_offset, int i_len, char *o_str)
{
  o_str[0] = 0;
  if (i_str.length() < (i_offset + 1)) return;
  strncpy(o_str, i_str.substring(i_offset, i_offset + i_len  ).c_str(), i_len);
  o_str[i_len] = 0;
}

int cerca_max_car(String s, int i_max)
{
  int i_index = 0;
  int i_found = 0;
  unsigned char i_charat;
  unsigned char i_charatmasked;
  

  if (s.length() == 0) return 0;

  for (;;)
  {
    if (i_found == i_max) return (i_index);
    if (s.length() == i_index) return (i_index);
    i_charat=(unsigned char)s.charAt(i_index);
    
    i_charatmasked=(i_charat&0b10000000);
    if(i_charatmasked==0b00000000)
    {
      i_found++;
      i_index+=1;  
      continue;
    }
    
    i_charatmasked=(i_charat&0b11100000);
    if(i_charatmasked==0b11000000)
    {
      i_found++;
      i_index+=2;
      continue;
    }
   
    i_charatmasked=(i_charat&0b11110000);
    if(i_charatmasked==0b11100000)
    {
      i_found++;
      i_index+=3;  
      continue;
    }
  }
}

void display_notification(void)
{
  Navigation nav = watch.getNavigation();
  int i_offset = 0;
  int i_len = 9;
  int i_len_utf8;
  int i_string_len;
  int i_y = 0;
  i_string_len = nav.title.length();
  if (i_string_len != 0)
  {
    u8g2.setFont(u8g2_font_helvB12_tf);//9 width 13 height
    u8g2.setCursor(00, 50);
    u8g2.print(nav.title.substring(0, 9)); //distance
  }

  i_string_len = nav.directions.length();
  if (i_string_len == 0) return;

  u8g2.setFont(u8g2_font_t0_17b_mf);//u8g2_font_10x20_mf);//20height 10 width


  u8g2.setCursor(48, i_y);
  i_len_utf8 = cerca_max_car(nav.directions.substring(i_offset), i_len);
  u8g2.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  Serial.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  i_offset += i_len_utf8;
  i_y += 16;
  if (i_string_len < (i_offset + 1)) return;

  u8g2.setCursor(48, i_y);
  i_len_utf8 = cerca_max_car(nav.directions.substring(i_offset), i_len);
  u8g2.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  Serial.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  i_offset += i_len_utf8;
  i_y += 16;
  if (i_string_len < (i_offset + 1)) return;

  u8g2.setCursor(48, i_y);
  i_len_utf8 = cerca_max_car(nav.directions.substring(i_offset), i_len);
  u8g2.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  Serial.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  i_offset += i_len_utf8;
  i_y += 16;
  if (i_string_len < (i_offset + 1)) return;

  u8g2.setCursor(48, i_y);
  i_len_utf8 = cerca_max_car(nav.directions.substring(i_offset), i_len);
  u8g2.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  Serial.print(nav.directions.substring(i_offset, i_offset + i_len_utf8  ));
  i_offset += i_len_utf8;
  i_y += 16;
  if (i_string_len < (i_offset + 1)) return;
  ;;;;;

}



void stampacaratteristringa(String s)
{
  unsigned char* ptr;
  ptr = (unsigned char *) s.c_str();
  for (; *ptr != 0; ptr++)
  {
    Serial.print((int)*ptr);
    Serial.print(" ");
  }

}



void configCallback(Config config, uint32_t a, uint32_t b)
{
  switch (config)
  {
    case CF_NAV_DATA:
      Serial.print("Navigation state: ");
      Serial.println(a ? "Active" : "Inactive");
      change = true;
      if (a)
      {
        Navigation nav = watch.getNavigation();
        Serial.println(nav.directions);
        Serial.println(nav.eta);
        Serial.println(nav.duration);
        Serial.println(nav.distance);
        Serial.println(nav.title);

        stampacaratteristringa(nav.directions);

        Serial.print("icon?");
        Serial.println(nav.hasIcon == true ? "Y" : "N");

      }



      break;
    case CF_NAV_ICON:
      Serial.print("Navigation Icon data, position: ");
      Serial.println(a);
      Serial.print("Icon CRC: ");
      Serial.printf("0x%04X\n", b);
      change = true;
      //   display_icon();
      //   u8g2.sendBuffer();

      break;
  }
}







void setup()
{
  Serial.begin(115200);

  // set the callbacks before calling begin funtion
  watch.setConnectionCallback(connectionCallback);
  watch.setNotificationCallback(notificationCallback);
  watch.setConfigurationCallback(configCallback);

  watch.begin(); // initializes the BLE
  // make sure the ESP32 is not paired with your phone in the bluetooth settings
  // go to Chronos app > Watches tab > Watches button > Pair New Devices > Search > Select your board
  // you only need to do it once. To disconnect, click on the rotating icon (Top Right)

  Serial.println(watch.getAddress()); // mac address, call after begin()

  watch.setBattery(99); // set the battery level, will be synced to the app

  u8g2.begin();
  u8g2.enableUTF8Print();    // enable UTF8 support for the Arduino print() function
  u8g2.setContrast(80);
  u8g2.clearBuffer();
  u8g2_prepare();

}

void loop()
{
  static uint32_t lastUpdate = 0;
  static uint32_t lastChange = 0;
  boolean bChange;
  static boolean bFirstUpdate = false;
  static uint32_t delayFromLastUpdate;

  watch.loop(); // handles internal routine functions
  Navigation nav = watch.getNavigation();


  if (change)
  {
    bFirstUpdate = true; //at least one notification
    lastUpdate = lastChange = millis(); //a real change
    bChange = true;
    change = false;
  }
  else
  {

    if (bFirstUpdate) //delay 1 minut
    {
      delayFromLastUpdate = 60L * 1000L;
    }
    else //delay 10 seconds
    {
      delayFromLastUpdate = 10L * 1000L;
    }

    //no change by more then x seconds. do something!

    if ( (millis() - lastChange) > delayFromLastUpdate ) //refresh display in any case...
    {
      lastChange = millis();
      u8g2.clearBuffer();
      static float a = 0;
      u8g2.drawCircle(64, 32, 22, U8G2_DRAW_ALL);
      u8g2.drawCircle(64, 32, 21, U8G2_DRAW_ALL);
      u8g2.drawLine(64, 32, 64, 32 - 12);
      u8g2.drawLine(64, 32, 64 + 18 * cos(a / 6.28), 32 - 18 * sin(a / 6.28));
      a += 36;
      if (a >= 360) a = 0;
      u8g2.sendBuffer();
    }

    return;
  }






  if ((millis() - lastUpdate) > 1000L ) //refresh display in any case...
  {
    bChange = true;
    lastUpdate = millis();
  }


  if (bChange && nav.title != "") {
    u8g2.clearBuffer();
    display_icon();
    display_notification();
    u8g2.sendBuffer();
  }



}
