// JOB 2 - Deteksi Suhu menggunakan Sensor DHT
// by. Naufal Faiq Azhar & Bagas Kurniawan

// List Library
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <Hash.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ganti sesuai nama wifi/hotspot
const char *ssid = "Cihuyyy";
const char *password = "sebentar";

// WIRING KABEL
#define DHTPIN 14
#define RelayPIN 13
#define ButtonIP 15
#define ButtonMode 16

// Pilih Sensor DHT yang digunakan
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

float t = 0.0;
float f = 0.0;
float h = 0.0;
float reamur = 0;
float kelvin = 0;
float rankine = 0;

int mode = 0;
int x = 0;
int y = 0;
int off = 0;
int varA = 0;
int varB = 0;

AsyncWebServer server(80);

unsigned long previousMillis = 0;
unsigned long lastMillis = 0;
const long interval = 1000;

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP8266 DHT Monitor</title>
  <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css">
  <style>
    * {
      margin: 0;
      padding: 0;
      box-sizing: border-box;
    }
    
    body {
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
      min-height: 100vh;
      display: flex;
      justify-content: center;
      align-items: center;
      padding: 20px;
    }
    
    .container {
      background: rgba(255, 255, 255, 0.95);
      border-radius: 25px;
      padding: 40px 30px;
      max-width: 650px;
      width: 100%;
      box-shadow: 0 20px 60px rgba(0, 0, 0, 0.3);
      backdrop-filter: blur(10px);
      animation: fadeIn 0.5s ease;
    }
    
    @keyframes fadeIn {
      from { opacity: 0; transform: translateY(20px); }
      to { opacity: 1; transform: translateY(0); }
    }
    
    h1 {
      text-align: center;
      color: #667eea;
      font-size: 2rem;
      margin-bottom: 10px;
      font-weight: 600;
    }
    
    .subtitle {
      text-align: center;
      color: #888;
      font-size: 0.9rem;
      margin-bottom: 35px;
      font-weight: 300;
    }
    
    .main-display {
      display: grid;
      grid-template-columns: 1fr 1fr;
      gap: 20px;
      margin-bottom: 30px;
    }
    
    .big-card {
      background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
      border-radius: 20px;
      padding: 30px 20px;
      text-align: center;
      color: white;
      box-shadow: 0 10px 30px rgba(102, 126, 234, 0.4);
      transition: transform 0.3s ease;
    }
    
    .big-card:hover {
      transform: translateY(-5px);
    }
    
    .humidity-card {
      background: linear-gradient(135deg, #4facfe 0%, #00f2fe 100%);
      grid-column: 1 / -1;
    }
    
    .big-icon {
      font-size: 3rem;
      margin-bottom: 15px;
      opacity: 0.9;
    }
    
    .big-label {
      font-size: 0.9rem;
      text-transform: uppercase;
      letter-spacing: 2px;
      opacity: 0.9;
      margin-bottom: 10px;
    }
    
    .big-value {
      font-size: 3.5rem;
      font-weight: 700;
      line-height: 1;
    }
    
    .big-unit {
      font-size: 1.5rem;
      opacity: 0.8;
      margin-left: 8px;
    }
    
    .temperature-grid {
      background: #f8f9fa;
      border-radius: 20px;
      padding: 25px;
      margin-top: 20px;
    }
    
    .grid-title {
      font-size: 1.1rem;
      font-weight: 600;
      color: #667eea;
      margin-bottom: 20px;
      text-align: center;
      text-transform: uppercase;
      letter-spacing: 1px;
    }
    
    .temp-grid {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 15px;
    }
    
    .temp-box {
      background: white;
      border-radius: 12px;
      padding: 20px 15px;
      text-align: center;
      border-left: 4px solid;
      transition: all 0.3s ease;
      box-shadow: 0 2px 8px rgba(0,0,0,0.05);
    }
    
    .temp-box:hover {
      transform: translateY(-3px);
      box-shadow: 0 5px 20px rgba(102, 126, 234, 0.2);
    }
    
    .temp-box:nth-child(1) { border-color: #e74c3c; }
    .temp-box:nth-child(2) { border-color: #3498db; }
    .temp-box:nth-child(3) { border-color: #9b59b6; }
    
    .temp-label {
      font-size: 0.75rem;
      color: #888;
      text-transform: uppercase;
      letter-spacing: 1px;
      margin-bottom: 8px;
      font-weight: 500;
    }
    
    .temp-number {
      font-size: 1.8rem;
      font-weight: 700;
      color: #333;
      line-height: 1;
    }
    
    .temp-unit-small {
      font-size: 0.9rem;
      color: #999;
      margin-left: 3px;
    }
    
    .status-bar {
      background: linear-gradient(90deg, #667eea, #764ba2);
      color: white;
      padding: 15px 20px;
      border-radius: 12px;
      margin-top: 25px;
      display: flex;
      justify-content: space-between;
      align-items: center;
      box-shadow: 0 5px 15px rgba(102, 126, 234, 0.3);
    }
    
    .status-item {
      display: flex;
      align-items: center;
      gap: 8px;
    }
    
    .status-icon {
      font-size: 1.2rem;
    }
    
    .status-text {
      font-size: 0.85rem;
      opacity: 0.9;
    }
    
    .pulse {
      animation: pulse 2s infinite;
    }
    
    @keyframes pulse {
      0%, 100% { opacity: 1; }
      50% { opacity: 0.5; }
    }
    
    .footer {
      margin-top: 70px;
      padding-top: 20px;
      border-top: 2px solid #e0e0e0;
      color: #888;
      font-size: 0.85rem;
      text-align: center;
    }
    
    .footer .heart {
      color: #e74c3c;
      animation: heartbeat 1.5s infinite;
    }
    
    @keyframes heartbeat {
      0%, 100% { transform: scale(1); }
      25% { transform: scale(1.2); }
    }
    
    @media (max-width: 600px) {
      .main-display {
        grid-template-columns: 1fr;
      }
      
      .temp-grid {
        grid-template-columns: 1fr;
      }
      
      h1 {
        font-size: 1.5rem;
      }
      
      .big-value {
        font-size: 2.5rem;
      }
      
      .status-bar {
        flex-direction: column;
        gap: 10px;
      }
    }
    
    .loading {
      opacity: 0.6;
      transition: opacity 0.3s ease;
    }
  </style>
</head>
<body>
  <div class="container">
    <h1><i class="fas fa-microchip"></i> ESP8266 DHT Server</h1>
    <p class="subtitle">Real-time Temperature & Humidity Monitoring</p>
    
    <div class="main-display">
      <div class="big-card">
        <div class="big-icon">
          <i class="fas fa-temperature-three-quarters"></i>
        </div>
        <div class="big-label">Temperature</div>
        <div class="big-value">
          <span id="temperature">%TEMPERATURE1%</span>
          <span class="big-unit">°C</span>
        </div>
      </div>
      
      <div class="big-card">
        <div class="big-icon">
          <i class="fas fa-temperature-high"></i>
        </div>
        <div class="big-label">Fahrenheit</div>
        <div class="big-value">
          <span id="temperature2">%TEMPERATURE2%</span>
          <span class="big-unit">°F</span>
        </div>
      </div>
      
      <div class="big-card humidity-card">
        <div class="big-icon">
          <i class="fas fa-droplet"></i>
        </div>
        <div class="big-label">Humidity</div>
        <div class="big-value">
          <span id="humidity">%HUMIDITY%</span>
          <span class="big-unit">%</span>
        </div>
      </div>
    </div>
    
    <div class="temperature-grid">
      <div class="grid-title">
        <i class="fas fa-thermometer-half"></i> Temperature List
      </div>
      <div class="temp-grid">
        <div class="temp-box">
          <div class="temp-label">Kelvin</div>
          <div class="temp-number">
            <span id="kelvin">%KELVIN%</span>
            <span class="temp-unit-small">K</span>
          </div>
        </div>
        <div class="temp-box">
          <div class="temp-label">Reamur</div>
          <div class="temp-number">
            <span id="reamur">%REAMUR%</span>
            <span class="temp-unit-small">°R</span>
          </div>
        </div>
        <div class="temp-box">
          <div class="temp-label">Rankine</div>
          <div class="temp-number">
            <span id="rankine">%RANKINE%</span>
            <span class="temp-unit-small">°Ra</span>
          </div>
        </div>
      </div>
    </div>
    
    <div class="status-bar">
      <div class="status-item">
        <i class="fas fa-wifi status-icon pulse"></i>
        <span class="status-text">Connected</span>
      </div>
      <div class="status-item">
        <i class="fas fa-sync-alt status-icon"></i>
        <span class="status-text">Auto-refresh: 10s</span>
      </div>
      <div class="status-item">
        <i class="fas fa-clock status-icon"></i>
        <span class="status-text" id="lastUpdate">Just now</span>
      </div>
    </div>
    
    <div class="footer">
      Made with by Kelompok 2 ( Putra, Fauzi, Dhafi, Madya )
    </div>
  </div>

  <script>
    let lastUpdateTime = new Date();
    
    function updateValue(endpoint, elementId) {
      const element = document.getElementById(elementId);
      element.classList.add('loading');
      
      fetch(endpoint)
        .then(response => response.text())
        .then(data => {
          element.textContent = parseFloat(data).toFixed(2);
          element.classList.remove('loading');
        })
        .catch(err => console.error('Error:', err));
    }
    
    function updateAllSensors() {
      updateValue('/temperature', 'temperature');
      updateValue('/temperature2', 'temperature2');
      updateValue('/kelvin', 'kelvin');
      updateValue('/reamur', 'reamur');
      updateValue('/rankine', 'rankine');
      updateValue('/humidity', 'humidity');
      
      lastUpdateTime = new Date();
      updateLastUpdateText();
    }
    
    function updateLastUpdateText() {
      const now = new Date();
      const diff = Math.floor((now - lastUpdateTime) / 1000);
      const lastUpdateEl = document.getElementById('lastUpdate');
      
      if (diff < 5) {
        lastUpdateEl.textContent = 'Just now';
      } else if (diff < 60) {
        lastUpdateEl.textContent = diff + 's ago';
      } else {
        lastUpdateEl.textContent = Math.floor(diff / 60) + 'm ago';
      }
    }
    
    // Update setiap 10 detik
    setInterval(updateAllSensors, 10000);
    
    // Update waktu setiap detik
    setInterval(updateLastUpdateText, 1000);
    
    // Update pertama kali saat load
    updateAllSensors();
  </script>
</body>
</html>
)rawliteral";

String processor(const String& var) {
  if (var == "TEMPERATURE1") return String(t);
  else if (var == "TEMPERATURE2") return String(f);
  else if (var == "KELVIN") return String(kelvin);
  else if (var == "REAMUR") return String(reamur);
  else if (var == "RANKINE") return String(rankine);
  else if (var == "HUMIDITY") return String(h);
  return String();
}

void setup() {
  pinMode(RelayPIN, OUTPUT);
  pinMode(ButtonIP, INPUT);
  pinMode(ButtonMode, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.begin(9600);
  
  lcd.init();
  lcd.backlight();
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi");
  lcd.setCursor(0, 0);
  lcd.print("Connecting......");
  lcd.setCursor(0, 1);
  lcd.print("......To wifi ");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
    x = digitalRead(ButtonMode);
    y = digitalRead(ButtonIP);
    if (y == HIGH && x == HIGH) break;
  }

  Serial.println();
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html, processor);
  });
  server.on("/temperature", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/plain", String(t).c_str());
  });
  server.on("/temperature2", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/plain", String(f).c_str());
  });
  server.on("/kelvin", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/plain", String(kelvin).c_str());
  });
  server.on("/reamur", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/plain", String(reamur).c_str());
  });
  server.on("/rankine", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/plain", String(rankine).c_str());
  });
  server.on("/humidity", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/plain", String(h).c_str());
  });

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP Server :...");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());
  delay(1000);
  lcd.clear();

  server.begin();
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    
    float newt = dht.readTemperature();
    float newf = dht.readTemperature(true);
    
    if (isnan(newt)) {
      Serial.println("Failed to read from DHT sensor!");
    } else {
      t = newt;
      f = newf;
      reamur = t * 0.8;
      kelvin = t + 273.15;
      rankine = (t * 9.0/5.0) + 491.67;  // Formula diperbaiki
      Serial.println(t);
      
      if (mode == 0) {
        lcd.setCursor(7, 0);
        lcd.print(t);
        lcd.print("C ");
      } else if (mode == 1) {
        lcd.setCursor(7, 0);
        lcd.print(f);
        lcd.print("F ");
      } else if (mode == 2) {
        lcd.setCursor(7, 0);
        lcd.print(reamur);
        lcd.print("R ");
      } else if (mode == 3) {
        lcd.setCursor(7, 0);
        lcd.print(kelvin);
        lcd.print("K ");
      } else if (mode == 4) {
        lcd.setCursor(7, 0);
        lcd.print(rankine);
        lcd.print("Ra");
      }
    }
    
    float newh = dht.readHumidity();
    if (isnan(newh)) {
      Serial.println("Failed to read from DHT sensor!");
    } else {
      h = newh;
      Serial.println(h);
      lcd.setCursor(7, 1);
      lcd.print(h);
      lcd.print("% ");
    }
  }

  lcd.setCursor(0, 0);
  lcd.print("Suhu:");
  lcd.setCursor(0, 1);
  lcd.print("Hum:");

  x = digitalRead(ButtonMode);
  y = digitalRead(ButtonIP);
  off = 0;

  if (y == HIGH && x == HIGH) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Relay:");
    lcd.setCursor(0, 1);
    lcd.print("Manual");
    delay(1000);
    varB = 1;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Relay:");
    lcd.setCursor(0, 1);
    if (t > 29) {
      lcd.print("ON ");
    } else {
      lcd.print("OFF");
    }
    while (varB == 1) {
      x = digitalRead(ButtonMode);
      y = digitalRead(ButtonIP);
      if (y == HIGH && x == HIGH) {
        varB = 0;
      } else if (x == HIGH) {
        digitalWrite(RelayPIN, HIGH);
        lcd.setCursor(0, 1);
        lcd.print("ON ");
      } else if (y == HIGH) {
        digitalWrite(RelayPIN, LOW);
        lcd.setCursor(0, 1);
        lcd.print("OFF");
      }
      delay(50);
    }
    lcd.setCursor(0, 0);
    lcd.print("Relay:");
    lcd.setCursor(0, 1);
    lcd.print("AUTO");
    delay(1000);
    lcd.clear();
  } else if (y == HIGH) {
    if (varA == 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Mode :");
      mode++;
      if (mode == 5) {
        mode = 0;
      }
      lcd.setCursor(0, 1);
      if (mode == 0) {
        lcd.print("Celsius  ");
      } else if (mode == 1) {
        lcd.print("Fahrenheit");
      } else if (mode == 2) {
        lcd.print("Reamur   ");
      } else if (mode == 3) {
        lcd.print("Kelvin   ");
      } else if (mode == 4) {
        lcd.print("Rankine  ");
      }
      delay(500);
      lcd.clear();
      varA = 1;
      lastMillis = millis();
    } else if (varA == 1 && currentMillis - lastMillis > 3000) {
      lcd.clear();
      lcd.print("Restart....");
      delay(500);
      ESP.restart();
    }
  } else if (x == HIGH) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("IP Server : ");
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP());
    delay(1000);
    lcd.clear();
  } else if (y == LOW) {
    varA = 0;
  }

  if (t > 29) {
    digitalWrite(RelayPIN, HIGH);
  } else {
    digitalWrite(RelayPIN, LOW);
  }
}