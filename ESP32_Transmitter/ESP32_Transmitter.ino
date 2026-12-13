#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

#define FLOAT_SWITCH 4

HardwareSerial HC12(2);

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

#define BOT_TOKEN "YOUR_BOT_TOKEN"
#define CHAT_ID "YOUR_CHAT_ID"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

bool lowState = false;

unsigned long lastCheck = 0;
const unsigned long CHECK_INTERVAL = 10000;

unsigned long lowStartTime = 0;

bool r1 = false;
bool r2 = false;
bool r3 = false;

void sendTelegram(String msg)
{
  Serial.println("Telegram Sending...");

  bool sent = bot.sendMessage(CHAT_ID, msg, "");

  if(sent)
    Serial.println("Telegram Sent Successfully");
  else
    Serial.println("Telegram Failed");
}

void setup()
{
  Serial.begin(115200);

  pinMode(FLOAT_SWITCH, INPUT_PULLUP);

  HC12.begin(9600, SERIAL_8N1, 19, 18);

  Serial.println("================================");
  Serial.println("SMART WATER REFILL ALERT SYSTEM");
  Serial.println("DEVICE : CAN-01");
  Serial.println("================================");

  WiFi.begin(ssid, password);

  Serial.print("Connecting WiFi");

  while(WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");

  client.setInsecure();

  Serial.println("System Ready");
}

void loop()
{
  if(millis() - lastCheck >= CHECK_INTERVAL)
  {
    lastCheck = millis();

    int state = digitalRead(FLOAT_SWITCH);

    Serial.println();
    Serial.println("-----------------------");
    Serial.print("Float Switch = ");
    Serial.println(state);

    bool waterLow = (state == LOW);

    if(waterLow && !lowState)
    {
      lowState = true;

      r1 = false;
      r2 = false;
      r3 = false;

      lowStartTime = millis();

      Serial.println("LOW WATER DETECTED");

      Serial.println("HC12 TX --> CAN-01,LOW");
      HC12.println("CAN-01,LOW");

      sendTelegram(
        "🚨 WATER LEVEL ALERT!\n\n"
        "Device: CAN-01\n"
        "Status: LOW WATER\n\n"
        "Please refill the water container."
      );
    }

    if(!waterLow && lowState)
    {
      lowState = false;

      Serial.println("WATER RESTORED");

      Serial.println("HC12 TX --> CAN-01,OK");
      HC12.println("CAN-01,OK");
    }
  }

  if(lowState)
  {
    unsigned long elapsed = millis() - lowStartTime;

    if(elapsed >= 60000 && !r1)
    {
      r1 = true;

      sendTelegram(
        "🔔 Reminder #1\n\n"
        "CAN-01 water level still LOW."
      );
    }

    if(elapsed >= 120000 && !r2)
    {
      r2 = true;

      sendTelegram(
        "🔔 Reminder #2\n\n"
        "Please refill CAN-01."
      );
    }

    if(elapsed >= 180000 && !r3)
    {
      r3 = true;

      sendTelegram(
        "⚠ FINAL REMINDER\n\n"
        "CAN-01 still LOW."
      );
    }
  }
}