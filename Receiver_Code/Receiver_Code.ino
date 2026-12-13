//Library
#include <WiFi.h>
#include <esp_now.h>
#include <esp_mac.h>
#include <esp_wifi.h>


//Function prototype
void ESPNOW_Setup();
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len);

//Setup (Change as needed)
const  uint8_t Wifi_Channel = 6;
const bool Encryption = false;
//Change to peer addr
const uint8_t Sender_Address[6] = {0xE8, 0x3D, 0xC1, 0x9F, 0x05, 0x44};
esp_now_peer_info_t peerInfo;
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

boolean newDataFlag = false;


/**************************************************************/
void setup() {
  Serial.begin (115200);
  while (!Serial && millis() < 2000) {
    ;
  }

  ESPNOW_Setup();
  unsigned long previousMillis = millis();
}

void loop() {
  if (newDataFlag) {
    char receivedText[sizeof(myData.text)];
    strlcpy(receivedText, myData.text, sizeof(receivedText));
    newDataFlag = false;

    Serial.print("Text received: ");
    Serial.println(receivedText);
  }
  delay(500);
}


/**************************************************************/
//ESPNow Setup
void ESPNOW_Setup () {
  // Initialize the Wi-Fi module
  WiFi.mode(WIFI_STA);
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
  esp_now_register_recv_cb(OnDataRecv);

  //Register peer
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, Sender_Address, 6);
  peerInfo.channel = 0; // Uses Wi-Fi channel instead
  peerInfo.encrypt = Encryption;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println ("Failed to add peer!");
    return;
  }
  
  Serial.println("ESP-NOW Initialized");
}


//Receiver Callback Function (Update this)
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  if (info == nullptr || incomingData == nullptr || len <= 0) {
    return;
  }

  // Optional: Filter message by MAC Address
  // if (memcmp(info->src_addr, Sender_Address, 6) != 0) return;
  newDataFlag = true;
}