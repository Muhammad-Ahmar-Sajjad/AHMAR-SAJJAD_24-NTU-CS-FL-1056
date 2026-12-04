#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Wi-Fi Configuration
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// DHT22 Configuration
#define DHT_PIN 19
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);
  
// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

// Web Server
WebServer server(80);

// Sensor Variables
float temperature = 0;
float humidity = 0;

// Timer
unsigned long previousMillis = 0;
const long interval = 2000;


// Read Sensor
void readSensor() {

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (!isnan(t) && !isnan(h)) {

        temperature = t;
        humidity = h;

        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.println(" C");

        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");
    }
    else {
        Serial.println("DHT22 Sensor Reading Failed!");
    }
}


// Display Values on OLED
void displayOLED() {

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("ESP32 IoT Monitor");

    display.println("----------------");

    display.setCursor(0, 25);

    display.print("Temperature: ");
    display.print(temperature, 1);
    display.println(" C");

    display.println();

    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println(" %");

    display.display();
}


// Webpage Handler
void handleRoot() {

    String html = R"(
    <html>
    <head>
        <title>ESP32 IoT Monitor</title>
        <meta http-equiv="refresh" content="5">
    </head>

    <body>

        <h1>ESP32 IoT Monitor</h1>

        <h2>DHT22 Sensor Readings</h2>
    )";

    html += "<p>Temperature: ";
    html += String(temperature, 1);
    html += " &deg;C</p>";

    html += "<p>Humidity: ";
    html += String(humidity, 1);
    html += " %</p>";

    html += "</body></html>";

    server.send(200, "text/html", html);
}


// Setup
void setup() {

    Serial.begin(115200);

    // Initialize DHT22
    dht.begin();

    // Initialize I2C
    Wire.begin(21, 22);

    // Initialize OLED
    if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C)) {

        Serial.println("OLED initialization failed!");

        while (true) {
            delay(1000);
        }
    }

    // Initial OLED Message
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("ESP32 IoT Monitor");

    display.println("Initializing...");

    display.display();


    // Connect Wi-Fi
    WiFi.mode(WIFI_STA);

    WiFi.begin(ssid, password, 6);

    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED) {

        delay(500);
        Serial.print(".");
    }

    Serial.println();

    Serial.println("WiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());


    // Start Web Server
    server.on("/", handleRoot);

    server.begin();

    Serial.println("Web Server Started!");

    // Read initial sensor values
    readSensor();

    // Display initial readings
    displayOLED();

    previousMillis = millis();
}


// Main Loop
void loop() {

    // Handle browser requests
    server.handleClient();


    // Update sensor and OLED every 2 seconds
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {

        previousMillis = currentMillis;

        readSensor();

        displayOLED();
    }

}