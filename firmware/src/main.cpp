#include <Arduino.h>
#include <WiFi.h>

#include "web.h"
#include "secrets.h"
#include "validation.h"
#include "budget.h"

void setup()
{
  Serial.begin(115200);
  startBudget();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  startWeb();
}

void loop()
{
  handleWeb();
  if (Serial.available())
  {
    String data = Serial.readStringUntil('\n');
    Serial.println(data.length());
    int dataNumber = data.toInt();
    if (validInput(data))
    {
      if (dataNumber <= 100 && dataNumber >= 0)
      {
        Serial.print("Received data: ");
        Serial.println(data);
        dacWrite(25, (dataNumber / 100.) * 255);
      }
      else
      {
        Serial.println("Error: The input added was not in the range 0-100");
      }
    }
    else
    {
      Serial.println("Error: The input added was not a valid number");
    }
  }
}