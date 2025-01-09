#include <EthernetSPI2.h>
#include <SPI.h>
#include <LiquidCrystal_I2C.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>

// Ethernet Cridentials
byte mac[] = {0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED};

// Uncomment the following lines to use static IP
// IPAddress ip(10, 110, 0, 36);
// IPAddress gateway(10, 110, 55, 254);
// IPAddress subnet(255, 255, 252, 0);

EthernetClient client;

const int CS_PIN = 15;
const int ONE_WIRE_BUS = 27;
const int XSHUT1 = 32;
const int XSHUT2 = 25;
const int XSHUT3 = 26;
const int RED_LED_PIN = 4;
const int BLUE_LED_PIN = 23;
const int BUZZER_PIN = 2;

// LCD configuration
LiquidCrystal_I2C DIST_LCD(0x27, 2, 16);
LiquidCrystal_I2C TEMP_LCD(0x26, 2, 16);

// DS18B20 configuration
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
DeviceAddress DRY_ZONE_SENSOR = {0x28, 0x1, 0xE3, 0x35, 0x0, 0x0, 0x0, 0x74};
DeviceAddress ROLL_SENSOR = {0x28, 0x4F, 0x4F, 0x39, 0x0, 0x0, 0x0, 0x12};

// VL53L0X configuration
Adafruit_VL53L0X ROLL1 = Adafruit_VL53L0X();
Adafruit_VL53L0X ROLL2 = Adafruit_VL53L0X();
Adafruit_VL53L0X ROLL3 = Adafruit_VL53L0X();

// Global variables
float DRY_ZONE_TEMP, ROLL_TEMP;
float ROLL1_DIST, ROLL2_DIST, ROLL3_DIST;

// Millis variables
const long TEMP_READ_INTERVAL = 2000;
const long DIST_READ_INTERVAL = 800;
const long HTTP_INTERVAL = 5000;

unsigned long PREVIOUS_TEMP_MILLIS = 0;
unsigned long PREVIOUS_DIST_MILLIS = 0;
unsigned long PREVIOUS_HTTP_MILLIS = 0;

// Distance Sensor Offset
const int OFFSET_ROLL1 = 71;
const int OFFSET_ROLL2 = 37;
const int OFFSET_ROLL3 = 61;

void setupEthernet()
{
  // Connect to ethernet
  Ethernet.init(CS_PIN);

  while (Ethernet.begin(mac) == 0)
  {
    Serial.println("Failed to configure Ethernet using DHCP, retraying...");

    DIST_LCD.clear();
    TEMP_LCD.clear();

    DIST_LCD.setCursor(5, 0);
    DIST_LCD.print("DHCP");
    DIST_LCD.setCursor(4, 1);
    DIST_LCD.print("Failed");

    TEMP_LCD.setCursor(5, 0);
    TEMP_LCD.print("DHCP");
    TEMP_LCD.setCursor(4, 1);
    TEMP_LCD.print("Failed");

    delay(1000);
  }

  // If successful, display the IP received from DHCP
  Serial.print("IP Address: ");
  Serial.println(Ethernet.localIP());

  DIST_LCD.clear();
  TEMP_LCD.clear();

  DIST_LCD.setCursor(5, 0);
  DIST_LCD.print("DHCP");
  DIST_LCD.setCursor(3, 1);
  DIST_LCD.print("Connected");

  TEMP_LCD.setCursor(5, 0);
  TEMP_LCD.print("DHCP");
  TEMP_LCD.setCursor(3, 1);
  TEMP_LCD.print("Connected");
}

