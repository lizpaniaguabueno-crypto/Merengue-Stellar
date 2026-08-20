#include <Wire.h>
#include <SPI.h>
#include <LoRa.h>
#include <WiFi.h>
#include <WebServer.h>
#include <XPowersLib.h>
#include <ESP32Servo.h>

Servo servo;

// Pines T3S3 V1.2
#define LORA_SCK   5
#define LORA_MISO  3
#define LORA_MOSI  6
#define LORA_SS    7
#define LORA_RST   8
#define LORA_DIO0  9


#define SERVO_PIN 2   // pon aquí el pin donde conectaste el servo


void activarServo();


XPowersAXP2101 PMU;
WebServer server(80);


// ===============================
// WIFI
// ===============================
const char* ssid = "T3S3_LORA";
const char* password = "12345678";



// ===============================
// DATOS RECIBIDOS
// ===============================

// MPU6050
String AX = "--";
String AY = "--";
String AZ = "--";
String GX = "--";
String GY = "--";
String GZ = "--";

// BMP280
String temperatura = "--";
String humedad = "--";
String presion = "--";
String altitud = "--";


// LoRa
int RSSI = 0;

// BATERIA
String bateriaVoltaje = "--";
String bateriaPorcentaje = "--";


// ===============================
// GPS
// ===============================
String gpsLatitud = "--";
String gpsLongitud = "--";
String gpsSatelites = "0";
bool gpsActivo = false;

// ===============================
// ESTADO Y ALERTAS
// ===============================
String estadoSistema = "ESPERANDO";
String mensajeSistema = "Esperando datos...";
String horaUltimaAlerta = "--:--:--";
// ===============================
// PAGINA WEB
// ===============================

