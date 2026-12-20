#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

#include "secrets.h"

WebServer server(80);

void mainPage()
{
  server.send(200, "text/plain", "hi");
}

bool validInput(String data)
{
  if (data.length() == 0)
  {
    return 0;
  }
  int p = 1;
  double num = 0;
  int intg = 1;
  for (int i = 0; i < data.length() && intg == 1; i++)
  {
    if (data[i] >= '0' && data[i] <= '9')
    {
      num = num + (data[i] * p);
      p *= 10;
    }
    else if ((data[i] == ',' || data[i] == '.') && num != 0)
    {
      intg = -(++i);
    }
    else
    {
      return 0;
    }
  }
  if (intg < 0)
  {
    p = 0.1;
    for (int i = -intg; i < data.length(); i++)
    {
      if (data[i] >= '0' && data[i] <= '9')
      {
        num = num + (data[i] * p);
        p /= 10;
      }
      else
      {
        return 0;
      }
    }
  }
  return 1;
}

void setup()
{
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  server.on("/", mainPage);
  server.begin();
}

void loop()
{
  server.handleClient();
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