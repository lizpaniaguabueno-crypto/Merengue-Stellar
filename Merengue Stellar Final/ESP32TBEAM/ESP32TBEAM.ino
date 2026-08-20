#include <Wire.h>
#include <XPowersLib.h>
#include <SPI.h>
#include <LoRa.h>

// =====================================================
// EMISOR MERENGUE STELLAR - VERSION CORREGIDA
// =====================================================

XPowersAXP2101 PMU;

void setup() {
  Serial.begin(115200);

  // Inicializar I2C
  Wire.begin(21, 22);

  // Inicializar sensores y módulos
  iniciarPMU();
  iniciarMPU6050();
  iniciarADXL375();
  iniciarBME280();
  iniciarGPS();
  iniciarLoRa();

  Serial.println();
  Serial.println("================================");
  Serial.println("   MERENGUE STELLAR - EMISOR");
  Serial.println("================================");
  Serial.println("Sistema listo.");
  Serial.println();
}

void loop() {

  // ===============================
  // LEER SENSORES
  // ===============================

  leerADXL375();

  // Leer el MPU6050 UNA SOLA VEZ
  // Los valores quedan guardados para enviarlos
  leerMPU6050();

  leerBME280();

  leerGPS();

  leerBateria();


  // ===============================
  // ENVIAR TELEMETRÍA
  // ===============================

  enviarBME280();

  // Enviar los mismos valores que acabamos
  // de leer del MPU6050
  enviarMPU6050();

  enviarBateria();


  // ===============================
  // GPS
  // ===============================

  actualizarGPS();

  enviarGPS();


  // ===============================
  // FIN DEL CICLO
  // ===============================

  Serial.println("====================");
  Serial.println("CICLO COMPLETO");
  Serial.println("====================");

  delay(200);
}

// =====================================================
// AXP2101 / BATERIA
// =====================================================

void iniciarPMU() {

  if (!PMU.begin(Wire, AXP2101_SLAVE_ADDRESS, 21, 22)) {

    Serial.println("ERROR: no se detecto AXP2101");

  } else {

    PMU.enableBattVoltageMeasure();
    PMU.enableBattDetection();

    Serial.println("AXP2101 OK");
  }
}

void leerBateria() {

  Serial.println("--- BATERIA ---");

  if (PMU.isBatteryConnect()) {

    float voltaje = PMU.getBattVoltage() / 1000.0;
    int porcentaje = PMU.getBatteryPercent();

    Serial.print("Voltaje: ");
    Serial.print(voltaje, 2);
    Serial.println(" V");

    Serial.print("Porcentaje: ");
    Serial.print(porcentaje);
    Serial.println(" %");

  } else {
    
    Serial.println("Bateria no detectada");
  }
}

void enviarBateria() {

  // Verificar que la batería esté conectada
  if (PMU.isBatteryConnect()) {

    // Leer los valores directamente del PMU
    float voltaje = PMU.getBattVoltage() / 1000.0;
    int porcentaje = PMU.getBatteryPercent();

    // Crear mensaje para enviar por LoRa
    String mensaje = "BAT_V=";
    mensaje += String(voltaje, 2);

    mensaje += ",BAT_P=";
    mensaje += String(porcentaje);

    // Mostrar exactamente lo que se enviará
    Serial.println("--- BATERIA ---");

    Serial.print("Voltaje: ");
    Serial.print(voltaje, 2);
    Serial.println(" V");

    Serial.print("Porcentaje: ");
    Serial.print(porcentaje);
    Serial.println(" %");

    Serial.print("Enviando bateria: ");
    Serial.println(mensaje);

    // Enviar por LoRa
    LoRa.beginPacket();
    LoRa.print(mensaje);
    LoRa.endPacket();

  } else {

    Serial.println("Bateria no detectada");
  }
}
