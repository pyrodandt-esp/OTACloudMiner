//#include <esp_adc_cal.h>
#include <WiFi.h>       // standard library
#include <ESPAsyncWebServer.h>  // standard library
#include <Preferences.h> //Save settings
#include "time.h" //for RTC
#include <AsyncTCP.h>
#include <HTTPClient.h>
#include <LittleFS.h>
#include "FS.h"
#include "CSV_Parser.h"
#include <ArduinoOTA.h>    // WiFi update
#include <HTTPUpdate.h>

#include <Arduino.h>  //added these three for email support
#include <WiFiClientSecure.h> //...and this one also for Github update and email

#define ENABLE_SMTP  // Allows SMTP class and data
#define ENABLE_DEBUG // Allows debugging
#define READYMAIL_DEBUG_PORT Serial
#define READYMAIL_TIME_SOURCE time(nullptr); // Or using WiFi.getTime() in WiFiNINA and WiFi101 firmwares.
#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465 // SSL or 587 for STARTTLS
#define AUTHOR_NAME "BCMiner Control"
#define AUTHOR_EMAIL "pyrodandt@gmail.com"
#define AUTHOR_PASSWORD "skneatrormqxibok" //Google app spectific password
#define RECIPIENT_EMAIL1 "pyrodandt@gmail.com"
#define RECIPIENT_EMAIL2 "sgarner@safarivet.com"
#define SSL_MODE true
#define AWAIT_MODE false
#define AUTHENTICATION true
#define NOTIFY "SUCCESS,FAILURE,DELAY" // Delivery Status Notification (if SMTP server supports this DSN extension)
#define PRIORITY "High"                // High, Normal, Low
#define PRIORITY_NUM "1"               // 1 = high, 3, 5 = low
#define EMBED_MESSAGE false            // To send the html or text content as attachment

#include <ReadyMail.h>
WiFiClientSecure ssl_client;
SMTPClient smtp(ssl_client);

#include "NewMinerHTML.h"   // .h file that stores your html page code

//larger 1.3" monochrome display bought second.
#include <Adafruit_SH110X.h>
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define i2c_Address 0x3c //initialize with the I2C addr 0x3C Typically eBay OLED's
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
//0.96" two color screen, below
//Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
//1.3" monochrome screen, below
Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#include "ADS1X15.h"  //ADC board
ADS1115 ADS(0x48);
const int16_t ADS_zero_amps = 13320; //value from 2.5v internal ref of Hall sensor

#define LOCAL_SSID "Thames"
#define LOCAL_PASS "Red55555"
//#define LOCAL_SSID "Bitcoin24"
//#define LOCAL_PASS "Palmtr6ee"

// Current firmware version (must match your GitHub Release tag format)
const String CURRENT_VERSION = "1.0.2";
// GitHub Repository Details
const String GITHUB_USER  = "pyrodandt-esp";
const String GITHUB_REPO  = "OTACloudMiner";
const String BIN_FILENAME = "AsyncW-Miner-Github.ino.bin"; // Exact name of the .bin attached to the release
// GitHub API endpoint for the latest published release
const String API_URL = "https://api.github.com/repos/" + GITHUB_USER + "/" + GITHUB_REPO + "/releases/latest";


// once  you are read to go live these settings are what you client will connect to
#define AP_SSID "BCminer"
#define AP_PASS ""  //open, no password

// start your defines for pins for sensors, outputs etc.
#define PIN_LED 33   // On board LED...can't use once WiFi is running
#define Miner1Pin 15     // board pin, Miner1 control
#define Miner2Pin 2     // board pin, Miner2control
#define Miner3Pin 4     // board pin, Miner3 control
#define BatteryModePin 25     // board pin 
#define PIN_NET_MODE 26       //input for Station or Access Point mode
//#define PIN_BATTERYVOLTS 34     //voltage measure 
//#define PIN_CurrentSense 35     //hall sensor 


int WebServerPort = 0; // 80 for Access Point or when Internet 81
int StationAP_Mode = 0;
int TotalPumpRunTime = 0;
int delayCount = 0;
int SizeOfLogFile = 0;
int BatteryLongAverage=0;
float BatteryVolts=0;
float PVamps1=0; //hall sensor
float WorkingBatteryVolts=0;
float VSensorFactor=2.400; //best value in early testing
float FakeBatteryVolts=0;  //for simulation
float Miner1Start = 52.80;  //These are starting values and will
float Miner2Start = 52.90;  //be overwritten by settings set by
float Miner3Start = 53.00;  //user even AFTER reboot or reprogramming!!!
float Miner3Stop = 51.68;   //same as above, just initial values
float Miner2Stop = 51.52;
float Miner1Stop = 51.36;

