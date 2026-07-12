#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <IRremote.h>
#include <LittleFS.h>
#include<ArduinoJson.h>
#define IR_led 18
 AsyncWebServer  server(80);
void setup() {
    Serial.begin(115200);

    IrSender.begin(IR_led, DISABLE_LED_FEEDBACK);
    Serial.println("IR Receiver Ready!");
      char* ssid = "HANY";
    char* password = "Nosa@1404";
    if (!LittleFS.begin())
    {
    Serial.println("LittleFS Mount Failed");
    return;
    }
    WiFi.begin(ssid,password);
    Serial.print("connecting to wifi");
    while ((WiFi.status() != WL_CONNECTED))
    {
        Serial.print(".");
        delay(1000);
    }
    Serial.print("the IP: ");
    Serial.print(WiFi.localIP());
    server.begin();
    server.on("/",HTTP_GET,[](AsyncWebServerRequest *request){
         request->send(LittleFS, "/index.html", "text/html");

    });
    server.on("/buttons", HTTP_GET, [](AsyncWebServerRequest *request){

    File file = LittleFS.open("/buttons.json", "r");

    if(!file){
        request->send(500, "text/plain", "Can't open file");
        return;
    }

        request->send(LittleFS, "/buttons.json", "application/json");

    file.close();

});
server.on("/send", HTTP_GET, [](AsyncWebServerRequest *request)
{
    if (!request->hasParam("action"))
    {
        request->send(400, "text/plain", "Missing action");
        return;
    }

    String action = request->getParam("action")->value();

    Serial.println(action);
    File file = LittleFS.open("/buttons.json", "r");
    JsonDocument doc;
    deserializeJson(doc, file);
    JsonArray buttons = doc.as<JsonArray>();
     for (JsonObject b :buttons)
     {
        if (b["name"] ==action)
        {
            uint16_t address = b["Address"];
            uint16_t command = b["Command"];
            Serial.println("sending datat");
            Serial.println(address);
            IrSender.sendNEC(address, command, 0);
        }
     }
    request->send(200, "text/plain", "OK");
});
}

void loop() {

}