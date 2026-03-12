#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>
#include <Wire.h>

namespace app {

constexpr char kApSsid[] = "ADXL345-Lab";
constexpr char kApPassword[] = "vibracoes123";

constexpr uint8_t kI2cSdaPin = 8;
constexpr uint8_t kI2cSclPin = 9;
constexpr uint8_t kAdxl345Address = 0x53;

constexpr uint8_t kRegisterDeviceId = 0x00;
constexpr uint8_t kRegisterPowerCtl = 0x2D;
constexpr uint8_t kRegisterDataFormat = 0x31;
constexpr uint8_t kRegisterBwRate = 0x2C;
constexpr uint8_t kRegisterDataX0 = 0x32;
constexpr uint8_t kExpectedDeviceId = 0xE5;

constexpr float kScaleGsPerLsb = 0.0039f;
constexpr size_t kBufferSize = 180;
constexpr unsigned long kSamplePeriodMs = 20;

struct Sample {
  uint32_t timeMs;
  float x;
  float y;
  float z;
};

WebServer server(80);
Sample samples[kBufferSize];
size_t sampleCount = 0;
size_t nextSampleIndex = 0;
unsigned long lastSampleMs = 0;
bool sensorReady = false;

const char kIndexHtml[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ADXL345 Lab</title>
  <style>
    :root {
      --bg: #f4efe7;
      --card: #fffdf8;
      --ink: #13212e;
      --grid: #d4c8b7;
      --x: #cf4f36;
      --y: #1d7a72;
      --z: #315fca;
      --accent: #c98d2b;
    }
    * { box-sizing: border-box; }
    body {
      margin: 0;
      font-family: "Segoe UI", Tahoma, sans-serif;
      background:
        radial-gradient(circle at top left, #efe3cf 0, transparent 26%),
        linear-gradient(180deg, #f8f3eb 0%, var(--bg) 100%);
      color: var(--ink);
    }
    main {
      max-width: 980px;
      margin: 0 auto;
      padding: 24px 18px 40px;
    }
    .hero, .card {
      background: var(--card);
      border: 1px solid #e1d6c6;
      border-radius: 18px;
      box-shadow: 0 12px 28px rgba(19, 33, 46, 0.08);
    }
    .hero { padding: 22px; margin-bottom: 18px; }
    h1 { margin: 0 0 8px; font-size: clamp(1.8rem, 4vw, 2.8rem); }
    p { line-height: 1.45; }
    .meta {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
      gap: 12px;
      margin-top: 18px;
    }
    .card { padding: 16px; }
    .label { font-size: 0.8rem; text-transform: uppercase; letter-spacing: 0.08em; color: #6e6357; }
    .value { font-size: 1.25rem; font-weight: 700; margin-top: 4px; }
    .status {
      display: inline-flex;
      align-items: center;
      gap: 8px;
      padding: 8px 12px;
      border-radius: 999px;
      background: #f1eadf;
      margin-top: 8px;
      font-weight: 600;
    }
    .dot {
      width: 10px;
      height: 10px;
      border-radius: 50%;
      background: var(--accent);
    }
    .plot {
      margin-top: 18px;
      padding: 16px;
    }
    canvas {
      width: 100%;
      height: 380px;
      background: #fff;
      border-radius: 14px;
      border: 1px solid #dfd2c1;
      display: block;
    }
    .legend {
      display: flex;
      gap: 16px;
      flex-wrap: wrap;
      margin: 12px 0 6px;
      font-weight: 600;
    }
    .legend span {
      display: inline-flex;
      align-items: center;
      gap: 8px;
    }
    .legend i {
      width: 12px;
      height: 12px;
      border-radius: 50%;
      display: inline-block;
    }
    .note {
      font-size: 0.95rem;
      color: #544c43;
      margin-top: 10px;
    }
    code {
      background: #f1eadf;
      padding: 2px 6px;
      border-radius: 6px;
    }
  </style>
</head>
<body>
  <main>
    <section class="hero">
      <h1>ADXL345 Lab</h1>
      <p>Interface didatica para observar aceleracao nos eixos X, Y e Z em tempo real. Esta pagina e servida pelo proprio ESP32-S3.</p>
      <div class="status">
        <span class="dot" id="status-dot"></span>
        <span id="status-text">Aguardando dados...</span>
      </div>
      <div class="meta">
        <div class="card">
          <div class="label">Eixo X</div>
          <div class="value" id="x-value">-- g</div>
        </div>
        <div class="card">
          <div class="label">Eixo Y</div>
          <div class="value" id="y-value">-- g</div>
        </div>
        <div class="card">
          <div class="label">Eixo Z</div>
          <div class="value" id="z-value">-- g</div>
        </div>
        <div class="card">
          <div class="label">Taxa de atualizacao</div>
          <div class="value">100 Hz no sensor</div>
        </div>
      </div>
    </section>

    <section class="card plot">
      <div class="legend">
        <span><i style="background: var(--x);"></i>X</span>
        <span><i style="background: var(--y);"></i>Y</span>
        <span><i style="background: var(--z);"></i>Z</span>
      </div>
      <canvas id="chart" width="900" height="380"></canvas>
      <p class="note">A interface atualiza automaticamente por HTTP em <code>/api/data</code>. Para uso didatico, o ESP cria a rede Wi-Fi <code>ADXL345-Lab</code>.</p>
    </section>
  </main>

  <script>
    const canvas = document.getElementById("chart");
    const ctx = canvas.getContext("2d");
    const xValue = document.getElementById("x-value");
    const yValue = document.getElementById("y-value");
    const zValue = document.getElementById("z-value");
    const statusText = document.getElementById("status-text");
    const statusDot = document.getElementById("status-dot");

    function drawGrid(width, height) {
      ctx.strokeStyle = "#e4dacd";
      ctx.lineWidth = 1;
      for (let i = 0; i <= 6; i += 1) {
        const y = (height / 6) * i;
        ctx.beginPath();
        ctx.moveTo(0, y);
        ctx.lineTo(width, y);
        ctx.stroke();
      }
      for (let i = 0; i <= 9; i += 1) {
        const x = (width / 9) * i;
        ctx.beginPath();
        ctx.moveTo(x, 0);
        ctx.lineTo(x, height);
        ctx.stroke();
      }
    }

    function drawAxisLabel(width, height) {
      ctx.fillStyle = "#6b6156";
      ctx.font = "12px Segoe UI";
      ctx.fillText("+2 g", 8, 16);
      ctx.fillText("0 g", 8, height / 2 - 4);
      ctx.fillText("-2 g", 8, height - 8);
      ctx.fillText("amostras recentes", width - 120, height - 8);
    }

    function drawSeries(values, color, width, height) {
      if (!values.length) return;
      ctx.strokeStyle = color;
      ctx.lineWidth = 2;
      ctx.beginPath();
      values.forEach((value, index) => {
        const x = (index / Math.max(values.length - 1, 1)) * width;
        const normalized = Math.max(-2, Math.min(2, value));
        const y = ((2 - normalized) / 4) * height;
        if (index === 0) {
          ctx.moveTo(x, y);
        } else {
          ctx.lineTo(x, y);
        }
      });
      ctx.stroke();
    }

    function render(data) {
      const { latest, samples, sensorReady } = data;
      statusText.textContent = sensorReady ? "Sensor conectado e transmitindo" : "Sensor nao detectado";
      statusDot.style.background = sensorReady ? "#1d7a72" : "#cf4f36";

      if (latest) {
        xValue.textContent = `${latest.x.toFixed(3)} g`;
        yValue.textContent = `${latest.y.toFixed(3)} g`;
        zValue.textContent = `${latest.z.toFixed(3)} g`;
      }

      ctx.clearRect(0, 0, canvas.width, canvas.height);
      drawGrid(canvas.width, canvas.height);
      drawAxisLabel(canvas.width, canvas.height);
      drawSeries(samples.map((point) => point.x), "#cf4f36", canvas.width, canvas.height);
      drawSeries(samples.map((point) => point.y), "#1d7a72", canvas.width, canvas.height);
      drawSeries(samples.map((point) => point.z), "#315fca", canvas.width, canvas.height);
    }

    async function update() {
      try {
        const response = await fetch("/api/data", { cache: "no-store" });
        const data = await response.json();
        render(data);
      } catch (error) {
        statusText.textContent = "Falha ao consultar o ESP32-S3";
        statusDot.style.background = "#cf4f36";
      }
    }

    update();
    setInterval(update, 200);
  </script>
</body>
</html>
)HTML";

class Adxl345 {
 public:
  bool begin() {
    const uint8_t deviceId = readRegister(kRegisterDeviceId);
    if (deviceId != kExpectedDeviceId) {
      return false;
    }

    writeRegister(kRegisterPowerCtl, 0x00);
    writeRegister(kRegisterDataFormat, 0x08);
    writeRegister(kRegisterBwRate, 0x0A);
    writeRegister(kRegisterPowerCtl, 0x08);
    return true;
  }

  bool readAcceleration(float& x, float& y, float& z) {
    Wire.beginTransmission(kAdxl345Address);
    Wire.write(kRegisterDataX0);
    if (Wire.endTransmission(false) != 0) {
      return false;
    }

    const uint8_t bytesRequested = 6;
    const uint8_t bytesRead = Wire.requestFrom(kAdxl345Address, bytesRequested);
    if (bytesRead != bytesRequested) {
      return false;
    }

    const int16_t rawX = static_cast<int16_t>(Wire.read() | (Wire.read() << 8));
    const int16_t rawY = static_cast<int16_t>(Wire.read() | (Wire.read() << 8));
    const int16_t rawZ = static_cast<int16_t>(Wire.read() | (Wire.read() << 8));

    x = rawX * kScaleGsPerLsb;
    y = rawY * kScaleGsPerLsb;
    z = rawZ * kScaleGsPerLsb;
    return true;
  }

 private:
  static void writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(kAdxl345Address);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
  }

  static uint8_t readRegister(uint8_t reg) {
    Wire.beginTransmission(kAdxl345Address);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) {
      return 0;
    }
    if (Wire.requestFrom(kAdxl345Address, static_cast<uint8_t>(1)) != 1) {
      return 0;
    }
    return Wire.read();
  }
};

Adxl345 accelerometer;

void addSample(float x, float y, float z) {
  samples[nextSampleIndex] = {millis(), x, y, z};
  nextSampleIndex = (nextSampleIndex + 1) % kBufferSize;
  if (sampleCount < kBufferSize) {
    ++sampleCount;
  }
}

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", kIndexHtml);
}

void handleApiData() {
  String json;
  json.reserve(12000);
  json += F("{\"sensorReady\":");
  json += sensorReady ? F("true") : F("false");
  json += F(",\"latest\":");

  if (sampleCount == 0) {
    json += F("null");
  } else {
    const size_t latestIndex = (nextSampleIndex + kBufferSize - 1) % kBufferSize;
    const Sample& latest = samples[latestIndex];
    json += F("{\"t\":");
    json += latest.timeMs;
    json += F(",\"x\":");
    json += String(latest.x, 4);
    json += F(",\"y\":");
    json += String(latest.y, 4);
    json += F(",\"z\":");
    json += String(latest.z, 4);
    json += '}';
  }

  json += F(",\"samples\":[");
  for (size_t i = 0; i < sampleCount; ++i) {
    const size_t index = (nextSampleIndex + kBufferSize - sampleCount + i) % kBufferSize;
    const Sample& sample = samples[index];
    if (i > 0) {
      json += ',';
    }
    json += F("{\"t\":");
    json += sample.timeMs;
    json += F(",\"x\":");
    json += String(sample.x, 4);
    json += F(",\"y\":");
    json += String(sample.y, 4);
    json += F(",\"z\":");
    json += String(sample.z, 4);
    json += '}';
  }
  json += F("]}");

  server.send(200, "application/json; charset=utf-8", json);
}

void configureAccessPoint() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(kApSsid, kApPassword);
}

void configureServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/data", HTTP_GET, handleApiData);
  server.begin();
}

void printBootInfo() {
  Serial.println();
  Serial.println(F("=== Projeto didatico ADXL345 + ESP32-S3 ==="));
  Serial.printf("Ponto de acesso: %s\n", kApSsid);
  Serial.printf("Senha Wi-Fi: %s\n", kApPassword);
  Serial.printf("IP do ESP32-S3: %s\n", WiFi.softAPIP().toString().c_str());
  Serial.printf("I2C SDA: GPIO %u | SCL: GPIO %u\n", kI2cSdaPin, kI2cSclPin);
  Serial.printf("Sensor ADXL345: %s\n", sensorReady ? "detectado" : "nao detectado");
}

void setupApp() {
  Serial.begin(115200);
  delay(1200);

  Wire.begin(kI2cSdaPin, kI2cSclPin);
  sensorReady = accelerometer.begin();

  configureAccessPoint();
  configureServer();
  printBootInfo();
}

void loopApp() {
  server.handleClient();

  const unsigned long now = millis();
  if (now - lastSampleMs < kSamplePeriodMs) {
    return;
  }
  lastSampleMs = now;

  if (!sensorReady) {
    return;
  }

  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  if (accelerometer.readAcceleration(x, y, z)) {
    addSample(x, y, z);
  }
}

}  // namespace app

void setup() {
  app::setupApp();
}

void loop() {
  app::loopApp();
}