float BatterySlope = 0;
float x[10]={1, 2, 3, 4, 5, 6, 7, 8, 9, 10}; //variables for trend line math
float y[10]={0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int n = 10; // trend array size
int TrendSampleTime = 0;

bool Miner1Runs = 0;
bool Miner2Runs = 0;
bool Miner3Runs = 0;
bool BatterySimMode=0;
int16_t StartOffset[4]; //Solar offset in minutes
int16_t StopOffset[4]; //Solar offset in minutes

char LogFileName[16];
char LogDateTime[20];
char BootTime[64];
String Miner1LogString;
String Miner2LogString;
String Miner3LogString;
String EmailbodyText;
String EmailSubject;
bool FirstGetTimeFlag = true;
uint32_t Miner1Millis = 0;
uint32_t Miner2Millis = 0;
uint32_t Miner3Millis = 0;
uint32_t MinerOnOffTestMillis = 0;
uint32_t LastOneOnMills = 0;
uint32_t SensorUpdate = 0;
uint32_t TrendUpdate = 0;

//ACPower
  float voltageA = 0;
  float currentA = 0;
  float activePowerA = 0;
  float energyWh_A = 0;
  float currentB = 0;
  float activePowerB = 0;
  float energyWh_B = 0;
  float currentC = 0;
  float activePowerC = 0;
  float energyWh_C = 0;

// the XML array size needs to be bigger that your maximum expected size. 2048 is way too big for this example
char XML[2450];
char LOGTEXT[128]; //log test string to build
// just some buffer holder for char operations
char buf[96];

const char* ntpServer1 = "time.google.com";
const char* ntpServer2 = "amazon.pool.ntp.org";
const char* timezone   = "CST6CDT,M3.2.0,M11.1.0";

//pre-Async code
// const long  gmtOffset_sec = -21600;
// const int   daylightOffset_sec = 3600;
// const char* time_zone = "CST6CDT,M3.2.0/2:00:00,M11.1.0/2:00:00";  // TimeZone)

int currentMonth = 0; 
int currentDay = 0;   
char TodaySunrise[10];
char TodaySunset[10];

/// variable for the IP reported when you connect to your homes intranet (during debug mode)
IPAddress Actual_IP;
IPAddress ip;

// old // WebServer* server = NULL; //create web server pointer instance
AsyncWebServer* server = NULL; //create web server pointer instance
Preferences preferences;  //create preferences instance
String VoltSensorUpdate(AsyncWebServerRequest *request);
String SimBattery(AsyncWebServerRequest *request);

void setup() {
 digitalWrite(Miner1Pin, LOW);
 pinMode(Miner1Pin, OUTPUT);
 digitalWrite(Miner2Pin, LOW);
 pinMode(Miner2Pin, OUTPUT);
 digitalWrite(Miner3Pin, LOW);
 pinMode(Miner3Pin, OUTPUT);
 pinMode(BatteryModePin, INPUT_PULLUP); //see if Simulation mode is needed
 //pinMode(PIN_BATTERYVOLTS, INPUT);
 //pinMode(PIN_CurrentSense, INPUT);
 
 //  digitalWrite(PIN_LED, 0); //set in known state before enable output
 //  pinMode(PIN_LED, OUTPUT);
 pinMode(PIN_NET_MODE, INPUT_PULLUP);
 
  Wire.begin();
  ADS.begin();

  // preferences.begin("MinerValues", false);
  // preferences.clear(); 
  // preferences.end();
  //int16_t StartOffset[4]; //Solar offset in minutes
  //int16_t StopOffset[4]; //Solar offset in minutes


 preferences.begin("MinerValues", false);
 Miner1Start = preferences.getFloat("Miner1Start", Miner1Start);//set and create if not exist
 Miner2Start = preferences.getFloat("Miner2Start", Miner2Start);
 Miner3Start = preferences.getFloat("Miner3Start", Miner3Start);
 Miner1Stop = preferences.getFloat("Miner1Stop", Miner1Stop);
 Miner2Stop = preferences.getFloat("Miner2Stop", Miner2Stop);
 Miner3Stop = preferences.getFloat("Miner3Stop", Miner3Stop);

 StartOffset[1] = preferences.getShort("M1StartOffset", StartOffset[1]);
 StartOffset[2] = preferences.getShort("M2StartOffset", StartOffset[2]);
 StartOffset[3] = preferences.getShort("M3StartOffset", StartOffset[3]);
 StopOffset[1] = preferences.getShort("M1StopOffset", StopOffset[1]);
 StopOffset[2] = preferences.getShort("M2StopOffset", StopOffset[2]);
 StopOffset[3] = preferences.getShort("M3StopOffset", StopOffset[3]);
 
 VSensorFactor = preferences.getFloat("VSensorFactor", VSensorFactor);
 preferences.end();

 Serial.begin(115200);
 delay(2000);

 Serial.print("ADC read:current..");
 ADS.setGain(ADS1X15_GAIN_4096MV);
 Serial.println(ADS.readADC(1));  //hall current sensor
 Serial.print("ADC read 48v..");
 ADS.setGain(ADS1X15_GAIN_4096MV);
 Serial.println(ADS.readADC(0)); //48v battery


 if(!LittleFS.begin(true)){
     Serial.println("An Error has occurred while mounting LittleFS");
  } else {
     Serial.println("Mounting LittleFS was okay");
  }

 StationAP_Mode = digitalRead(PIN_NET_MODE);
  //StationAP_Mode = 0; //temp to force network 1 for Internet, 0 for AP

 if (StationAP_Mode==1){ //Join Internet router
   WebServerPort = 82;
   //WebServerPort = 8080;
 } else {
   WebServerPort = 80;
 }
  // Serial.println(WebServerPort);
  // old //server = new WebServer(WebServerPort); //create WebServer object using global pointer "server"
  server = new AsyncWebServer(80); //create WebServer object using global pointer "server"

  //Serial.println("Starting Display");
  //delay(20000);

  //1.3" display...start display
  display.begin(i2c_Address, true); // Address 0x3C default
  display.display();
  delay(1000);

  //Serial.println("Display started");
   //delay(20000);

 if (StationAP_Mode==1){ //Join Internet router
  // IPAddress local_IP(192, 168, 0, 200);
  // IPAddress gateway(192, 168, 0, 1);
  // IPAddress subnet(255, 255, 255, 0);
  // // // Configures static IP address
  // if (!WiFi.config(local_IP, gateway, subnet)) {
  //   Serial.println("STA Failed to configure");
  // }

  // set notification call-back function
  // do these 3 steps before starting WiFi
  // sntp_set_time_sync_notification_cb( timeavailable );
  // sntp_servermode_dhcp(1);    // (optional)
  // //  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer1, ntpServer2);
  // configTzTime(time_zone, ntpServer1, ntpServer2);

  Serial.print("Join network....");Serial.println(LOCAL_SSID);
  Serial.println(LOCAL_PASS);

  // Clear the buffer.
  display.clearDisplay();
  display.display();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0,0);
  display.println("Join ");
  display.println(LOCAL_SSID);
  display.display(); // actually display all of the above

  WiFi.mode(WIFI_STA);
  WiFi.begin(LOCAL_SSID, LOCAL_PASS);
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }

  // Initialize NTP with US Central Time POSIX rules
  configTzTime(timezone, ntpServer1, ntpServer2);
  struct tm timeinfo;  //initial setup of NPT time to wait 15sec to be in sync and record boot time
  if (isTimeValid(timeinfo, 15000)) {          // uses 15000 ms timeout as defined in prototype line before Setup
    Serial.println(&timeinfo, "Boot Time...%Y-%m-%d %H:%M:%S %Z");
    // Formats as: 11/24/2026 06:30:00 AM CST (12-hour format)
    strftime(BootTime, sizeof(BootTime), "%m/%d/%Y %I:%M:%S %p %Z", &timeinfo);
  }else{
    Serial.println("no return for time sync with NTP");
  }

  Serial.print("Read MAC address: "); Serial.println(WiFi.macAddress());
  Actual_IP = WiFi.localIP();
  display.clearDisplay();
  //  display.display();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0,12);
  display.print(WiFi.macAddress());
  display.display(); // actually display all of the above
  delay(5000);
  Serial.print("Read High..IP address: "); Serial.println(WiFi.localIP());
  Actual_IP = WiFi.localIP();
  display.clearDisplay();
  //  display.display();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0,12);
  display.print(Actual_IP);
  display.print(":");
  display.print(WebServerPort);
  display.display(); // actually display all of the above
 } else {  //Access Point mode

  //definitions of your desired intranet created by the ESP32
  IPAddress PageIP(10, 10, 10, 1);
  IPAddress gateway(10, 10, 10, 1);
  IPAddress subnet(255, 255, 255, 0);
  // IPAddress ip;
  WiFi.softAP(AP_SSID, AP_PASS);
  delay(2000);
  WiFi.softAPConfig(PageIP, gateway, subnet);
  delay(100);
  Actual_IP = WiFi.softAPIP();
  Serial.print("Read Low..IP address: "); Serial.println(Actual_IP);
    // Clear the buffer.
  display.clearDisplay();
  display.display();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0,0);
  display.println("Join AP ");
  display.println(AP_SSID);
  display.display(); // actually display all of the above
  delay(2500);
  display.clearDisplay();
  //  display.display();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0,12);
  display.println(Actual_IP);
  display.display(); // actually display all of the above
 }
  printWifiStatus(); //regardless of network mode
  printLocalTime();

  for (int i = 0; i < 10; i++) {
    BatteryLongAverage = BatteryLongAverage + ReadVbattery();
  }
  BatteryLongAverage = BatteryLongAverage/10;

  ArduinoOTA.setHostname("miner-board2");
  ArduinoOTA.begin();

  server->on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/html", PAGE_MAIN);
  });
  server->on("/time", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", getTime().c_str());
  });
  server->on("/boottime", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", BootTime);
  });
  server->on("/solarinfo", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", findTodaySolarInfo());
  });
  server->on("/xml", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/xml", SendXML());
  });
   server->on("/BUTTON_ViewLog", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", ProcessViewLog());
  });
   server->on("/BUTTON_ViewPrev", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", ProcessPrevLog());
  });
   server->on("/LOAD_PARMS", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", LoadParms());
  });
   server->on("/SAVE_PARMS", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", SaveParms());
  });
   server->on("/UPDATE_SensorTweak", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", VoltSensorUpdate(request));
  });
   server->on("/UPDATE_SimBAT", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", SimBattery(request));
  });
   server->on("/UPDATE_StartSol", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fStartSol(request));
  });
   server->on("/UPDATE_StopSol", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fStopSol(request));
  });
   server->on("/TOGGLE_M1", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", ToggleM1());
  });
   server->on("/TOGGLE_M2", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", ToggleM2());
  });
   server->on("/TOGGLE_M3", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", ToggleM3());
  });
   server->on("/UPDATE_M1Start", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fM1Start(request));
  });
   server->on("/UPDATE_M1Stop", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fM1Stop(request));
  });
   server->on("/UPDATE_M2Start", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fM2Start(request));
  });
   server->on("/UPDATE_M2Stop", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fM2Stop(request));
  });
   server->on("/UPDATE_M3Start", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fM3Start(request));
  });
   server->on("/UPDATE_M3Stop", HTTP_PUT, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", fM3Stop(request));
  });
 
  checkForGitHubUpdate();
     // finally begin the server
  server->begin();
  buildLogFileName();  //set LogFileName, the name of the log file. In this case hard coded in function
  //deleteFile(LittleFS, LogFileName);
  //put in a loop waiting for time to be set/exist
} //end of Setup

