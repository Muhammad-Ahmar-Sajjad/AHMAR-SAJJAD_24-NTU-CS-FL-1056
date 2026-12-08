#define BLYNK_TEMPLATE_ID "TMPL6PcX_1PEF"
#define BLYNK_TEMPLATE_NAME "WEEK 11 IOT 1056"
#define BLYNK_AUTH_TOKEN "k5pQLrjcTaYS48g7mfSGamVPI5yFm6C9"

#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi Configuration
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// DHT22 Configuration
#define DHT_PIN 19
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 21
#define OLED_SCL 22

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

// Blynk Timer
BlynkTimer timer;


// Function to read sensor and update displays
void sendSensorData()
{
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Check sensor readings
    if (isnan(temperature) || isnan(humidity))
    {
        Serial.println("DHT22 reading failed!");
        return;
    }

    // Serial Monitor
    Serial.println("----------------------");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");


    // Update OLED Display
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("ESP32 IoT Monitor");

    display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

    display.setCursor(0, 22);
    display.print("Temperature: ");

    display.print(temperature, 1);
    display.println(" C");

    display.setCursor(0, 42);
    display.print("Humidity: ");

    display.print(humidity, 1);
    display.println(" %");

    display.display();


    // Send readings to Blynk Cloud
    Blynk.virtualWrite(V0, temperature);

    Blynk.virtualWrite(V1, humidity);

    Serial.println("Data sent to Blynk Cloud");
}


void setup()
{
    Serial.begin(115200);

    // Initialize DHT22
    dht.begin();

    // Initialize I2C
    Wire.begin(OLED_SDA, OLED_SCL);

    // Initialize OLED
    if (!display.begin(
            SSD1306_SWITCHCAPVCC,
            0x3C))
    {
        Serial.println("OLED initialization failed!");
        while (true);
    }

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 20);
    display.println("Connecting to WiFi...");

    display.display();


    // Connect ESP32 to Blynk Cloud
    Blynk.begin(
        BLYNK_AUTH_TOKEN,
        ssid,
        pass
    );

    Serial.println("Connected to Blynk Cloud!");

    // Read sensor every 2 seconds
    timer.setInterval(2000L, sendSensorData);
}


void loop()
{
    Blynk.run();

    timer.run();
}