void setup()
{
  Serial.begin(115200);

  DIST_LCD.init();
  DIST_LCD.backlight();
  TEMP_LCD.init();
  TEMP_LCD.backlight();

  delay(500);

  setupEthernet();

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BLUE_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(XSHUT1, OUTPUT);
  pinMode(XSHUT2, OUTPUT);
  pinMode(XSHUT3, OUTPUT);

  // Power off all VL53L0X sensors for address initialization
  digitalWrite(XSHUT1, LOW);
  digitalWrite(XSHUT2, LOW);
  digitalWrite(XSHUT3, LOW);
  delay(5000); // Waiting time to ensure the sensor is completely off

  // Initialize sensor 'ROLL1'
  Serial.println("Initializing Sensor 1...");
  digitalWrite(XSHUT1, HIGH);
  delay(100);
  if (!ROLL1.begin(0x30))
  { // Set address to 0x30
    Serial.println("Failed to initialized Sensor 1!");
    while (1)
      ;
  }
  Serial.println("Sensor 1 successfully initialized with address 0x30.");

  // Initialize sensor 'ROLL2'
  Serial.println("Initializing Sensor 2...");
  digitalWrite(XSHUT2, HIGH);
  delay(100);
  if (!ROLL2.begin(0x31))
  { // Set address to 0x31
    Serial.println("Failed to initialized Sensor 2!");
    while (1)
      ;
  }
  Serial.println("Sensor 2 successfully initialized with address 0x31.");

  // Initialize sensor 'ROLL3'
  Serial.println("Initializing Sensor 3...");
  digitalWrite(XSHUT3, HIGH);
  delay(100);
  if (!ROLL3.begin(0x32))
  { // Set address to 0x32
    Serial.println("Failed to initialized Sensor 3!");
    while (1)
      ;
  }
  Serial.println("Sensor 3 successfully initialized with address 0x32.");

  Serial.println("All sensors are initialized successfully!");

  Wire.begin();

  sensors.begin();
}