void loop() {
 ArduinoOTA.handle();  //checks for OTA flag.  Put this in any loop that the program "waits" in

 if ((millis() - SensorUpdate) >= 3000) {
    SensorUpdate = millis();
    //poling AC Power service
    HTTPClient http;
      http.begin("http://192.168.0.157/power");
      int httpCode = http.GET();
      if (httpCode == 200) {
        String payload = http.getString();
        //  Serial.print("Return ");
        //  Serial.println(payload);   
        // Parse the String into the 4 floats (x3) using their memory addresses (&)
        int parsedCount = sscanf(payload.c_str(), "%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f",
                                   &voltageA, &currentA, &activePowerA, &energyWh_A,
                                   &voltageA, &currentB, &activePowerB, &energyWh_B,
                                   &voltageA, &currentC, &activePowerC, &energyWh_C);
        // Verify that all 12 floats were successfully extracted
        if (parsedCount == 12) {
          //Serial.print(".");
          // Serial.println("Parsed successfully:");
          // Serial.print("voltageA: "); Serial.println(voltageA, 2);
          // Serial.print("currentA: "); Serial.println(currentA, 2);
          // Serial.print("activePowerA: "); Serial.println(activePowerA, 2);
          // Serial.print("energyWh_A: "); Serial.println(energyWh_A, 2);
        } else {
          Serial.printf("Parsing failed! Only matched %d of 4 values.\n", parsedCount);
        }
      } else {
        Serial.println("No return from Power server");
      }
      http.end(); //.end in either case

    int PVamps1Average =  0;
    for (int i = 0; i < 5; i++) { //read 10 times and average
       PVamps1Average = PVamps1Average + ReadIpv();
    }
    PVamps1Average = PVamps1Average / 5.0;
    //Serial.println(PVamps1Average);
    if (PVamps1==0){
      PVamps1=ReadIpv();
    } //preload something so that average doesn't start at zero
    PVamps1 = ((PVamps1 * 1) + PVamps1Average)/2; //this makes the screen value move slowly, no jumping around
  
    int BatteryAverage =  0;
    for (int i = 0; i < 10; i++) {
      BatteryAverage = BatteryAverage + ReadVbattery();
    }
    BatteryAverage = BatteryAverage / 10.0;
    BatteryLongAverage = ((BatteryLongAverage * 9) + BatteryAverage)/10; 
    BatteryVolts = (float)BatteryLongAverage / 1000.0 * VSensorFactor; //scale tweaked value
    //BatteryVolts = (float)BatteryLongAverage / 1000.0 * ((180.0+16.5)/10.0); //(180k+10k)/10k
    //if (digitalRead(BatteryModePin)){  //pin is pulled high until shorted to ground
      if (1==2){  //for testing, forced to simulation...pin is pulled high until shorted to ground
      WorkingBatteryVolts = BatteryVolts;  //if not shorted to ground, then use battery volts
      TrendSampleTime = 60000; //120000=120seconds, 2 minutes  30000=30 sec
    }else{
      WorkingBatteryVolts = FakeBatteryVolts;  //if shorted to ground (zero/false) then use simulated volts
      TrendSampleTime = 6000; //6seconds
     // Serial.println("fake battery mode");
    }

    if ((millis() - TrendUpdate) >= TrendSampleTime) { //take a moment to calculate voltage trend
      TrendUpdate = millis();
      if (y[0] == 0){ //populate array with current battery voltage
        for (int i = 0; i < n; i++) {
          y[i] = WorkingBatteryVolts; 
        }   
      }
      for (int i = 0; i < n; i++) {
        y[i] = y[i + 1]; 
      }
      y[n-1] = WorkingBatteryVolts;
      float m, c;
      calculateLinearRegression(x, y, n, BatterySlope, c);
      //x and y data arrays, c is Intersect, n is element count
    }

    if  ((millis() - MinerOnOffTestMillis) >= 10000){
        MinerOnOffTestMillis = millis();
        //Serial.println("Tick..Tick...10 seconds");

        //previously determined battery mode, now check each miner run settings and run/stop
        //Miner 1
        if (WorkingBatteryVolts > Miner1Start && !Miner1Runs && (OffsetMinuteOfDay(TodaySunrise, StartOffset[1]))){
          Miner1Runs = 1; //set flag
          digitalWrite(Miner1Pin, HIGH); // turn on relay
          Miner1Millis = millis(); //capture timebase for run duration
          LastOneOnMills = millis(); //record when last one started
          Miner1LogString = "Miner1&nbsp;&nbsp;" + getDateTime() + ",&nbsp;&nbsp;&nbsp;" + String(BatterySlope);  //capture data for start
          EmailbodyText = Miner1LogString + ",&nbsp;&nbsp;&nbsp;" + WorkingBatteryVolts + " volts";  //capture data for start
          EmailSubject = "Starting Miner1";
          SendEmail();
             
        }
        //if (WorkingBatteryVolts + BatterySlope < Miner1Stop){
        if (WorkingBatteryVolts < Miner1Stop || (OffsetMinuteOfDay(TodaySunset, StopOffset[1]))){
          if (Miner1Runs == 1){ //is running now log and stop
            int MinerDuration = DurationMinutes(Miner1Millis);
            Miner1LogString = Miner1LogString + ",&nbsp;&nbsp;&nbsp;" + getTime();
            Miner1LogString = Miner1LogString + ",&nbsp;&nbsp;&nbsp;" + String(BatterySlope) + ",&nbsp;&nbsp;&nbsp;" + MinerDuration;
            appendFile(LittleFS, LogFileName, Miner1LogString.c_str());
            EmailbodyText = Miner1LogString + "\r\n" + WorkingBatteryVolts + " volts";  //capture data for start
            EmailSubject = "Stopping Miner1";
            SendEmail();
            Miner1LogString = "";
       
          }
          Miner1Runs = 0; //clears flag
          digitalWrite(Miner1Pin, LOW); // turn off relay
        }

        //Miner2
        if (WorkingBatteryVolts > Miner2Start && !Miner2Runs && (millis()-LastOneOnMills > 360000) && (OffsetMinuteOfDay(TodaySunrise, StartOffset[2])) ){ //360000 wait 6 minutes before anothor "ON"
          Miner2Runs = 1; //set flag
          digitalWrite(Miner2Pin, HIGH); // turn on relay
          Miner2Millis = millis(); //capture timebase for run duration
          LastOneOnMills = millis(); //record when last one started
          Miner2LogString = "Miner2&nbsp;&nbsp;" + getDateTime() + ",&nbsp;&nbsp;&nbsp;" + String(BatterySlope);  //capture data for start
          EmailbodyText = Miner2LogString + ",&nbsp;&nbsp;&nbsp;" + WorkingBatteryVolts + " volts";  //capture data for start
          EmailSubject = "Starting Miner2";
          SendEmail();
         
        }
        //Miner2 off
        if (WorkingBatteryVolts < Miner2Stop || (OffsetMinuteOfDay(TodaySunset, StopOffset[2]))){
          if (Miner2Runs == 1){ //is running now log and stop
            int MinerDuration = DurationMinutes(Miner2Millis);
            Miner2LogString = Miner2LogString + "&nbsp;&nbsp;&nbsp;" + getTime();
            Miner2LogString = Miner2LogString + ",&nbsp;&nbsp;&nbsp;" + String(BatterySlope) + ",&nbsp;&nbsp;&nbsp;" + MinerDuration;
            appendFile(LittleFS, LogFileName, Miner2LogString.c_str());
            EmailbodyText = Miner2LogString + "\r\n" + WorkingBatteryVolts + " volts";  //capture data for start
            EmailSubject = "Stopping Miner2";
            SendEmail();
            Miner2LogString = "";
          }
          Miner2Runs = 0; //clears flag
          digitalWrite(Miner2Pin, LOW); // turn off relay
        }

        //Miner3
        //if (WorkingBatteryVolts > Miner3Start && !Miner3Runs  && (millis()-LastOneOnMills > 360000)){ //360000 wait 6 minutes before anothor "ON"){
         if (WorkingBatteryVolts > Miner3Start && !Miner3Runs && (millis()-LastOneOnMills > 360000) && (OffsetMinuteOfDay(TodaySunrise, StartOffset[3])) ){ //360000 wait 6 minutes before anothor "ON"
          Miner3Runs = 1; //set flag
          digitalWrite(Miner3Pin, HIGH); // turn on relay
          Miner3Millis = millis(); //capture timebase for run duration
          LastOneOnMills = millis(); //record when last one started
          Miner3LogString = "Miner3&nbsp;&nbsp;" + getDateTime() + ",&nbsp;&nbsp;&nbsp;" + String(BatterySlope);  //capture data for start
          EmailbodyText = Miner3LogString + ",&nbsp;&nbsp;&nbsp;" + WorkingBatteryVolts + " volts";  //capture data for start
          EmailSubject = "Starting Miner3";
          SendEmail();
        }
        //Miner3 off
        if (WorkingBatteryVolts < Miner3Stop || (OffsetMinuteOfDay(TodaySunset, StopOffset[3]))){

          if (Miner3Runs == 1){ //is running now log and stop
            int MinerDuration = DurationMinutes(Miner3Millis);
            Miner3LogString = Miner3LogString + "&nbsp;&nbsp;&nbsp;" + getTime();
            Miner3LogString = Miner3LogString + ",&nbsp;&nbsp;&nbsp;" + String(BatterySlope) + ",&nbsp;&nbsp;&nbsp;" + MinerDuration;
            appendFile(LittleFS, LogFileName, Miner3LogString.c_str());
            EmailbodyText = Miner3LogString + "\r\n" + WorkingBatteryVolts + " volts";  //capture data for start
            EmailSubject = "Stopping Miner3";
            SendEmail();
            Miner3LogString = "";
          }
          Miner3Runs = 0; //clears flag
          digitalWrite(Miner3Pin, LOW); // turn off relay
        }
    }    
  }

  //delay(500);
}  ////////////////////// end main loop

