#include <WiFi.h>
#include <esp_now.h>

#define LED_PIN 2
#define BUZZER_PIN 15

typedef struct struct_message
{
  bool alert;
  float weight;
} struct_message;

struct_message incomingData;

void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingDataBytes, int len)
{
  memcpy(&incomingData, incomingDataBytes, sizeof(incomingData));

  Serial.print("Weight = ");
  Serial.println(incomingData.weight);

  if(incomingData.alert)
  {
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  }
  else
  {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.mode(WIFI_STA);

  if(esp_now_init()!=ESP_OK)
  {
    Serial.println("ESP NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop()
{
}