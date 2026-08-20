#include <SPI.h>
#include <LoRa.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_ADXL375.h>
#include <TinyGPSPlus.h>
#include <XPowersLib.h>

// =====================================================
// VARIABLES Y OBJETOS DEFINIDOS EN OTROS ARCHIVOS .INO
// =====================================================

extern Adafruit_MPU6050 mpu;
extern Adafruit_ADXL375 adxl;
extern TinyGPSPlus gps;
extern XPowersAXP2101 PMU;

extern float temperatura;
extern float humedad;
extern float presion;
extern float altitud;
// =====================================================
// LoRa DEL EMISOR (TTGO T-Beam / ESP32)
// IMPORTANTE: estos pines son los del modulo LoRa del T-Beam.
// NO deben mezclarse con los pines del receptor T3S3.
// =====================================================
#define LORA_SCK   5
#define LORA_MISO  19
#define LORA_MOSI  27
#define LORA_SS    18
#define LORA_RST   23
#define LORA_DIO0  26

#define LORA_FREQUENCY 915E6

void iniciarLoRa() {

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  Serial.println("Inicializando LoRa del EMISOR...");

  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("ERROR: no se pudo iniciar LoRa.");
    while (true) {
      delay(1000);
    }
  }

  // Valores iguales en emisor y receptor.
  LoRa.setTxPower(17);
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.enableCrc();

  Serial.println("LoRa EMISOR listo - 915 MHz");
}

// =====================================================
// UN SOLO PAQUETE DE TELEMETRIA
// Esto es mucho mas fiable que mandar BME, MPU, GPS y
// bateria en cuatro paquetes separados.
// =====================================================
void enviarTelemetria() {

  // Actualizamos GPS antes de construir el paquete.
  actualizarGPS();

  String mensaje = "TEL";

  // BME280
  mensaje += ",T=" + String(temperatura, 2);
  mensaje += ",H=" + String(humedad, 2);
  mensaje += ",P=" + String(presion, 2);
  mensaje += ",A=" + String(altitud, 2);

  // MPU6050
  sensors_event_t a, g, tempMPU;
  mpu.getEvent(&a, &g, &tempMPU);

  mensaje += ",AX=" + String(a.acceleration.x, 2);
  mensaje += ",AY=" + String(a.acceleration.y, 2);
  mensaje += ",AZ=" + String(a.acceleration.z, 2);
  mensaje += ",GX=" + String(g.gyro.x, 2);
  mensaje += ",GY=" + String(g.gyro.y, 2);
  mensaje += ",GZ=" + String(g.gyro.z, 2);

  // ADXL375
  sensors_event_t adxlEvent;
  adxl.getEvent(&adxlEvent);

  mensaje += ",DX=" + String(adxlEvent.acceleration.x, 2);
  mensaje += ",DY=" + String(adxlEvent.acceleration.y, 2);
  mensaje += ",DZ=" + String(adxlEvent.acceleration.z, 2);

  // GPS. Si todavia no hay fix, mandamos -- para que el
  // receptor sepa que el modulo sigue conectado pero sin fix.
  if (gps.location.isValid()) {
    mensaje += ",LAT=" + String(gps.location.lat(), 6);
    mensaje += ",LON=" + String(gps.location.lng(), 6);
  } else {
    mensaje += ",LAT=--,LON=--";
  }

  if (gps.altitude.isValid()) mensaje += ",GALT=" + String(gps.altitude.meters(), 1);
  else mensaje += ",GALT=--";

  if (gps.speed.isValid()) mensaje += ",VEL=" + String(gps.speed.kmph(), 1);
  else mensaje += ",VEL=--";

  if (gps.satellites.isValid()) mensaje += ",SAT=" + String(gps.satellites.value());
  else mensaje += ",SAT=0";

  // Bateria
  if (PMU.isBatteryConnect()) {
    float voltaje = PMU.getBattVoltage() / 1000.0;
    int porcentaje = PMU.getBatteryPercent();

    mensaje += ",BAT_V=" + String(voltaje, 2);
    mensaje += ",BAT_P=" + String(porcentaje);
  } else {
    mensaje += ",BAT_V=--,BAT_P=--";
  }

  Serial.print("TX > ");
  Serial.println(mensaje);

  LoRa.beginPacket();
  LoRa.print(mensaje);
  int resultado = LoRa.endPacket();

  if (resultado == 1) {
    Serial.println("TX OK");
  } else {
    Serial.println("TX ERROR");
  }
}