void calculateLinearRegression(float* x, float* y, int n, float &slope, float &intercept) {
    float sum_x = 0, sum_y = 0, sum_xy = 0, sum_xx = 0;
    for (int i = 0; i < n; i++) {
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i] * y[i];
        sum_xx += x[i] * x[i];
    }
    // m = slope, c = intercept
    slope = (n * sum_xy - sum_x * sum_y) / (n * sum_xx - sum_x * sum_x);
    intercept = (sum_y - slope * sum_x) / n;
}

bool OffsetMinuteOfDay(char SolarTime[],int16_t MinuteOfDayOffset){
   //input Sunrise/Sunset and offset minutes, sum them to minute of the day

  char buffer[20];
  buffer[0]=0;
  //Serial.println(SolarTime);
  strcpy(buffer,SolarTime);
  strcat(buffer, "\n");
  CSV_Parser cpSunriseset(buffer, /*format*/ "ccc", false,':');
  //cpSunrise.print();
  int8_t *SunHours = (int8_t*)cpSunriseset[0];
  int8_t *SunMinutes = (int8_t*)cpSunriseset[1];
  int8_t *SunSeconds = (int8_t*)cpSunriseset[2];
  int MinuteOfDay = 0; 
  int ActionMinuteOfDay = (60*SunHours[0]) + SunMinutes[0] + MinuteOfDayOffset;
  //  Serial.println(ActionMinuteOfDay); 
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    MinuteOfDay = (timeinfo.tm_hour * 60) + timeinfo.tm_min; 
    //Serial.println(MinuteOfDay);      
  }else{
    Serial.println("Minute of Day missing from Offset calc");  
    return false;    
  }
  if (MinuteOfDay > ActionMinuteOfDay){
    return true;
  }else{
    return false;
  }
}