void loop()
{
  unsigned long CURRENT_MILLIS = millis();

  VL53L0X_RangingMeasurementData_t measure;

  bool allSensorsSuccess = true;

  //  Temperature Readings
  if (CURRENT_MILLIS - PREVIOUS_TEMP_MILLIS >= TEMP_READ_INTERVAL)
  {
    PREVIOUS_TEMP_MILLIS = CURRENT_MILLIS;

    sensors.requestTemperatures();
    DRY_ZONE_TEMP = sensors.getTempC(DRY_ZONE_SENSOR) + 3;
    ROLL_TEMP = sensors.getTempC(ROLL_SENSOR) + 3;

    bool TEMP_READ_SUCCESS = (DRY_ZONE_TEMP != DEVICE_DISCONNECTED_C && ROLL_TEMP != DEVICE_DISCONNECTED_C);

    if (TEMP_READ_SUCCESS)
    {
      Serial.print("Dry Zone: ");
      Serial.print(DRY_ZONE_TEMP);
      Serial.println(" °C");

      Serial.print("ROLL: ");
      Serial.print(ROLL_TEMP);
      Serial.println(" °C\n=============================");

      char DRY_ZONE_TEMP_STR[6], ROLL_TEMP_STR[6];
      dtostrf(DRY_ZONE_TEMP, 4, 1, DRY_ZONE_TEMP_STR);
      dtostrf(ROLL_TEMP, 4, 1, ROLL_TEMP_STR);

      TEMP_LCD.clear();
      TEMP_LCD.setCursor(0, 0);
      TEMP_LCD.print("DRY ZONE");
      TEMP_LCD.setCursor(0, 1);
      TEMP_LCD.print(DRY_ZONE_TEMP_STR);
      TEMP_LCD.print(" C");

      TEMP_LCD.setCursor(10, 0);
      TEMP_LCD.print("ROLL");
      TEMP_LCD.setCursor(10, 1);
      TEMP_LCD.print(ROLL_TEMP_STR);
      TEMP_LCD.print(" C");
    }
    else
    {
      Serial.println("Temperature Error");
      allSensorsSuccess = false;
      digitalWrite(BLUE_LED_PIN, LOW);
      TEMP_LCD.clear();
      TEMP_LCD.setCursor(2, 0);
      TEMP_LCD.print("TEMPERATURE");
      TEMP_LCD.setCursor(5, 1);
      TEMP_LCD.print("ERROR");
    }
  }

  //  Distance Reading
  if (CURRENT_MILLIS - PREVIOUS_DIST_MILLIS >= DIST_READ_INTERVAL)
  {
    PREVIOUS_DIST_MILLIS = CURRENT_MILLIS;

    bool ALL_DIST_SUCCESS = true;

    // ROLL 1
    ROLL1.rangingTest(&measure, false); // Parameter "false" for single-shot mode
    Serial.print("ROLL 1: ");
    if (measure.RangeStatus != 4) //  "4" means no objects were detected
    {
      ROLL1_DIST = measure.RangeMilliMeter - OFFSET_ROLL1; // "67" is the OFFSET distance in milimeter
      Serial.print(ROLL1_DIST);
      Serial.println(" mm");
    }
    else
    {
      // Serial.println("Out of range");
      ALL_DIST_SUCCESS = false;
    }

    // ROLL 2
    ROLL2.rangingTest(&measure, false);
    Serial.print("ROLL 2: ");
    if (measure.RangeStatus != 4)
    {
      ROLL2_DIST = measure.RangeMilliMeter - OFFSET_ROLL2;
      Serial.print(ROLL2_DIST);
      Serial.println(" mm");
    }
    else
    {
      // Serial.println("Out of range");
      ALL_DIST_SUCCESS = false;
    }

    // ROLL 3
    ROLL3.rangingTest(&measure, false);
    Serial.print("ROLL 3: ");
    if (measure.RangeStatus != 4)
    {
      ROLL3_DIST = measure.RangeMilliMeter - OFFSET_ROLL3;
      Serial.print(ROLL3_DIST);
      Serial.println(" mm");
    }
    else
    {
      // Serial.println("Out of range");
      ALL_DIST_SUCCESS = false;
    }

    if (ALL_DIST_SUCCESS)
    {
      // Format the distance values to string
      char DISTANCE_MM1_STR[10];
      char DISTANCE_MM2_STR[10];
      char DISTANCE_MM3_STR[10];
      itoa(ROLL1_DIST, DISTANCE_MM1_STR, 10);
      itoa(ROLL2_DIST, DISTANCE_MM2_STR, 10);
      itoa(ROLL3_DIST, DISTANCE_MM3_STR, 10);

      // Display the distance values on the LCD
      DIST_LCD.clear();
      DIST_LCD.setCursor(0, 0);
      DIST_LCD.print("R1:");
      DIST_LCD.setCursor(0, 1);
      DIST_LCD.print(DISTANCE_MM1_STR);
      DIST_LCD.print(" mm");

      DIST_LCD.setCursor(6, 0);
      DIST_LCD.print("R2:");
      DIST_LCD.setCursor(6, 1);
      DIST_LCD.print(DISTANCE_MM2_STR);
      DIST_LCD.print(" mm");

      DIST_LCD.setCursor(12, 0);
      DIST_LCD.print("R3:");
      DIST_LCD.setCursor(12, 1);
      DIST_LCD.print(DISTANCE_MM3_STR);
      DIST_LCD.print(" mm");
    }
    else
    {
      allSensorsSuccess = false;       // Mark failure if distance reading fails
      digitalWrite(BLUE_LED_PIN, LOW); // Turn off the BLUE LED if any sensor fails
      DIST_LCD.clear();
      DIST_LCD.setCursor(4, 0);
      DIST_LCD.print("DISTANCE");
      DIST_LCD.setCursor(5, 1);
      DIST_LCD.print("ERROR");
    }
  }

  if (allSensorsSuccess)
  {
    digitalWrite(BLUE_LED_PIN, HIGH);
  }

  if (CURRENT_MILLIS - PREVIOUS_HTTP_MILLIS >= HTTP_INTERVAL)
  {
    PREVIOUS_HTTP_MILLIS = CURRENT_MILLIS;

    if (client.connect("10.110.52.10", 80))
    { // Replace with your server's IP
      Serial.println("Connected to server");

      // Construct POST data
      String postData = "Roll1_dist=" + String(ROLL1_DIST);
      postData += "&Roll2_dist=" + String(ROLL2_DIST);
      postData += "&Roll3_dist=" + String(ROLL3_DIST);
      postData += "&Roll_temp=" + String(ROLL_TEMP, 2);         // 2 decimal places
      postData += "&Dry_zone_temp=" + String(DRY_ZONE_TEMP, 2); // 2 decimal places
      postData += "&ip=" + Ethernet.localIP().toString();

      // HTTP POST request
      client.println("POST /maintenance_request/soft_laminate_status/update_data HTTP/1.1");
      client.println("Host: 10.110.52.10"); // Replace with server's host
      client.println("Content-Type: application/x-www-form-urlencoded");
      client.print("Content-Length: ");
      client.println(postData.length());
      client.println();
      client.print(postData);

      Serial.println("Sent: " + postData);

      // Read response
      while (client.connected() || client.available())
      {
        if (client.available())
        {
          char c = client.read();
          Serial.print(c);
        }
      }

      client.stop();
      Serial.println("Connection closed");
    }
    else
    {
      Serial.println("Connection failed");
    }
  }
}