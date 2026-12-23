/// blynk template id removed
/// blynk template name removed
/// blynk auth token removed

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <time.h>

WidgetTerminal terminal1(V4);
WidgetTerminal terminal2(V5);

char ssid[] = "Airtel_nain_7819";
char pass[] = "air84126";

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;      // IST = UTC +5:30
const int daylightOffset_sec = 0;

#define SOIL_PIN 34

BlynkTimer timer;

bool autoMode = true;
bool wateringDone = false;

String wateringTime1 = "";
String wateringTime2 = "";

int waterHour1 = -1;
int waterMinute1 = -1;
int waterSecond1 = -1;

int waterHour2 = -1;
int waterMinute2 = -1;
int waterSecond2 = -1;

void sendMoisture()
{
  int raw = analogRead(SOIL_PIN);

  // Convert to percentage
  int moisture = map(raw, 4095, 1150, 0, 100);
  moisture = constrain(moisture, 0, 100);

  Serial.print("Raw: ");
  Serial.print(raw);

  Serial.print("   Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  // Send to Blynk
  Blynk.virtualWrite(V0, moisture);
}

BLYNK_WRITE(V3)
{
  autoMode = param.asInt();

  if (autoMode)
  {
    Serial.println("AUTO MODE : ON");
    Blynk.virtualWrite(V1, "AUTO");
  }
  else
  {
    Serial.println("AUTO MODE : OFF");
    Blynk.virtualWrite(V1, "MANUAL");
  }
}

BLYNK_WRITE(V4)
{
  wateringTime1 = param.asStr();
  wateringTime1.trim();

  // Check format HH:MM:SS
  if (wateringTime1.length() != 8 ||
      wateringTime1.charAt(2) != ':' ||
      wateringTime1.charAt(5) != ':')
  {
    terminal1.println("Invalid Format!");
    terminal1.println("Use HH:MM:SS");
    terminal1.println("Example: 08:30:00");
    terminal1.flush();
    return;
  }

  // Check digits
  for (int i = 0; i < 8; i++)
  {
    if (i == 2 || i == 5) continue;

    if (!isDigit(wateringTime1.charAt(i)))
    {
      Serial.println("\nInvalid Format!");
      Serial.println("Use HH:MM:SS");
      return;
    }
  }

  int h = wateringTime1.substring(0,2).toInt();
  int m = wateringTime1.substring(3,5).toInt();
  int s = wateringTime1.substring(6,8).toInt();

  if (h > 23 || m > 59 || s > 59)
  {
    Serial.println("\nInvalid Time!");
    Serial.println("Hour: 00-23");
    Serial.println("Minute: 00-59");
    Serial.println("Second: 00-59");
    return;
  }

  waterHour1 = h;
  waterMinute1 = m;
  waterSecond1 = s;

  terminal1.println("Watering Time 1 Updated");
  terminal1.print("Time : ");
  terminal1.println(wateringTime1);
  terminal1.flush();
}

BLYNK_WRITE(V5)
{
  wateringTime2 = param.asStr();
  wateringTime2.trim();

  // Check format HH:MM:SS
  if (wateringTime2.length() != 8 ||
      wateringTime2.charAt(2) != ':' ||
      wateringTime2.charAt(5) != ':')
  {
    terminal2.println("Invalid Format!");
    terminal2.println("Use HH:MM:SS");
    terminal2.println("Example: 08:30:00");
    terminal2.flush();
    return;
  }

  // Check digits
  for (int i = 0; i < 8; i++)
  {
    if (i == 2 || i == 5) continue;

    if (!isDigit(wateringTime2.charAt(i)))
    {
      Serial.println("\nInvalid Format!");
      Serial.println("Use HH:MM:SS");
      return;
    }
  }

  int h = wateringTime2.substring(0,2).toInt();
  int m = wateringTime2.substring(3,5).toInt();
  int s = wateringTime2.substring(6,8).toInt();

  if (h > 23 || m > 59 || s > 59)
  {
    Serial.println("\nInvalid Time!");
    Serial.println("Hour: 00-23");
    Serial.println("Minute: 00-59");
    Serial.println("Second: 00-59");
    return;
  }

  waterHour2 = h;
  waterMinute2 = m;
  waterSecond2 = s;

  terminal1.println("Watering Time 1 Updated");
  terminal1.print("Time : ");
  terminal1.println(wateringTime1);
  terminal1.flush();
}

void setup()
{
  Serial.begin(115200);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  Serial.println("Waiting for NTP Time...");

  Blynk.virtualWrite(V3, 1);
  Blynk.virtualWrite(V1, "AUTO");
  autoMode = true;
  timer.setInterval(1000L, sendCurrentTime);
  timer.setInterval(1000L, sendMoisture);
  
}

void sendCurrentTime()
{
  struct tm timeinfo;

  if (!getLocalTime(&timeinfo, 5000))
{
    Serial.println("Waiting for NTP...");
    return;
}

  char currentTime[20];

  strftime(currentTime, sizeof(currentTime), "%H:%M:%S", &timeinfo);
  static String previousTime = "";

  if (previousTime != currentTime)
  {
    wateringDone = false;
    previousTime = currentTime;
  }

  Serial.print("Current Time : ");
  Serial.println(currentTime);

  Blynk.virtualWrite(V10, currentTime);

  if (wateringTime1 != "")
  {
    if (strcmp(currentTime, wateringTime1.c_str()) == 0 && !wateringDone)
    {
      wateringDone = true;

      Serial.println("=======================");
      Serial.println("Watering Time 1 Matched");
      Serial.println("=======================");
    }
  }

  if (wateringTime2 != "")
  {
    if (strcmp(currentTime, wateringTime1.c_str()) == 0 && !wateringDone)
    {
      wateringDone = true;

      Serial.println("=======================");
      Serial.println("Watering Time 1 Matched");
      Serial.println("=======================");
      
    }
  }

}


void loop()
{
  Blynk.run();
  timer.run();
}