// void timeMath (int8_t &SunHours, int8_t &SunMinutes, int8_t SolarOffset){
//     int AllMinutes = (60*SunHours) + SunMinutes;
//     AllMinutes = AllMinutes + SolarOffset;
//     SunHours = AllMinutes/60;
//     SunMinutes = AllMinutes%60;
// }

int DurationMinutes(unsigned long startTime){
  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - startTime;
  int RunMinutes = elapsed/60000UL; 
  return RunMinutes;
}

String DurationMinSec(unsigned long startTime){ //DurationMinSec(MinerXMillis);
  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - startTime;
  int RunTimeSeconds = elapsed/1000;
  int RunTimeMinutes = RunTimeSeconds/60;
  int RunTimeHours = RunTimeMinutes/60;
  RunTimeSeconds = RunTimeSeconds%60;    //modulus divide
  RunTimeMinutes = RunTimeMinutes%60;    //modulus divide
  char timeBuffer[10]; 
  snprintf(timeBuffer, sizeof(timeBuffer), "%02u:%02u:%02u", RunTimeHours, RunTimeMinutes, RunTimeSeconds);
  return String(timeBuffer);
}

bool isTimeValid(struct tm& timeinfo, uint32_t timeoutMs) {  //function def after prototype at top.  called in Setup 
  if (!getLocalTime(&timeinfo, timeoutMs)) {
    return false;
  }
  return (timeinfo.tm_year + 1900) >= 2020;
}


String ProcessViewLog() {
  char buffer[160];
  //Serial.println("View Log button was pressed");
  strcpy(XML, "<p style=\"font-size:30px\">");
  strcat(XML, "Miner log:  Start, BatterySlope, Stop, BatterySlope, Duration(minutes)<br>");

  Serial.println(sizeOfFile(LittleFS, "/minerlog.txt"));

  File file = LittleFS.open("/minerlog.txt");
  while (file.available()) {
    int l = file.readBytesUntil('\n', buffer, sizeof(buffer));
    buffer[l] = 0;
    strcat(XML, buffer);
    strcat(XML, "<br>");
  }
  file.close();
  strcat(XML, "</p>");
  //server->send(200, "text/plain", XML);  //Send web page, old
  return String(XML);
}

String ProcessPrevLog() {
  char buffer[160];
  //Serial.println("View Log button was pressed");
  strcpy(XML, "<p style=\"font-size:30px\">");
  strcat(XML, "Previous Miner log:  Start, BatterySlope, Stop, BatterySlope, Duration(minutes)<br>");

  File file = LittleFS.open("/prevlog.txt");
  while (file.available()) {
    int l = file.readBytesUntil('\n', buffer, sizeof(buffer));
    buffer[l] = 0;
    strcat(XML, buffer);
    strcat(XML, "<br>");
  }
  file.close();
  strcat(XML, "</p>");
  //server->send(200, "text/plain", XML);  //Send web page, old
  return String(XML);
}

String LoadParms() {
  sprintf(buf, "%2.3f", VSensorFactor);
  //server->send(200, "text/plain", buf); //Send web page data
  return String(buf);
}
String SaveParms() {
  preferences.begin("MinerValues", false);
  preferences.putFloat("Miner1Start", Miner1Start);
  preferences.putFloat("Miner2Start", Miner2Start);
  preferences.putFloat("Miner3Start", Miner3Start);
  preferences.putFloat("Miner1Stop", Miner1Stop);
  preferences.putFloat("Miner2Stop", Miner2Stop);
  preferences.putFloat("Miner3Stop", Miner3Stop);
  preferences.putShort("M1StartOffset", StartOffset[1]);
  preferences.putShort("M2StartOffset", StartOffset[2]);
  preferences.putShort("M3StartOffset", StartOffset[3]);
  preferences.putShort("M1StopOffset", StopOffset[1]);
  preferences.putShort("M2StopOffset", StopOffset[2]);
  preferences.putShort("M3StopOffset", StopOffset[3]);
    
  preferences.putFloat("VSensorFactor", VSensorFactor);
  preferences.end();
  //server->send(200, "text/plain", ""); //Send web page data
  return String("");
}

