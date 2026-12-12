#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "DROWSINESS ALERT"
#define BLYNK_AUTH_TOKEN "YOUR_NEW_BLYNK_TOKEN"

#ifdef ESP32
  #include <WiFi.h>
  #include <BlynkSimpleEsp32.h>
#else
  #include <ESP8266WiFi.h>
  #include <BlynkSimpleEsp8266.h>
#endif

#define BLYNK_PRINT Serial

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// These D-pin names are for many ESP8266 boards.
#define ir D5
#define buzzer D6

int sense;
int i = 0;
String status = "NORMAL";
int a = 0;

void setup()
{
  Serial.begin(9600);

  pinMode(ir, INPUT);
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);

  pinMode(D0, OUTPUT);
  digitalWrite(D0, LOW);

  Serial.println("CONNECTING TO...");

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("CONNECTING TO...");
  lcd.setCursor(0, 1);
  lcd.print(ssid);

  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }

  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print(" WIFI CONNECTED ");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());
  delay(1000);

  Blynk.config(auth);

  lcd.clear();
  lcd.print("   DROWSINESS   ");
  lcd.setCursor(0, 1);
  lcd.print("  ALERT SYSTEM  ");
  delay(2000);
}

void loop()
{
  Blynk.run();

  sense = digitalRead(ir);
  sense = 1 - sense;

  if (sense == 1)
  {
    i = i + 1;
    delay(500);
  }
  else
  {
    i = 0;
  }

  if (i >= 1 && i <= 2)
  {
    status = "ALERT";
    a = a + 1;
    digitalWrite(buzzer, HIGH);
    delay(300);
    digitalWrite(buzzer, LOW);
  }
  else if (i >= 3)
  {
    status = "ALERT";
    a = a + 1;
    digitalWrite(buzzer, HIGH);
    delay(300);
  }
  else
  {
    status = "NORMAL";
    a = 0;
    digitalWrite(buzzer, LOW);
  }

  if (a == 1)
  {
    Blynk.logEvent("sleep_alert");
  }

  lcd.clear();
  lcd.print(" HAPPY JOURNEY ");
  lcd.setCursor(0, 1);
  lcd.print("STATUS: ");
  lcd.print(status);

  digitalWrite(D0, LOW);
  delay(300);
  digitalWrite(D0, LOW);
  delay(200);
  digitalWrite(D0, LOW);
  delay(300);
  digitalWrite(D0, LOW);
  delay(200);
}
