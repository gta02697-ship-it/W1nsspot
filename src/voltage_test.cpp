#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "MINI360-TEST";
const char* AP_PASS = "12345678";

#define VOLTAGE_PIN 34
#define LED_PIN 2

const float DIVIDER_RATIO = 2.0;
const float CALIBRATION = 1.0;
const float LED_THRESHOLD = 4.80;

WebServer server(80);

float readVoltage() {
  uint32_t sum = 0;

  for (int i = 0; i < 32; i++) {
    sum += analogReadMilliVolts(VOLTAGE_PIN);
    delay(2);
  }

  float pinVoltage = (sum / 32.0) / 1000.0;
  return pinVoltage * DIVIDER_RATIO * CALIBRATION;
}

void handleRoot() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>MINI360 Voltage Test</title>
<style>
body{background:#101820;color:white;font-family:Arial;text-align:center;padding:25px}
.card{background:#1d2b38;padding:25px;border-radius:18px;margin:auto;max-width:400px}
.value{font-size:52px;color:#42e695;margin:25px}
small{color:#aaa}
</style>
</head>
<body>
<div class="card">
<h2>MINI360 Voltage Test</h2>
<div class="value"><span id="voltage">--</span> V</div>
<p id="status">Измерение...</p>
<small>Обновление каждые 1 секунду</small>
</div>
<script>
async function update(){
 try{
  const r=await fetch('/voltage');
  const d=await r.json();
  document.getElementById('voltage').textContent=d.voltage.toFixed(2);
  document.getElementById('status').textContent=d.ready?'Напряжение в норме':'Ниже порога 4.80 В';
 }catch(e){
  document.getElementById('status').textContent='Нет связи';
 }
}
update();
setInterval(update,1000);
</script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html; charset=utf-8", page);
}

void handleVoltage() {
  float voltage = readVoltage();
  bool ready = voltage >= LED_THRESHOLD;

  digitalWrite(LED_PIN, ready ? HIGH : LOW);

  String json = "{\"voltage\":" + String(voltage, 3) +
                ",\"ready\":" + String(ready ? "true" : "false") + "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  analogReadResolution(12);
  analogSetPinAttenuation(VOLTAGE_PIN, ADC_11db);

  WiFi.softAP(AP_SSID, AP_PASS);

  server.on("/", handleRoot);
  server.on("/voltage", handleVoltage);
  server.begin();

  Serial.println("MINI360 Voltage Test started");
  Serial.print("Wi-Fi: ");
  Serial.println(AP_SSID);
  Serial.println("Address: http://192.168.4.1");
}

void loop() {
  server.handleClient();
}