String VoltSensorUpdate(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    VSensorFactor = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}

String SimBattery(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    FakeBatteryVolts = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}

String fStartSol(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    String tempString = request->getParam("VALUE")->value();
    int firstComma  = tempString.indexOf(',');
    String MinerNum = tempString.substring(0, firstComma);
    String SolOffset  = tempString.substring(firstComma + 1);
    int TempMN = MinerNum.toInt();
    StartOffset[TempMN] = SolOffset.toInt();
  }
  return String("");
}

String fStopSol(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    String tempString = request->getParam("VALUE")->value();
    int firstComma  = tempString.indexOf(',');
    String MinerNum = tempString.substring(0, firstComma);
    String SolOffset  = tempString.substring(firstComma + 1);
    int TempMN = MinerNum.toInt();
    StopOffset[TempMN] = SolOffset.toInt();
  }
  return String("");
}

String fM1Start(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    Miner1Start = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}
String fM1Stop(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    Miner1Stop = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}
String fM2Start(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    Miner2Start = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}
String fM2Stop(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    Miner2Stop = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}
String fM3Start(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    Miner3Start = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}
String fM3Stop(AsyncWebServerRequest *request) {
  if (request->hasParam("VALUE")) {
    Miner3Stop = request->getParam("VALUE")->value().toFloat();
  }
  return String("");
}

String ToggleM1(){
  if (Miner1Runs == 1){
      Miner1Runs = 0; //clears flag
      digitalWrite(Miner1Pin, LOW); // turn off relay
  }else{
    Miner1Runs = 1; //set flag
    digitalWrite(Miner1Pin, HIGH); // turn off relay
  }
  return String("");
}
String ToggleM2(){
  if (Miner2Runs == 1){
      Miner2Runs = 0; //clears flag
      digitalWrite(Miner2Pin, LOW); // turn off relay
  }else{
    Miner2Runs = 1; //set flag
    digitalWrite(Miner2Pin, HIGH); // turn off relay
  }
  return String("");
}
String ToggleM3(){
  if (Miner3Runs == 1){
      Miner3Runs = 0; //clears flag
      digitalWrite(Miner3Pin, LOW); // turn off relay
  }else{
    Miner3Runs = 1; //set flag
    digitalWrite(Miner3Pin, HIGH); // turn off relay
  }
  return String("");
}



// // code to send the main web page
// // PAGE_MAIN is a large char defined in SuperMon.h
// void SendWebsite() {

//   Serial.println("sending web page");
//   // you may have to play with this value, big pages need more porcessing time, and hence
//   // a longer timeout that 200 ms
//   server->send(200, "text/html", PAGE_MAIN);
// }