void paginaWeb() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>HIDROCHALLENGE IPN 2026 - Telemetria</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    background-color: #0b0e14;
    color: #e1e6ed;
    font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
    padding: 12px;
    font-size: 13px;
  }

  .mainContainer{
    background-color: #0b0e14;
    position: relative;
    width: 100%;
    min-height: 100vh;
    box-sizing: border-box;
    padding: 10px;
  }

  .header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    background: #121824;
    padding: 20px 18px;
    border-radius: 8px;
    border: 1px solid #1f293d;
    margin-bottom: 12px;
    flex-wrap: wrap;
    gap: 10px;
  }
  .brand { display: flex; align-items: center; gap: 15px; flex-wrap: wrap; }
  .brand img { max-width: 60px; height: auto; width: 100%; }
  .brand-title h2 { font-size: 18px; color: #ffffff; letter-spacing: 0.5px; padding-bottom: 4px; }
  .brand-title p { font-size: 10px; color: #00d2ff; text-transform: uppercase; letter-spacing: 1.5px; }

  .header-info { display: flex; gap: 25px; text-align: center; }
  .info-box .label { font-size: 11px; color: #6c7d93; text-transform: uppercase; font-weight: 600; margin-bottom: 3px; }
  .info-box .val { font-size: 14px; font-weight: bold; color: #fff; }
  .badge-status { background: #052e16; color: #22c55e; border: 1px solid #15803d; padding: 3px 10px; border-radius: 4px; font-size: 11px; font-weight: bold; }

  .mission-phases {
    display: flex;
    justify-content: space-between;
    align-items: center;
    background: #121824;
    padding: 12px 10px;
    border-radius: 8px;
    border: 1px solid #1f293d;
    margin-bottom: 12px;
    overflow-x: auto;
  }

  .phase {
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 6px;
    color: #475569;
    font-size: 10.5px;
    font-weight: 600;
    text-align: center;
    min-width: 62px;
  }

  .phase.active { color: #00d2ff; }

  .phase-icon {
    width: 38px;
    height: 38px;
    border-radius: 50%;
    background: #1e293b;
    border: 1px solid #334155;
    display: flex;
    align-items: center;
    justify-content: center;
    font-size: 18px;
    line-height: 1;
  }

  .phase.active .phase-icon {
    background: #00d2ff;
    border-color: #00d2ff;
    box-shadow: 0 0 10px rgba(0,210,255,0.6);
  }

  .arrow { color: #334155; margin-bottom: 16px; font-size: 14px; }

  .grid-container {
    display: grid;
    grid-template-columns: repeat(6, 1fr);
    gap: 12px;
  }

  .col-span-1 { grid-column: span 1; }
  .col-span-2 { grid-column: span 2; }
  .col-span-3 { grid-column: span 3; }
  .col-span-4 { grid-column: span 4; }
  .col-span-6 { grid-column: span 6; }


/* ===============================
   GPS
   =============================== */

.gps-panel {
  background: #121824;
  border: 1px solid #1f293d;
  border-radius: 8px;
  padding: 16px;
  grid-column: span 3;
}

.gps-title {
  color: #94a3b8;
  font-size: 14px;
  font-weight: 700;
  margin-bottom: 14px;
}

.gps-grid {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 12px;
}

.gps-box {
  background: #1e293b;
  border: 1px solid #334155;
  border-radius: 10px;
  padding: 22px 10px;
  text-align: center;
}

.gps-label {
  color: #94a3b8;
  font-size: 14px;
  font-weight: 700;
  margin-bottom: 12px;
}

.gps-value {
  color: #ffffff;
  font-size: 24px;
  font-weight: bold;
}

/* ===============================
   ALERTAS
   =============================== */

.alert-panel {
  background: #121824;
  border: 1px solid #1f293d;
  border-radius: 8px;
  padding: 16px;
  grid-column: span 3;
}

.alert-title {
  color: #94a3b8;
  font-size: 14px;
  font-weight: 700;
  margin-bottom: 12px;
}

.alert-table {
  width: 100%;
  border-collapse: collapse;
}

.alert-table th {
  text-align: left;
  color: #94a3b8;
  font-size: 11px;
  padding: 10px 8px;
  border-bottom: 1px solid #334155;
}

.alert-table td {
  color: #e2e8f0;
  font-size: 12px;
  padding: 10px 8px;
  border-bottom: 1px solid #1f2937;
}

.alert-ok {
  color: #22c55e !important;
  font-weight: bold;
}

.alert-warning {
  color: #f59e0b !important;
  font-weight: bold;
}

.alert-danger {
  color: #ef4444 !important;
  font-weight: bold;
}

@media (max-width: 900px) {
  .gps-panel,
  .alert-panel {
    grid-column: span 6;
  }

  .gps-grid {
    grid-template-columns: 1fr;
  }
}

  .card {
    background: #121824;
    border: 1px solid #1f293d;
    border-radius: 8px;
    padding: 12px;
    display: flex;
    flex-direction: column;
    justify-content: space-between;
    min-width: 0;
  }
  .card-header { font-size: 13px; font-weight: 700; color: #94a3b8; text-transform: uppercase; margin-bottom: 8px; display: flex; align-items: center; gap: 6px; }
  .card-value { font-size: 22px; font-weight: bold; color: #ffffff; }
  .card-unit { font-size: 11px; color: #00d2ff; margin-left: 4px; font-weight: normal; }
  .card-sub { font-size: 10px; color: #7c8ba1; margin-top: 4px; }

  .chart-box {
    position: relative;
    width: 100%;
    height: 65px;
    margin-top: 6px;
  }
  .chart-box canvas { width: 100%; height: 100%; display: block; }

  .contenedorHorizontal {
    display: grid;
    grid-template-columns: repeat(3, 1fr);
    gap: 10px;
    width: 100%;
    box-sizing: border-box;
    padding-top: 4px;
  }

  .cuadroDato {
    background-color: #1e293b;
    border: 1px solid #334155;
    border-radius: 8px;
    padding: 12px 8px;
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
  }

  .cuadro-titulo { font-size: 12px; font-weight: 700; color: #94a3b8; margin-bottom: 4px; }
  .cuadro-valor { font-size: 20px; font-weight: 800; color: #ffffff; }
  .cuadro-unidad { font-size: 10px; color: #00d2ff; margin-top: 2px; }

  .data-list { display: flex; flex-direction: column; gap: 6px; }
  .data-item { display: flex; justify-content: space-between; padding:10px 8px; background: #0b0e14; border-radius: 7px; font-size: 11px; border: 1px solid #00d2ff;}
  .data-label { color: #64748b; font-size: 12px; }
  .data-val { font-weight: bold; color: #00d2ff; }

  .footer { margin-top: 12px; display: flex; flex-wrap: wrap; justify-content: space-between; gap: 6px; font-size: 10px; font-weight: bold; color: #666a6f; padding: 4px 8px; }

  @media (max-width: 900px) {
    .grid-container { grid-template-columns: repeat(2, 1fr); }
    .col-span-1, .col-span-2, .col-span-3, .col-span-4 { grid-column: span 2; }
    .header-info { display: none; }
  }
</style>
</head>
<body>

<div class="mainContainer">

  <div class="header">
    <div class="brand">
      <img src="data:image/png;base64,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" alt="Logo Merengue Estelar">
      <img src="data:image/png;base64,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" alt="Logo Hidrochallenge">
      <div class="brand-title">
        <h2>HIDROCHALLENGE IPN 2026</h2>
        <p>Estacion Terrena - Telemetria en Tiempo Real</p>
      </div>
    </div>
    <div class="header-info">
      <div class="info-box">
        <div class="label">Tiempo de Mision</div>
        <div class="val" id="time">00:00:00</div>
      </div>




      <div class="info-box">
        <div class="label">Estado General</div>
        <div class="val"><span class="badge-status">EN VUELO</span></div>
      </div>
      <div class="info-box">
        <div class="label">Conexion</div>
        <div class="val" style="color: #22c55e;">LoRa 915 MHz &#9679;</div>
      </div>
    </div>
  </div>

  <!-- FASES DE MISION -->
  <div class="mission-phases">
    <div class="phase">
      <div class="phase-icon">&#128205;</div>
      <span>Pre-Lanzamiento</span>
    </div>
    <span class="arrow">&#8250;</span>

    <div class="phase">
      <div class="phase-icon">&#128640;</div>
      <span>Despegue</span>
    </div>
    <span class="arrow">&#8250;</span>

    <div class="phase active" id="fase-ascenso">
      <div class="phase-icon">&#11014;&#65039;</div>
      <span>Ascenso</span>
    </div>
    <span class="arrow">&#8250;</span>

    <div class="phase">
      <div class="phase-icon">&#128268;</div>
      <span>Separacion Etapa</span>
    </div>
    <span class="arrow">&#8250;</span>

    <div class="phase">
      <div class="phase-icon">&#9729;&#65039;</div>
      <span>Apogeo</span>
    </div>
    <span class="arrow">&#8250;</span>

    <div class="phase">
      <div class="phase-icon">&#11015;&#65039;</div>
      <span>Descenso</span>
    </div>
    <span class="arrow">&#8250;</span>

    <div class="phase">
      <div class="phase-icon">&#128225;</div>
      <span>Recuperacion</span>
    </div>
  </div>

  <!-- LAYOUT GRID -->
  <div class="grid-container">

    <div class="card col-span-1">
      <div class="card-header">Altitud</div>
      <div>
        <span class="card-value" id="A">--</span><span class="card-unit">m</span>
        <div class="card-sub" id="sub_A">Max: -- | Min: -- | Prom: --</div>
      </div>
      <div class="chart-box"><canvas id="chartAltitud"></canvas></div>
    </div>

    <div class="card col-span-1">
      <div class="card-header">Velocidad Vertical</div>
      <div>
        
        <span class="card-value" id="vel_val">0.00</span><span class="card-unit">m/s</span>
        <div class="card-sub" id="sub_vel">Max: -- | Min: -- | Prom: --</div>
      </div>
      <div class="chart-box"><canvas id="chartVelocidad"></canvas></div>
    </div>

    <div class="card col-span-1">
      <div class="card-header">Aceleracion (MPU)</div>
      <div>
        <span class="card-value" id="AX_val">--</span><span class="card-unit">m/s²</span>
        <div class="card-sub" id="sub_AX">Max: -- | Min: -- | Prom: --</div>
      </div>
      <div class="chart-box"><canvas id="chartAcel"></canvas></div>
    </div>

    <div class="card col-span-1">
      <div class="card-header">Presion</div>
      <div>
        <span class="card-value" id="P">--</span><span class="card-unit">hPa</span>
        <div class="card-sub" id="sub_P">Max: -- | Min: -- | Prom: --</div>
      </div>
      <div class="chart-box"><canvas id="chartPresion"></canvas></div>
    </div>

    <div class="card col-span-1">
      <div class="card-header">Temperatura</div>
      <div>
        <span class="card-value" id="T">--</span><span class="card-unit">C</span>
        <div class="card-sub" id="sub_T">Max: -- | Min: -- | Prom: --</div>
      </div>
      <div class="chart-box"><canvas id="chartTemp"></canvas></div>
    </div>

    <div class="card col-span-1">
      <div class="card-header">Humedad</div>
      <div>
        <span class="card-value" id="H">--</span><span class="card-unit">%</span>
        <div class="card-sub" id="sub_H">Max: -- | Min: -- | Prom: --</div>
      </div>
      <div class="chart-box"><canvas id="chartHum"></canvas></div>
    </div>

    <!-- MPU6050 ACELEROMETRO -->
    <div class="card col-span-2">
      <div class="card-header">&#128202; Acelerometro</div>
      <div class="contenedorHorizontal">
        <div class="cuadroDato">
          <div class="cuadro-titulo">AX</div>
          <div class="cuadro-valor" id="val_AX">0.00</div>
          <div class="cuadro-unidad">m/s2</div>
        </div>
        <div class="cuadroDato">
          <div class="cuadro-titulo">AY</div>
          <div class="cuadro-valor" id="val_AY">0.00</div>
          <div class="cuadro-unidad">m/s2</div>
        </div>
        <div class="cuadroDato">
          <div class="cuadro-titulo">AZ</div>
          <div class="cuadro-valor" id="val_AZ">0.00</div>
          <div class="cuadro-unidad">m/s2</div>
        </div>
      </div>
    </div>

    <!-- MPU6050 GIROSCOPIO -->
    <div class="card col-span-2">
      <div class="card-header">&#128260; Giroscopio</div>
      <div class="contenedorHorizontal">
        <div class="cuadroDato">
          <div class="cuadro-titulo">GX</div>
          <div class="cuadro-valor" id="val_GX">0.00</div>
          <div class="cuadro-unidad">deg/s</div>
        </div>
        <div class="cuadroDato">
          <div class="cuadro-titulo">GY</div>
          <div class="cuadro-valor" id="val_GY">0.00</div>
          <div class="cuadro-unidad">deg/s</div>
        </div>
        <div class="cuadroDato">
          <div class="cuadro-titulo">GZ</div>
          <div class="cuadro-valor" id="val_GZ">0.00</div>
          <div class="cuadro-unidad">deg/s</div>
        </div>
      </div>
    </div>

    <!-- TELEMETRIA -->
    <div class="card col-span-2">
      <div class="card-header">Telemetria En Vivo</div>
      <div class="data-list">
        <div class="data-item"><span class="data-label">RSSI:</span><span class="data-val" id="RSSI">-- dBm</span></div>
        <div class="data-item">
         <span class="data-label">Bateria:</span>
         <span class="data-val" id="bateria">-- V / -- %</span>
       </div>
      </div>
    </div>

    <!-- MÓDULO GPS -->
    <!-- ===============================
     GPS ÚNICO
     =============================== -->

<div class="gps-panel">

  <div class="gps-title">
    🛰️ GPS
  </div>

  <div class="gps-grid">

    <div class="gps-box">
      <div class="gps-label">Latitud</div>
      <div class="gps-value" id="val_LAT">--</div>
    </div>

    <div class="gps-box">
      <div class="gps-label">Longitud</div>
      <div class="gps-value" id="val_LON">--</div>
    </div>

    <div class="gps-box">
      <div class="gps-label">Satélites</div>
      <div class="gps-value" id="val_SATS">0</div>
    </div>

  </div>

</div>


<!-- ===============================
     ALERTAS
     =============================== -->

<div class="alert-panel">

  <div class="alert-title">
    ⚠️ ALERTAS Y ESTADO DEL SISTEMA
  </div>

  <table class="alert-table">

    <thead>
      <tr>
        <th>HORA</th>
        <th>ESTADO</th>
        <th>MENSAJE</th>
      </tr>
    </thead>

    <tbody id="tablaAlertas">

      <tr>
        <td>--:--:--</td>
        <td class="alert-ok">✓ OK</td>
        <td>Sistema iniciado correctamente</td>
      </tr>

      <tr>
        <td>--:--:--</td>
        <td class="alert-ok">✓ OK</td>
        <td>Enlace LoRa establecido</td>
      </tr>

      <tr id="alertaGPS">
        <td>--:--:--</td>
        <td class="alert-warning">⚠ ADVERTENCIA</td>
        <td>Esperando datos del GPS</td>
      </tr>

      <tr id="alertaTelemetria">
        <td>--:--:--</td>
        <td class="alert-ok">✓ OK</td>
        <td>Telemetría nominal</td>
      </tr>

    </tbody>

  </table>

</div>

  </div>

  <div class="footer">
    <span>EQUIPO: <span style="color: rgb(0, 217, 255);">MERENGUE STELLAR</span></span>
    <span>CATEGORIA: 1 - COHETE MULTIETAPA HIDROPROPULSADO</span>
    <span>&#127760; MISION: NUEVOS HORIZONTES</span>
  </div>
</div>

<script>

// ===================================================
// SERVO - ACTIVACION CON ESPACIO
// ===================================================

let servoActivado = false;

document.addEventListener("keydown", function(event) {

  // Solo barra espaciadora
  if (event.code !== "Space") {
    return;
  }

  // Evitar desplazamiento de la página
  event.preventDefault();

  // Solo una activación
  if (servoActivado) {
    console.log("SERVO YA FUE ACTIVADO");
    return;
  }

  servoActivado = true;

  console.log("ACTIVANDO SERVO: 20 -> 120");

  fetch("/servo", {
    method: "GET",
    cache: "no-store"
  })

  .then(response => response.text())

  .then(data => {
    console.log("SERVO:", data);
  })

  .catch(error => {

    console.error("ERROR SERVO:", error);

    // Permitir reintentar si la orden no llegó
    servoActivado = false;
  });

});

// ===================================================
// MINI GRAFICA EN CANVAS (sin librerias externas)
// ===================================================
class MiniChart {
  constructor(canvasId, color) {
    this.canvas = document.getElementById(canvasId);
    this.ctx = this.canvas.getContext('2d');
    this.color = color;
    this.data = [];
    this.maxPuntos = 30;
    this.resize();
    window.addEventListener('resize', () => this.resize());
  }
  resize() {
    const dpr = window.devicePixelRatio || 1;
    const rect = this.canvas.getBoundingClientRect();
    this.canvas.width = Math.max(rect.width, 1) * dpr;
    this.canvas.height = Math.max(rect.height, 1) * dpr;
    this.ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    this.w = rect.width;
    this.h = rect.height;
    this.draw();
  }
  push(valor) {
    const num = parseFloat(valor);
    if (isNaN(num)) return;
    this.data.push(num);
    if (this.data.length > this.maxPuntos) this.data.shift();
    this.draw();
  }
  draw() {
    const ctx = this.ctx;
    ctx.clearRect(0, 0, this.w, this.h);
    if (this.data.length < 2 || this.w === 0) return;

    const min = Math.min(...this.data);
    const max = Math.max(...this.data);
    const range = (max - min) || 1;
    const stepX = this.w / (this.maxPuntos - 1);
    const offset = this.maxPuntos - this.data.length;
    const y = (v) => this.h - ((v - min) / range) * (this.h - 6) - 3;

    ctx.beginPath();
    this.data.forEach((v, i) => {
      const x = (offset + i) * stepX;
      if (i === 0) ctx.moveTo(x, y(v)); else ctx.lineTo(x, y(v));
    });
    ctx.lineTo((offset + this.data.length - 1) * stepX, this.h);
    ctx.lineTo(offset * stepX, this.h);
    ctx.closePath();
    ctx.fillStyle = this.color + '26';
    ctx.fill();

    ctx.beginPath();
    this.data.forEach((v, i) => {
      const x = (offset + i) * stepX;
      if (i === 0) ctx.moveTo(x, y(v)); else ctx.lineTo(x, y(v));
    });
    ctx.strokeStyle = this.color;
    ctx.lineWidth = 1.6;
    ctx.stroke();
  }
}

// ===================================================
// ESTADISTICAS: MAXIMO, MINIMO, PROMEDIO
// ===================================================
class Estadistica {
  constructor(elId, decimales = 1) {
    this.el = document.getElementById(elId);
    this.max = -Infinity;
    this.min = Infinity;
    this.suma = 0;
    this.n = 0;
    this.dec = decimales;
  }
  push(valor) {
    const num = parseFloat(valor);
    if (isNaN(num)) return;
    if (num > this.max) this.max = num;
    if (num < this.min) this.min = num;
    this.suma += num;
    this.n++;
    if (this.el) {
      const prom = this.suma / this.n;
      this.el.innerText =
        `Max: ${this.max.toFixed(this.dec)} | Min: ${this.min.toFixed(this.dec)} | Prom: ${prom.toFixed(this.dec)}`;
    }
  }
}

// Graficas
const chartAlt  = new MiniChart('chartAltitud',   '#00d2ff');
const chartVel  = new MiniChart('chartVelocidad', '#22c55e');
const chartAcel = new MiniChart('chartAcel',      '#a855f7');
const chartPres = new MiniChart('chartPresion',   '#eab308');
const chartTemp = new MiniChart('chartTemp',      '#ef4444');
const chartHum  = new MiniChart('chartHum',       '#38bdf8');

// Estadisticas
const statAlt  = new Estadistica('sub_A', 1);
const statVel  = new Estadistica('sub_vel', 2);
const statAcel = new Estadistica('sub_AX', 2);
const statPres = new Estadistica('sub_P', 1);
const statTemp = new Estadistica('sub_T', 1);
const statHum  = new Estadistica('sub_H', 1);

// Velocidad vertical = derivada de la altitud en el tiempo
let lastAlt = null;
let lastTime = null;
function actualizarVelocidad(altStr) {
  const alt = parseFloat(altStr);
  const now = Date.now();
  if (isNaN(alt)) return;
  if (lastAlt !== null) {
    const dt = (now - lastTime) / 1000;
    if (dt > 0.05) {
      const vel = (alt - lastAlt) / dt;
      document.getElementById("vel_val").innerText = vel.toFixed(2);
      chartVel.push(vel);
      statVel.push(vel);
      lastAlt = alt;
      lastTime = now;
    }
  } else {
    lastAlt = alt;
    lastTime = now;
  }
}

function obtenerHora() {

  const ahora = new Date();

  return ahora.toLocaleTimeString('es-DO', {
    hour: '2-digit',
    minute: '2-digit',
    second: '2-digit'
  });

}


// ===================================================
// ACTUALIZAR TODOS LOS DATOS DE LA PAGINA
// ===================================================

function actualizarDatos() {

  fetch('/datos')

    .then(response => response.json())

    .then(data => {

      // =================================================
      // ACELEROMETRO MPU6050
      // =================================================

      if (data.AX !== undefined) {

        document.getElementById("val_AX").innerText = data.AX;

        const axPrincipal = document.getElementById("AX_val");

        if (axPrincipal) {
          axPrincipal.innerText = data.AX;
        }

        chartAcel.push(data.AX);
        statAcel.push(data.AX);
      }


      if (data.AY !== undefined) {
        document.getElementById("val_AY").innerText = data.AY;
      }


      if (data.AZ !== undefined) {
        document.getElementById("val_AZ").innerText = data.AZ;
      }


      // =================================================
      // GIROSCOPIO MPU6050
      // =================================================

      if (data.GX !== undefined) {
        document.getElementById("val_GX").innerText = data.GX;
      }

      if (data.GY !== undefined) {
        document.getElementById("val_GY").innerText = data.GY;
      }

      if (data.GZ !== undefined) {
        document.getElementById("val_GZ").innerText = data.GZ;
      }


      // =================================================
      // BME280
      // =================================================

      if (data.T !== undefined) {

        document.getElementById("T").innerText = data.T;

        chartTemp.push(data.T);
        statTemp.push(data.T);
      }


      if (data.H !== undefined) {

        document.getElementById("H").innerText = data.H;

        chartHum.push(data.H);
        statHum.push(data.H);
      }


      if (data.P !== undefined) {

        document.getElementById("P").innerText = data.P;

        chartPres.push(data.P);
        statPres.push(data.P);
      }


      if (data.A !== undefined) {

        document.getElementById("A").innerText = data.A;

        chartAlt.push(data.A);
        statAlt.push(data.A);

        actualizarVelocidad(data.A);
      }


      // =================================================
      // RSSI LoRa
      // =================================================

      if (data.RSSI !== undefined) {

        const rssi = document.getElementById("RSSI");

        if (rssi) {
          rssi.innerText = data.RSSI + " dBm";
        }
      }


      // =================================================
      // BATERIA
      // =================================================

      if (
        data.BAT_V !== undefined &&
        data.BAT_P !== undefined
      ) {

        const bateria = document.getElementById("bateria");

        if (bateria) {

          bateria.innerText =
            data.BAT_V + " V / " + data.BAT_P + "%";
        }
      }


      // =================================================
      // GPS
      // =================================================

      if (data.LAT !== undefined) {

        const lat = document.getElementById("val_LAT");

        if (lat) {
          lat.innerText = data.LAT;
        }
      }


      if (data.LON !== undefined) {

        const lon = document.getElementById("val_LON");

        if (lon) {
          lon.innerText = data.LON;
        }
      }


      if (data.SATS !== undefined) {

        const sats = document.getElementById("val_SATS");

        if (sats) {
          sats.innerText = data.SATS;
        }

      } else if (data.SAT !== undefined) {

        const sats = document.getElementById("val_SATS");

        if (sats) {
          sats.innerText = data.SAT;
        }
      }


      // =================================================
      // ALERTA GPS
      // =================================================

      const alertaGPS =
        document.getElementById("alertaGPS");


      if (alertaGPS) {

        const gpsValido =
          data.LAT !== undefined &&
          data.LON !== undefined &&
          data.LAT !== "--" &&
          data.LON !== "--" &&
          data.LAT !== "0" &&
          data.LON !== "0";


        if (gpsValido) {

          alertaGPS.innerHTML = `
            <td>${obtenerHora()}</td>
            <td class="alert-ok">✓ OK</td>
            <td>GPS con posición válida</td>
          `;

        } else {

          alertaGPS.innerHTML = `
            <td>${obtenerHora()}</td>
            <td class="alert-warning">⚠ ADVERTENCIA</td>
            <td>Esperando datos del GPS</td>
          `;
        }
      }


      // =================================================
      // ALERTA DE TELEMETRIA
      // =================================================

      const alertaTelemetria =
        document.getElementById("alertaTelemetria");


      if (alertaTelemetria) {

        const telemetriaValida =
          data.T !== undefined &&
          data.A !== undefined &&
          data.AX !== undefined &&
          data.GX !== undefined;


        if (telemetriaValida) {

          alertaTelemetria.innerHTML = `
            <td>${obtenerHora()}</td>
            <td class="alert-ok">✓ OK</td>
            <td>Telemetría nominal</td>
          `;

        } else {

          alertaTelemetria.innerHTML = `
            <td>${obtenerHora()}</td>
            <td class="alert-warning">⚠ ADVERTENCIA</td>
            <td>Esperando telemetría</td>
          `;
        }
      }

    })

    .catch(error => {

      console.error(
        "Error obteniendo telemetría:",
        error
      );

    });
}

// ===================================================
// HORA REAL PARA LAS ALERTAS
// ===================================================

function obtenerHora() {

  const ahora = new Date();

  return ahora.toLocaleTimeString('es-DO', {
    hour: '2-digit',
    minute: '2-digit',
    second: '2-digit',
    hour12: false
  });
}


// ===================================================
// TIEMPO DE MISION
// Empieza en 00:00:00 al abrir la pagina
// ===================================================

const inicioMision = Date.now();

function actualizarTiempoMision() {

  const tiempo =
    Math.floor((Date.now() - inicioMision) / 1000);

  const horas =
    Math.floor(tiempo / 3600)
      .toString()
      .padStart(2, '0');

  const minutos =
    Math.floor((tiempo % 3600) / 60)
      .toString()
      .padStart(2, '0');

  const segundos =
    (tiempo % 60)
      .toString()
      .padStart(2, '0');

  const elemento =
    document.getElementById("time");

  if (elemento) {
    elemento.innerText =
      `${horas}:${minutos}:${segundos}`;
  }
}


// Mostrar inmediatamente
actualizarTiempoMision();


// Actualizar cada segundo
setInterval(actualizarTiempoMision, 1000);


// ===================================================
// ACTUALIZACION DE TELEMETRIA
// ===================================================

setInterval(actualizarDatos, 100);

actualizarDatos();


</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}


// ===============================
// LOGOS SERVIDOS COMO ARCHIVOS APARTE
// (asi el HTML pesa menos y los logos se guardan
//  en la memoria flash del ESP32, no en cada carga)
// ===============================

// Pega aqui tus bytes base64 -> binarios si decides usar PROGMEM,
// o mas facil: sube estos PNG a SPIFFS/LittleFS y sirvelos con
// server.serveStatic("/logo1.png", LittleFS, "/logo1.png");
// Mientras tanto, si prefieres seguir usando base64 dentro del HTML
// (mas simple, sin SPIFFS), dime y te devuelvo esta version con
// las 2 imagenes embebidas otra vez dentro del <img src="data:...">.


// ===============================
// DATOS PARA LA PAGINA (JSON)
// ===============================
// ===============================
// ENVIAR DATOS A LA PAGINA WEB
// ===============================

void enviarDatos() {

Serial.println("=== ENVIANDO A LA PAGINA ===");
Serial.println("AX = " + AX);
Serial.println("AY = " + AY);
Serial.println("AZ = " + AZ);
Serial.println("GX = " + GX);
Serial.println("GY = " + GY);
Serial.println("GZ = " + GZ);

  String json = "{";

  // ===============================
  // MPU6050
  // ===============================

  json += "\"AX\":\"" + AX + "\",";
  json += "\"AY\":\"" + AY + "\",";
  json += "\"AZ\":\"" + AZ + "\",";

  json += "\"GX\":\"" + GX + "\",";
  json += "\"GY\":\"" + GY + "\",";
  json += "\"GZ\":\"" + GZ + "\",";


  // ===============================
  // BME280
  // ===============================

  json += "\"T\":\"" + temperatura + "\",";
  json += "\"H\":\"" + humedad + "\",";
  json += "\"P\":\"" + presion + "\",";
  json += "\"A\":\"" + altitud + "\",";


  // ===============================
  // LoRa
  // ===============================

  json += "\"RSSI\":\"" + String(RSSI) + "\",";


  // ===============================
  // BATERIA
  // ===============================

  json += "\"BAT_V\":\"" + bateriaVoltaje + "\",";
  json += "\"BAT_P\":\"" + bateriaPorcentaje + "\",";


 
// ===============================
// GPS
// ===============================

json += "\"LAT\":\"" + gpsLatitud + "\",";
json += "\"LON\":\"" + gpsLongitud + "\",";
json += "\"SAT\":\"" + gpsSatelites + "\",";
json += "\"SATS\":\"" + gpsSatelites + "\",";

// Estado GPS
json += "\"GPS\":\"";

if (gpsActivo) {
  json += "ACTIVO";
} else {
  json += "SIN GPS";
}

json += "\"";

  // ===============================
  // CERRAR JSON
  // ===============================

  json += "}";


  // Mostrar JSON en monitor serial
  Serial.println("JSON enviado a pagina:");
  Serial.println(json);


  // Enviar respuesta
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "0");

  server.send(200, "application/json", json);
}


// ===============================
// LOGOS SERVIDOS COMO ARCHIVOS APARTE
// (asi el HTML pesa menos y los logos se guardan
//  en la memoria flash del ESP32, no en cada carga)
// ===============================

// Pega aqui tus bytes base64 -> binarios si decides usar PROGMEM,
// o mas facil: sube estos PNG a SPIFFS/LittleFS y sirvelos con
// server.serveStatic("/logo1.png", LittleFS, "/logo1.png");
// Mientras tanto, si prefieres seguir usando base64 dentro del HTML
// (mas simple, sin SPIFFS), dime y te devuelvo esta version con
// las 2 imagenes embebidas otra vez dentro del <img src="data:...">.


// ===============================
// EXTRAER DATOS (PARSER)
// ===============================

String extraerDato(String mensaje, String nombre) {

  int inicio = mensaje.indexOf(nombre);

  if (inicio == -1) {
    return "--";
  }

  inicio += nombre.length();

  int fin = mensaje.indexOf(",", inicio);

  if (fin == -1) {
    fin = mensaje.length();
  }

  String valor = mensaje.substring(inicio, fin);
  valor.trim();

  return valor;
}


// ===============================
// SETUP
// ===============================

void setup() {

  
  Serial.begin(115200);

  SPI.begin(
    LORA_SCK,
    LORA_MISO,
    LORA_MOSI,
    LORA_SS
  );

  LoRa.setPins(
    LORA_SS,
    LORA_RST,
    LORA_DIO0
  );

  Serial.println("Inicializando...");

  if (!LoRa.begin(915E6)) {
    Serial.println("Fallo al iniciar LoRa");
    while (1);
  }

  Serial.println("Esperando mensajes...");

  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("======================");
  Serial.println("RED WIFI CREADA");
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("======================");

  server.on("/", paginaWeb);
  server.on("/datos", enviarDatos);
  server.on("/servo", HTTP_GET, activarServo);

  server.begin();

  Serial.println("Servidor web iniciado");
}


// ===============================
// LOOP PRINCIPAL
// ===============================

// ===============================
// LOOP PRINCIPAL
// ===============================

void activarServo() {

  Serial.println("==============================");
  Serial.println("ORDEN SERVO RECIBIDA");
  Serial.println("INICIANDO 10 CICLOS");
  Serial.println("==============================");

  for (int i = 0; i < 10; i++) {

    Serial.print("CICLO ");
    Serial.print(i + 1);
    Serial.println(" / 10");

    // Ir a 20 grados
    servo.write(20);
    delay(500);

    // Ir a 120 grados
    servo.write(120);
    delay(500);
  }

  // Regresar a 20 grados al terminar
  servo.write(20);

  Serial.println("==============================");
  Serial.println("10 CICLOS COMPLETADOS");
  Serial.println("SERVO EN 20 GRADOS");
  Serial.println("==============================");

  server.send(
    200,
    "text/plain",
    "SERVO: 10 CICLOS COMPLETADOS"
  );
}

void loop() {

  // Mantener funcionando el servidor web
  server.handleClient();

  // Revisar si llegó un paquete LoRa
  int packetSize = LoRa.parsePacket();

  if (packetSize) {

    String mensaje = "";

    // Leer TODO el paquete recibido
    while (LoRa.available()) {
      mensaje += (char)LoRa.read();
    }

    mensaje.trim();

    // Guardar intensidad de señal
    RSSI = LoRa.packetRssi();

    Serial.println();
    Serial.println("================================");
    Serial.println("       PAQUETE LoRa RECIBIDO");
    Serial.println("================================");
    Serial.println(mensaje);
    Serial.print("RSSI: ");
    Serial.print(RSSI);
    Serial.println(" dBm");
    Serial.println();

    // ==========================================
    // BME280
    // ==========================================

    if (mensaje.indexOf("T=") >= 0) {
      temperatura = extraerDato(mensaje, "T=");
    }

    if (mensaje.indexOf("H=") >= 0) {
      humedad = extraerDato(mensaje, "H=");
    }

    if (mensaje.indexOf("P=") >= 0) {
      presion = extraerDato(mensaje, "P=");
    }

    if (mensaje.indexOf("A=") >= 0) {
      altitud = extraerDato(mensaje, "A=");
    }


    // ==========================================
    // MPU6050
    // ==========================================

    if (mensaje.indexOf("AX=") >= 0) {
      AX = extraerDato(mensaje, "AX=");
    }

    if (mensaje.indexOf("AY=") >= 0) {
      AY = extraerDato(mensaje, "AY=");
    }

    if (mensaje.indexOf("AZ=") >= 0) {
      AZ = extraerDato(mensaje, "AZ=");
    }

    if (mensaje.indexOf("GX=") >= 0) {
      GX = extraerDato(mensaje, "GX=");
    }

    if (mensaje.indexOf("GY=") >= 0) {
      GY = extraerDato(mensaje, "GY=");
    }

    if (mensaje.indexOf("GZ=") >= 0) {
      GZ = extraerDato(mensaje, "GZ=");
    }


    // ==========================================
    // GPS
    // ==========================================

    if (mensaje.indexOf("LAT=") >= 0) {

      gpsLatitud = extraerDato(mensaje, "LAT=");

      // El emisor puede utilizar LON=
      if (mensaje.indexOf("LON=") >= 0) {
        gpsLongitud = extraerDato(mensaje, "LON=");
      }

      // También aceptamos LNG= por compatibilidad
      else if (mensaje.indexOf("LNG=") >= 0) {
        gpsLongitud = extraerDato(mensaje, "LNG=");
      }

      // Satélites
      if (mensaje.indexOf("SAT=") >= 0) {
        gpsSatelites = extraerDato(mensaje, "SAT=");
      }

      else if (mensaje.indexOf("SATS=") >= 0) {
        gpsSatelites = extraerDato(mensaje, "SATS=");
      }

      // Comprobar posición válida
      if (gpsLatitud != "--" &&
          gpsLongitud != "--" &&
          gpsLatitud != "0" &&
          gpsLongitud != "0" &&
          gpsLatitud.length() > 0 &&
          gpsLongitud.length() > 0) {

        gpsActivo = true;

        Serial.println("GPS RECIBIDO");
        Serial.print("Latitud: ");
        Serial.println(gpsLatitud);

        Serial.print("Longitud: ");
        Serial.println(gpsLongitud);

        Serial.print("Satelites: ");
        Serial.println(gpsSatelites);

      } else {

        gpsActivo = false;
      }
    }


    // ==========================================
    // BATERIA
    // ==========================================

    if (mensaje.indexOf("BAT_V=") >= 0) {
      bateriaVoltaje = extraerDato(mensaje, "BAT_V=");
    }

    if (mensaje.indexOf("BAT_P=") >= 0) {
      bateriaPorcentaje = extraerDato(mensaje, "BAT_P=");
    }


    // ==========================================
    // MOSTRAR DATOS RECIBIDOS
    // ==========================================

    Serial.println();
    Serial.println("========== DATOS ACTUALIZADOS ==========");

    Serial.print("Temperatura: ");
    Serial.println(temperatura);

    Serial.print("Humedad: ");
    Serial.println(humedad);

    Serial.print("Presion: ");
    Serial.println(presion);

    Serial.print("Altitud: ");
    Serial.println(altitud);

    Serial.print("AX: ");
    Serial.println(AX);

    Serial.print("AY: ");
    Serial.println(AY);

    Serial.print("AZ: ");
    Serial.println(AZ);

    Serial.print("GX: ");
    Serial.println(GX);

    Serial.print("GY: ");
    Serial.println(GY);

    Serial.print("GZ: ");
    Serial.println(GZ);

    Serial.print("GPS Latitud: ");
    Serial.println(gpsLatitud);

    Serial.print("GPS Longitud: ");
    Serial.println(gpsLongitud);

    Serial.print("GPS Satelites: ");
    Serial.println(gpsSatelites);

    Serial.print("Bateria: ");
    Serial.print(bateriaVoltaje);
    Serial.print(" V / ");
    Serial.print(bateriaPorcentaje);
    Serial.println(" %");

    Serial.print("RSSI: ");
    Serial.print(RSSI);
    Serial.println(" dBm");

    Serial.println("=========================================");
  }
}