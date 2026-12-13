//Library
#include <WiFi.h>
#include <esp_now.h>
#include <esp_mac.h>
#include <esp_wifi.h>


//Function prototype
void ESPNOW_Setup ();
void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status);
void getSensorData();
void getAirPressure(volatile float *pressure);
void getTemperature(volatile float *temp);
void getRotation(volatile int *gx, volatile int *gy, volatile int *gz);
void getGPS();


//Setup (Change as needed)
const uint8_t Wifi_Channel = 6;
const bool Encryption = false;
const uint8_t Recv_Address[6] = {0xE8, 0x3D, 0xC1, 0x9F, 0x8F, 0x1C};
//const uint8_t Recv_Address[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
esp_now_peer_info_t peerInfo;
const uint16_t Period_MS = 1000;


//Miscellaneous
unsigned long previousMillis = 0;

//Message structure
typedef struct struct_message {
  char text[32];
  int gx;
  int gy;
  int gz;
  float temp;
  float pressure;
  uint message_count = 0;
} struct_message;
struct_message myData;


/**************************************************************/
void setup() {
  Serial.begin (115200);
  while (!Serial && millis() < 3000) {
    ;
  }

  ESPNOW_Setup();
  previousMillis = millis();
}


void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= Period_MS) {
    previousMillis = currentMillis;


    //Transmission and Result
    esp_err_t result = esp_now_send (Recv_Address, (uint8_t *) &myData, sizeof(myData));
    if (result == ESP_OK) {
      Serial.println("Sent with success");
    }
    else {
      Serial.printf("Error sending the data: %s\n", esp_err_to_name(result));
    } 

    //Keep track of message count
    myData.message_count ++;
  }
}


/**************************************************************/
//ESPNow Setup
void ESPNOW_Setup () {
  // Initialize the Wi-Fi module
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.disconnect(false, true);
  while (!WiFi.STA.started()) {
    delay(100);
  }
  WiFi.setSleep(false);
  WiFi.setChannel(Wifi_Channel);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  WiFi.setChannel(Wifi_Channel);
  esp_wifi_set_protocol( WIFI_IF_STA , WIFI_PROTOCOL_LR);

  Serial.println("Wi-Fi parameters:");
  Serial.println("  MAC Address: " + WiFi.macAddress());
  Serial.printf("  Channel: %d\n", WiFi.channel());

  //Initialize ESP NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW!");
    return;
  }
  
  //Register Callback function
  esp_now_register_send_cb(OnDataSent);

  //Register peer
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, Recv_Address, 6);
  peerInfo.channel = 0; // Uses Wi-Fi channel instead
  peerInfo.encrypt = Encryption;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println ("Failed to add peer!");
    return;
  }
  
  Serial.println("ESP-NOW Initialized");
}


//Sender Callback Function
void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  Serial.print("Sent Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}


//Comprehensive Sensor Function
void getSensorData() {
  getAirPressure (&myData.pressure);
  getTemperature(&myData.pressure);
  getRotation(&myData.gx, &myData.gy, &myData.gz);
  getGPS();
}


//Get Air Pressure from BMP280
void getAirPressure(volatile float *pressure) {
  return; //Modify this
}


//Get Temperature from BMP280
void getTemperature(volatile float *temp) {
  return; //Modify this
}


//Get Rotation from BNO055
void getRotation(volatile int *gx, volatile int *gy, volatile int *gz){
  return; //Modify this
}