// code to send the main web page
// I avoid string data types at all cost hence all the char mainipulation code
String SendXML() {
  strcpy(XML, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<Data>\n");

  sprintf(buf, "<Main9>%2.2f,%d,%2.2f,%d,%2.2f,%d,%2.2f,%d,%2.2f,%d,%2.2f,%d,",
        Miner1Start,StartOffset[1],Miner1Stop,StopOffset[1],
        Miner2Start,StartOffset[2],Miner2Stop,StopOffset[2],
        Miner3Start,StartOffset[3],Miner3Stop,StopOffset[3]);
  strcat(XML, buf);

  if (Miner1Runs){
    sprintf(buf, "%s,", DurationMinSec(Miner1Millis).c_str());
    strcat(XML, buf);
  }else{
    sprintf(buf, "%s,", "00:00:00");
    strcat(XML, buf);
  }
  if (Miner2Runs){
    sprintf(buf, "%s,", DurationMinSec(Miner2Millis).c_str());
    strcat(XML, buf);
  }else{
    sprintf(buf, "%s,", "00:00:00");
    strcat(XML, buf);
  }
  if (Miner3Runs){
    sprintf(buf, "%s", DurationMinSec(Miner3Millis).c_str());
    strcat(XML, buf);
  }else{
    sprintf(buf, "%s", "00:00:00");
    strcat(XML, buf);
  }
  sprintf(buf, "</Main9>\n");
  strcat(XML, buf);

  sprintf(buf, "<ACP6>%2.2f,%2.2f,%2.2f,%2.2f,%2.2f,%2.2f",
        currentA,currentB,currentC,activePowerA,activePowerB,activePowerC); //change to Miner1, Miner2, Miner3 AC load when 3 CTs exist
  strcat(XML, buf);
  sprintf(buf, "</ACP6>\n");
  strcat(XML, buf);


  if (Miner1Runs){
    sprintf(buf, "<M1R>%s</M1R>\n", "true");
  }else{sprintf(buf, "<M1R>%s</M1R>\n", "false");
  }
  strcat(XML, buf);
  //Serial.println(buf);

  if (Miner2Runs){
    sprintf(buf, "<M2R>%s</M2R>\n", "true");
  }else{sprintf(buf, "<M2R>%s</M2R>\n", "false");
  }
  strcat(XML, buf);
  if (Miner3Runs){
    sprintf(buf, "<M3R>%s</M3R>\n", "true");
  }else{sprintf(buf, "<M3R>%s</M3R>\n", "false");
  }
  strcat(XML, buf);

  sprintf(buf, "<BVS>%2.2f</BVS>\n", BatteryVolts);
  strcat(XML, buf);
  //if (digitalRead(BatteryModePin)){
  if (1==2){
    sprintf(buf, "<Bmode>%s</Bmode>\n", "true");
  }else{sprintf(buf, "<Bmode>%s</Bmode>\n", "false");
  }
  strcat(XML, buf);

  sprintf(buf, "<Bslope>%2.3f</Bslope>\n", BatterySlope);
  strcat(XML, buf);

  sprintf(buf, "<PVi1>%2.2f</PVi1>\n", PVamps1);
  strcat(XML, buf);

  sprintf(buf, "<SR>%s</SR>\n", TodaySunrise);
  strcat(XML, buf);

  sprintf(buf, "<SS>%s</SS>\n", TodaySunset);
  strcat(XML, buf);

  sprintf(buf, "<GitVer>%s</GitVer>\n", CURRENT_VERSION);
  strcat(XML, buf);

  strcat(XML, "</Data>\n");
  //Serial.println(XML);

  // you may have to play with this value, big pages need more porcessing time, and hence
  // a longer timeout that 200 ms
  //  server->send_P(200, "text/xml", XML);
  return String(XML);

}

float ReadIpv(){
  ADS.setGain(ADS1X15_GAIN_4096MV);
  int16_t ADScount_1 = ADS.readADC(1);
  float voltFactor = ADS.toVoltage(ADS1X15_GAIN_4096MV);  //  voltage factor
  float PV1volts = ADScount_1 * voltFactor;
  float PV1amps = ((2.5 - PV1volts) / 0.625) * 50;  //0.625 Hall constant and 50amp Hall rating
 

  // Serial.print(ADScount_1);
  // Serial.print("  ");
  // Serial.print(PV1volts);
  // Serial.print("  ");
  // Serial.println(PV1amps);
  return PV1amps;
}

float ReadIpvOriginal(){
  ADS.setGain(ADS1X15_GAIN_1024MV);
  float PVamps = ADS.readADC(1);
  // Serial.print(PVamps);
  // Serial.print(",");
  PVamps = PVamps-232; //adjust zero
  if (PVamps<5){PVamps=0;} //zero offset floats around a bit...avoid negtive values
  if (PVamps<2000){PVamps=PVamps/315;}
  else if (PVamps<8000){PVamps=PVamps/340;}
  else{PVamps = PVamps/370;} //Hall Sensor to voltage scale factor
  return PVamps;
}

int ReadVbattery(){
  ADS.setGain(ADS1X15_GAIN_4096MV);
  int ADCBatteryVolts = ADS.readADC(0); //48v battery
  return ADCBatteryVolts;
}

void SendEmail(){
return;
    ssl_client.setInsecure();
    //Serial.println("ReadyMail, version " + String(READYMAIL_VERSION));
    // In case ESP8266 crashes, please see https://bit.ly/48r4wSe

    smtp.connect(SMTP_HOST, SMTP_PORT, smtpCb, SSL_MODE);
    if (!smtp.isConnected())
        return;

    if (AUTHENTICATION)
    {
        smtp.authenticate(AUTHOR_EMAIL, AUTHOR_PASSWORD, readymail_auth_password);
        if (!smtp.isAuthenticated())
            return;
    }

    SMTPMessage msg;
    msg.headers.add(rfc822_subject, EmailSubject);
    msg.headers.add(rfc822_from,  String(AUTHOR_NAME) + " <" + String(AUTHOR_EMAIL) + ">");
    msg.headers.add(rfc822_to, "User <" + String(RECIPIENT_EMAIL1) + ">");
    msg.headers.add(rfc822_to," User <" + String(RECIPIENT_EMAIL2) + ">");
    //msg.headers.addCustom("Importance", PRIORITY);
    //msg.headers.addCustom("X-MSMail-Priority", PRIORITY);
    //msg.headers.addCustom("X-Priority", PRIORITY_NUM);

    //bodyText += "Freezer Temp measurement\r\n";
     // Set the content, content transfer encoding or charset
    msg.text.body(EmailbodyText);

    // content transfer encoding freezer. \r\n";
    // Set the content, content t e.g. 7bit, base64, quoted-printable
    // 7bit is default for ascii text and quoted-printable is default set for non-ascii text.
    // msg.text.transferEncoding("base64");

    EmailbodyText.replace("\r\n", "<br>\r\n");
    msg.html.body("<html><body><div style=\"color:#cc0066;\">" + EmailbodyText + "</div></body></html>");

    // msg.html.transferEncoding("base64");

    // With embedFile function, the html message will send as attachment.
    if (EMBED_MESSAGE)
        msg.html.embedFile(true, "msg.html", embed_message_type_attachment);

    // Set message timestamp (change this with current time)
    // See https://bit.ly/4nEuBlk
    //msg.timestamp = 1746013620;

    configTime(0, 0, "pool.ntp.org");
  
    while (time(nullptr) < 100000) delay(100);
    msg.timestamp = time(nullptr);

    smtp.send(msg, NOTIFY);
    smtp.logout();
    smtp.stop();
    ssl_client.stop();

}

String findTodaySolarInfo(){
    char buffer[64];
    char AlarmsString[256];
   
    buffer[0]=0;
    AlarmsString[0]=0;
    Serial.println("Reading sunrise file");
    File file = LittleFS.open("/sunlctx.csv");
      while (file.available()) {
        int l = file.readBytesUntil('\n', buffer, sizeof(buffer));
        buffer[l] = 0;
        //Serial.println(buffer);

        CSV_Parser cpSolar(buffer, /*format*/ "ccss", false);
        //cpSolar.print();
        int8_t *SolarMonthOfYear = (int8_t*)cpSolar[0];
        int8_t *SolarDayOfMonth = (int8_t*)cpSolar[1];
        char **SolarSunrise = (char**)cpSolar[2];
        char **SolarSunset = (char**)cpSolar[3];
        if ((SolarDayOfMonth[0] == currentDay) && (SolarMonthOfYear[0] == currentMonth)){
           strcpy(TodaySunrise, SolarSunrise[0]);
           strcpy(TodaySunset, SolarSunset[0]);
           Serial.println(buffer);
           return buffer;
          // break;
        }
  
      }
    file.close(); 
}

// I think I got this code from the wifi example
void printWifiStatus() {

  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your WiFi shield's IP address:
  ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(Actual_IP);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");
  Serial.print("MAC address is, "); Serial.println(WiFi.macAddress());
    // print where to go in a browser:
  Serial.print("Open http://");
  Serial.print(Actual_IP);
  Serial.print(":");
  Serial.println(WebServerPort);
}

String getDateTime(){
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)){
    Serial.println("No time available (yet)");
    return "No time available (yet)";
  }
  strftime(buf, sizeof(buf), "%x-%X", &timeinfo);
  String DateTimeString = String(buf);
  return DateTimeString;
}

String getTime(){
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)){
    Serial.println("No time available (yet)");
    return "No time available (yet)";
  }
  strftime(buf, sizeof(buf), "%H:%M:%S", &timeinfo);
  String TimeString = String(buf);
  return TimeString;
}

void printLocalTime(){
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)){
    Serial.println("No time available (yet)");
    return;
  }

  currentMonth = timeinfo.tm_mon + 1; 
  currentDay = timeinfo.tm_mday; 
  Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
  findTodaySolarInfo();

}

// Callback function (get's called when time adjusts via NTP)
void timeavailable(struct timeval *t){
  Serial.println("Got time adjustment from NTP!");
  printLocalTime();
}

