
#include <WiFi.h>

// Wi-Fi credentials
const char* ssid="Wokwi-GUEST";
const char* password="";

// Static IP configuration for Wokwi public gateway
IPAddress local_IP(10,10,0,3);
IPAddress gateway(10,10,0,1);
IPAddress subnet(255,255,255,0);
IPAddress primaryDNS(8,8,8,8);
IPAddress secondaryDNS(8,8,4,4);

void setup()
{
    // Start Serial Monitor
    Serial.begin(115200);
    delay(1000);

    // Configure ESP32 in Station mode
    WiFi.mode(WIFI_STA);

    // Configure Static IP before connecting
    if(!WiFi.config(local_IP,gateway,subnet,primaryDNS,secondaryDNS))
    {
        Serial.println("Static IP Configuration Failed!");
    }
    else
    {
        Serial.println("Static IP Configuration Successful!");
    }

    // Connect to Wi-Fi
    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid,password);

    // Wait for connection (maximum 20 seconds)
    int attempts=0;

    while(WiFi.status()!=WL_CONNECTED && attempts<40)
    {
        Serial.print(".");
        delay(500);
        attempts++;
    }

    // Display connection details
    if(WiFi.status()==WL_CONNECTED)
    {
        Serial.println("\nWiFi Connected Successfully!");

        Serial.println("\nNetwork Configuration:");

        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());

        Serial.print("Gateway: ");
        Serial.println(WiFi.gatewayIP());

        Serial.print("Subnet Mask: ");
        Serial.println(WiFi.subnetMask());

        Serial.print("Primary DNS: ");
        Serial.println(WiFi.dnsIP(0));

        Serial.print("Secondary DNS: ");
        Serial.println(WiFi.dnsIP(1));
    }
    else
    {
        Serial.println("\nWiFi Connection Failed!");
        Serial.println("Check WiFi and Static IP settings.");
    }
}

void loop()
{
    // No repeated operation required
}
