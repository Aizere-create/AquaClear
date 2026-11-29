#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// Bluetooth 
#define DEVICE_NAME  "AquaClear"
#define SERVICE_UUID "7a3f0001-5c1e-4b8a-9d2f-1e6a2b3c4d5e"
#define CHAR_UUID    "7a3f0002-5c1e-4b8a-9d2f-1e6a2b3c4d5e"

// Hardware 
const int SENSOR_PIN = 34;              
const int LED_PIN = 2;                  
const float DIVIDER_FACTOR = 2.0;      

// Measuring 
const int SAMPLES = 20;                
const unsigned long MEASURE_EVERY_MS = 1000;
const unsigned long SEND_EVERY_MS = 2000;

// Calibration
const int CLEAR_MV  = 3400;
const int CLOUDY_MV = 600;

BLECharacteristic *turbidityChar;
bool deviceConnected = false;
unsigned long lastMeasure = 0;
unsigned long lastSend = 0;
int lastSensorMv = 0;
int lastClarity = 0;

class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *server) {
    deviceConnected = true;
    digitalWrite(LED_PIN, HIGH);
  }
  void onDisconnect(BLEServer *server) {
    deviceConnected = false;
    digitalWrite(LED_PIN, LOW);
    BLEDevice::startAdvertising();     
  }
};

int readAverageMilliVolts() {
  long total = 0;
  for (int i = 0; i < SAMPLES; i++) {
    total += analogReadMilliVolts(SENSOR_PIN);
    delay(10);
  }
  return total / SAMPLES;
}

int mvToClarityPercent(int sensorMv) {
  long percent = map(sensorMv, CLOUDY_MV, CLEAR_MV, 0, 100);
  return constrain(percent, 0, 100);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  analogReadResolution(12);
  analogSetPinAttenuation(SENSOR_PIN, ADC_11db);

  BLEDevice::init(DEVICE_NAME);
  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());

  BLEService *service = server->createService(SERVICE_UUID);
  turbidityChar = service->createCharacteristic(
      CHAR_UUID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
  turbidityChar->addDescriptor(new BLE2902());
  service->start();

  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_UUID);
  BLEDevice::startAdvertising();

  Serial.println("AquaClear ready. Advertising over Bluetooth as \"AquaClear\".");
}

void loop() {
  unsigned long now = millis();


  if (now - lastMeasure >= MEASURE_EVERY_MS) {
    lastMeasure = now;
    int pinMv = readAverageMilliVolts();
    lastSensorMv = (int)(pinMv * DIVIDER_FACTOR);
    lastClarity = mvToClarityPercent(lastSensorMv);

    Serial.print("pin_mV=");
    Serial.print(pinMv);
    Serial.print("  sensor_mV=");
    Serial.print(lastSensorMv);
    Serial.print("  clarity=");
    Serial.print(lastClarity);
    Serial.println("%");
  }


  if (deviceConnected && now - lastSend >= SEND_EVERY_MS) {
    lastSend = now;
    char text[20];
    snprintf(text, sizeof(text), "%d,%d", lastSensorMv, lastClarity);
    turbidityChar->setValue((uint8_t *)text, strlen(text));
    turbidityChar->notify();
  }

  delay(10);
}