void buildLogFileName(){
  // dt = myClock.getDateTime();
  // Serial.print("Year from buildLogFileName: "); Serial.println(myClock.dateFormat("y-m", dt));

  // sprintf(LogFileName,"/%s_log.txt",(myClock.dateFormat("y-m", dt)));
  //LogFileName = "/voltagelog.txt";
  strcpy(LogFileName, "/minerlog.txt");
  Serial.println(LogFileName);
}

bool myFileExists(fs::FS &fs, const char * pathFile){
  File file = LittleFS.open(pathFile, FILE_WRITE);
  
  if (!file) {
      Serial.println("There was an error opening the file for writing");
      return false;
  }
  file.close();
  return true;


}

void listDir(fs::FS &fs, const char * dirname, uint8_t levels){
    Serial.printf("Listing directory: %s\r\n", dirname);

    File root = fs.open(dirname);
    if(!root){
        Serial.println("- failed to open directory");
        return;
    }
    if(!root.isDirectory()){
        Serial.println(" - not a directory");
        return;
    }

    File file = root.openNextFile();
    while(file){
        if(file.isDirectory()){
            Serial.print("  DIR : ");
            Serial.println(file.name());
            if(levels){
                listDir(fs, file.path(), levels -1);
            }
        } else {
            Serial.print("  FILE: ");
            Serial.print(file.name());
            Serial.print("\tSIZE: ");
            Serial.println(file.size());
        }
        file = root.openNextFile();
    }
}

void readFile(fs::FS &fs, const char * path){
    Serial.printf("Reading file: %s\r\n", path);

    File file = fs.open(path);
    if(!file || file.isDirectory()){
        Serial.println("- failed to open file for reading");
        return;
    }

    Serial.println("- read from file:");
    while(file.available()){
        Serial.write(file.read());
    }
    file.close();
}

void writeFile(fs::FS &fs, const char * path, const char * message){
    Serial.printf("Writing file: %s\r\n", path);

    File file = fs.open(path, FILE_WRITE);
    if(!file){
        Serial.println("- failed to open file for writing");
        return;
    }
    if(file.print(message)){
        Serial.println("- file written");
    } else {
        Serial.println("- write failed");
    }
    file.close();
}

void appendFile(fs::FS &fs, const char * path, const char * message){
    Serial.printf("Appending to file: %s\r\n", path);
  
    int SizeOfLogFile = sizeOfFile(LittleFS, path);  //get size of file
    Serial.print("Log file size is ");
    Serial.println(SizeOfLogFile);
    if (SizeOfLogFile > 1720) {
      replacePrevFile(path);
    }
    strcpy(buf, message);
    strcat(buf, "\r\n"); //add CR and LF to text 
    File file = fs.open(path, FILE_APPEND);
    if(!file){
        Serial.println("- failed to open file for appending");
        return;
    }
    if(file.print(buf)){
        Serial.println("- message appended");
    } else {
        Serial.println("- append failed");
    }
    file.close();
}

void renameFile(fs::FS &fs, const char * path1, const char * path2){
    Serial.printf("Renaming file %s to %s\r\n", path1, path2);
    if (fs.rename(path1, path2)) {
        Serial.println("- file renamed");
    } else {
        Serial.println("- rename failed");
    }
}

void deleteFile(fs::FS &fs, const char * path){
    Serial.printf("Deleting file: %s\r\n", path);
    if(fs.remove(path)){
        Serial.println("- file deleted");
    } else {
        Serial.println("- delete failed");
    }
}

int sizeOfFile(fs::FS &fs, const char *path) {
  int fileSize = 0;
  Serial.printf("Opening file: %s\r\n", path);

  File file = fs.open(path);
  if (!file || file.isDirectory()) {
    Serial.println("- failed to open file for reading");
    return fileSize;
  }
  fileSize = file.size();
  file.close();
  return fileSize;
}

void replacePrevFile(const char * path) {
  deleteFile(LittleFS, "/prevlog.txt");
  renameFile(LittleFS, path, "/prevlog.txt");

}

// For more information, see http://bit.ly/474niML
void smtpCb(SMTPStatus status) {
    if (status.progress.available)
        ReadyMail.printf("ReadyMail[smtp][%d] Uploading file %s, %d %% completed\n", status.state,
                         status.progress.filename.c_str(), status.progress.value);
    else
        ReadyMail.printf("ReadyMail[smtp][%d]%s\n", status.state, status.text.c_str());
}

void checkForGitHubUpdate() {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure(); // Skip root CA cert verification for simplicity

  HTTPClient http;
  // GitHub API strictly requires a User-Agent header
  http.setUserAgent("ESP32-OTA-Client");
  http.begin(client, API_URL);

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    Serial.printf("GitHub API check failed. HTTP Code: %d\n", httpCode);
    http.end();
    return;
  }

  String payload = http.getString();
  http.end();

  // Extract "tag_name" from JSON without needing ArduinoJson
  int tagIndex = payload.indexOf("\"tag_name\":\"");
  if (tagIndex == -1) {
    Serial.println("Could not find tag_name in API response.");
    return;
  }
  tagIndex += 12; // Length of "\"tag_name\":\""
  int tagEndIndex = payload.indexOf("\"", tagIndex);
  String latestVersion = payload.substring(tagIndex, tagEndIndex);

  Serial.println("Current Version: " + CURRENT_VERSION);
  Serial.println("Latest GitHub Release: " + latestVersion);

  if (latestVersion == CURRENT_VERSION) {
    Serial.println("Firmware is already up to date.");
    return;
  }

  // Construct direct release asset download URL
  String binUrl = "https://github.com/" + GITHUB_USER + "/" + GITHUB_REPO +
                  "/releases/download/" + latestVersion + "/" + BIN_FILENAME;

  Serial.println("Downloading update from: " + binUrl);

  // Follow GitHub's 302 redirect to https://githubusercontent.com
  httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  
  // Optional: Blink built-in LED during download
  //httpUpdate.setLedPin(LED_BUILTIN, LOW);

  t_httpUpdate_return ret = httpUpdate.update(client, binUrl);

  switch (ret) {
    case HTTP_UPDATE_FAILED:
      Serial.printf("OTA Failed (%d): %s\n", httpUpdate.getLastError(), httpUpdate.getLastErrorString().c_str());
      break;
    case HTTP_UPDATE_NO_UPDATES:
      Serial.println("No updates available.");
      break;
    case HTTP_UPDATE_OK:
      Serial.println("Update successful! Rebooting...");
      break;
  }
}
// end of code

