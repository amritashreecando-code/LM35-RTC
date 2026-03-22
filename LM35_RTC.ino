#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266HTTPClient.h>
#include <DS3232RTC.h>      // https://github.com/JChristensen/DS3232RTC
#include <Timelib.h>
#include <Streaming.h>
#include <wire.h>
#include <LiquidCrystal_I2C.h>



int lcdColumns = 16;
int lcdRows = 2;

LiquidCrystal_I2C lcd(0x27, lcdColumns, lcdRows);  

DS3232RTC myRTC;

WiFiClient client;
HTTPClient http;

const char* SSID = "iman";
const char* password = "iman@12345";
String url = "http://api.thingspeak.com/update?api_key=";
String API = "176S4GYVJYBLD3P2";
String fieldno = "2";
int httpcode;
int stepvalue;

void ConnectToWiFi(void);
void digitalClockDisplay();
void printDigits(int);

void setup()
{
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  Wire.begin();
  myRTC.begin();
  setSyncProvider([](){return myRTC.get();}); // the function to get the time from the RTC
    if(timeStatus() != timeSet)
        Serial.println("Unable to sync with the RTC");
    else
        Serial.println("RTC has set the system time");
  ConnectToWiFi();
  
}
void loop()
{
  stepvalue = analogRead(A0);
    float voltage = stepvalue * (3.3 / 1023.0);
  float temperatureC = voltage * 100.0;
    // 2. Read Time
  int hr = hour();
  int min = minute();
  int sec = second();
  Serial.println("LM35 VALUE");
  Serial.println(stepvalue);
  SendGETrequest(stepvalue);
  digitalClockDisplay();
  delay(16000);
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperatureC, 1);
  lcd.print((char)223);  // Degree symbol
  lcd.print("C");
  //delay(1000);
  //lcd.clear();

  lcd.setCursor(0, 1);
  if (hr < 10) lcd.print("0");
  lcd.print(hr);
  lcd.print(":");
  if (min < 10) lcd.print("0");
  lcd.print(min);
  lcd.print(":");
  if (sec < 10) lcd.print("0");
  lcd.print(sec);
  

  //delay(1000);
  //lcd.clear();
}

void SendGETrequest(int data)
{
 
  url = url + API;
  url = url + "&field";
  url = url + fieldno;
  url = url + "=";
  url = url + data;
  http.begin(client,url);// attempts to start a communication with the server using the client and url
  Serial.println("waiting for server response");
  httpcode = http.GET();// the server sends a response usually 1 ,200 ,404 ,-1 as the http object connects with 
  // the server using the client (TCP/IP) object and the url using http.begin(client,url);
  if(httpcode>0)
  {
    Serial.println("connection successful");
    String payload = http.getString(); // getString() stores the entire body (whatever it is) into a String variable payload)
  }
  else
  {
    Serial.println("error in connecting");
  }
  http.end();  //ends the communication


}
void ConnectToWiFi()
{
  WiFi.begin(SSID,password);
  WiFi.mode(WIFI_STA);
  if(WiFi.status()!=WL_CONNECTED)
  {
    Serial.print(".");
  }
  Serial.println("IP address");
  Serial.println(WiFi.localIP());
  Serial.println("MAC address");
  Serial.println(WiFi.macAddress());
  
}
void digitalClockDisplay()
{
    // digital clock display of the time
    Serial.print(hour());
    printDigits(minute());
    printDigits(second());
    Serial.print(' ');
    Serial.print(day());
    Serial.print(' ');
    Serial.print(month());
    Serial.print(' ');
    Serial.print(year());
    Serial.println();
}
void printDigits(int digits)
{
    // utility function for digital clock display: prints preceding colon and leading 0
    Serial.print(':');
    if(digits < 10)
        Serial.print('0');
    Serial.print(digits);
}






