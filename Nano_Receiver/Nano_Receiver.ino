#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>

SoftwareSerial HC12(2,3);

LiquidCrystal_I2C lcd(0x27,16,2);

#define BUZZER 8

bool lowWater = false;

String scrollText =
"WATER REFILL ALERT SYSTEM   ";

int scrollPos = 0;

unsigned long lastScroll = 0;

void buzzerAlert()
{
  Serial.println("STARTING BUZZER ALERT");

  for(int i=1;i<=5;i++)
  {
    Serial.print("Cycle ");
    Serial.println(i);

    digitalWrite(BUZZER, HIGH);
    delay(2000);

    digitalWrite(BUZZER, LOW);
    delay(1000);
  }

  Serial.println("BUZZER ALERT COMPLETE");
}

void setup()
{
  Serial.begin(9600);

  HC12.begin(9600);

  pinMode(BUZZER, OUTPUT);

  digitalWrite(BUZZER, LOW);

  lcd.init();
  lcd.backlight();

  Serial.println("========================");
  Serial.println("HC12 RECEIVER READY");
  Serial.println("========================");
}

void loop()
{
  if(HC12.available())
  {
    String msg =
      HC12.readStringUntil('\n');

    msg.trim();

    Serial.print("HC12 RX --> ");
    Serial.println(msg);

    if(msg == "CAN-01,LOW")
    {
      lowWater = true;

      Serial.println("LOW WATER COMMAND RECEIVED");

      lcd.clear();

      lcd.setCursor(0,0);
      lcd.print("CAN-01");

      lcd.setCursor(0,1);
      lcd.print("REFILL WATER");

      buzzerAlert();
    }

    if(msg == "CAN-01,OK")
    {
      lowWater = false;

      Serial.println("WATER RESTORED");

      lcd.clear();
    }
  }

  if(!lowWater)
  {
    if(millis() - lastScroll > 300)
    {
      lastScroll = millis();

      String fullText =
      scrollText + scrollText;

      lcd.setCursor(0,0);

      lcd.print(
        fullText.substring(
        scrollPos,
        scrollPos + 16)
      );

      lcd.setCursor(0,1);
      lcd.print("                ");

      scrollPos++;

      if(scrollPos >= scrollText.length())
        scrollPos = 0;
    }
  }
}
