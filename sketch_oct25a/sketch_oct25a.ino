/* 
 * ESP32 + Blynk LED Control
 * ควบคุมไฟ LED ผ่านแอป Blynk
 */

// กรอกข้อมูลจาก Blynk Template
#define BLYNK_TEMPLATE_ID "TMPL6_nAAQWFS"  // ใส่ Template ID ของคุณ
#define BLYNK_TEMPLATE_NAME "LED Control"
#define BLYNK_AUTH_TOKEN "8M1kbMsIiiva1IYvuOCRD4Ejx-JQbnR1"  // ใส่ Auth Token ของคุณ

// ข้อมูล WiFi
#define WIFI_SSID "GIGAFiber-Aphichai_2.4GHz"  // ชื่อ WiFi
#define WIFI_PASS "620809521"                  // รหัสผ่าน WiFi

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// กำหนดขา GPIO
const int LED_PIN = 2;  // LED ในตัว ESP32 (เปลี่ยนได้ตามที่ต่อจริง)
const int LED2_PIN = 4;  // LED ดวงที่ 2
const int LED3_PIN = 5;  // LED ดวงที่ 3

// ตัวแปรเก็บสถานะ LED
bool ledState = false;
bool led2State = false;
bool led3State = false;


void setup() {
  // เริ่ม Serial Monitor
  Serial.begin(115200);
  delay(100);

  // ตั้งค่าขา LED
  pinMode(LED_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);
  digitalWrite(LED3_PIN, LOW);

  Serial.println("Starting ESP32...");

  // เชื่อมต่อ Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);

  Serial.println("Connected to Blynk!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  Blynk.run();  // รันเช็คคำสั่งจาก Blynk
}

// ฟังก์ชันรับค่าจาก Virtual Pin V0
BLYNK_WRITE(V0) {
  int value = param.asInt();  // รับค่า 0 หรือ 1

  if (value == 1) {
    digitalWrite(LED_PIN, HIGH);  // เปิดไฟ
    ledState = true;
    Serial.println("LED: ON");
  } else {
    digitalWrite(LED_PIN, LOW);  // ปิดไฟ
    ledState = false;
    Serial.println("LED: OFF");
  }
}

BLYNK_WRITE(V1) {
  int value = param.asInt();
  
  if (value == 1) {
    digitalWrite(LED2_PIN, HIGH);
    led2State = true;
    Serial.println("LED 2: ON");
  } else {
    digitalWrite(LED2_PIN, LOW);
    led2State = false;
    Serial.println("LED 2: OFF");
  }
}

BLYNK_WRITE(V2) {
  int value = param.asInt();
  
  if (value == 1) {
    digitalWrite(LED3_PIN, HIGH);
    led3State = true;
    Serial.println("LED 3: ON");
  } else {
    digitalWrite(LED3_PIN, LOW);
    led3State = false;
    Serial.println("LED 3: OFF");
  }
}
// ฟังก์ชันส่งสถานะกลับไปที่ Blynk เมื่อเชื่อมต่อ
BLYNK_CONNECTED() {
  Serial.println("Blynk Connected!");
  // อัพเดทสถานะ LED ปัจจุบันไปที่แอป
  Blynk.virtualWrite(V0, ledState);
  Blynk.virtualWrite(V1, led2State);
  Blynk.virtualWrite(V2, led3State);
}