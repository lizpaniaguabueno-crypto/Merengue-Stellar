#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// =====================================================
// MPU6050
// =====================================================

Adafruit_MPU6050 mpu;

// Indica si el sensor fue detectado correctamente
bool mpuActivo = false;


// =====================================================
// VARIABLES DE TELEMETRÍA
// =====================================================

// Acelerómetro
float ax = 0.0;
float ay = 0.0;
float az = 0.0;

// Giroscopio
float gx = 0.0;
float gy = 0.0;
float gz = 0.0;


// =====================================================
// INICIAR MPU6050
// =====================================================

void iniciarMPU6050() {

  Serial.println();
  Serial.println("================================");
  Serial.println("      INICIANDO MPU6050");
  Serial.println("================================");

  // Intentar detectar el MPU6050 en dirección I2C 0x68
  if (!mpu.begin(0x68, &Wire)) {

    Serial.println("ERROR: MPU6050 NO DETECTADO");

    mpuActivo = false;

    return;
  }

  // Sensor encontrado
  mpuActivo = true;

  Serial.println("MPU6050 OK");
  Serial.println("Direccion I2C: 0x68");

  // ===================================================
  // CONFIGURAR ACELEROMETRO
  // ===================================================

  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);

  // ===================================================
  // CONFIGURAR GIROSCOPIO
  // ===================================================

  mpu.setGyroRange(MPU6050_RANGE_2000_DEG);

  // ===================================================
  // FILTRO
  // ===================================================

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("Acelerometro configurado");
  Serial.println("Giroscopio configurado");
  Serial.println("MPU6050 LISTO");
  Serial.println();
}


// =====================================================
// LEER MPU6050
// =====================================================

void leerMPU6050() {

  // Si no se detectó el sensor, no intentar leerlo
  if (!mpuActivo) {

    Serial.println("MPU6050: SENSOR NO DISPONIBLE");

    return;
  }

  sensors_event_t acelerometro;
  sensors_event_t giroscopio;
  sensors_event_t temperaturaMPU;

  // Leer todos los datos del MPU6050
  mpu.getEvent(
    &acelerometro,
    &giroscopio,
    &temperaturaMPU
  );


  // ===================================================
  // GUARDAR ACELEROMETRO
  // ===================================================

  ax = acelerometro.acceleration.x;
  ay = acelerometro.acceleration.y;
  az = acelerometro.acceleration.z;


  // ===================================================
  // GUARDAR GIROSCOPIO
  // ===================================================

  gx = giroscopio.gyro.x;
  gy = giroscopio.gyro.y;
  gz = giroscopio.gyro.z;


  // ===================================================
  // MOSTRAR EN MONITOR SERIAL
  // ===================================================

  Serial.println();
  Serial.println("----------- MPU6050 -----------");

  Serial.print("AX: ");
  Serial.print(ax, 2);
  Serial.println(" m/s2");

  Serial.print("AY: ");
  Serial.print(ay, 2);
  Serial.println(" m/s2");

  Serial.print("AZ: ");
  Serial.print(az, 2);
  Serial.println(" m/s2");

  Serial.print("GX: ");
  Serial.print(gx, 2);
  Serial.println(" rad/s");

  Serial.print("GY: ");
  Serial.print(gy, 2);
  Serial.println(" rad/s");

  Serial.print("GZ: ");
  Serial.print(gz, 2);
  Serial.println(" rad/s");

  Serial.println("-------------------------------");
}


// =====================================================
// ENVIAR MPU6050 POR LoRa
// =====================================================

void enviarMPU6050() {

  // No enviar si el MPU no está disponible
  if (!mpuActivo) {

    Serial.println("MPU6050: NO SE ENVIA - SENSOR NO DISPONIBLE");

    return;
  }


  // ===================================================
  // CREAR MENSAJE
  // ===================================================

  String mensaje = "";

  mensaje += "AX=";
  mensaje += String(ax, 2);

  mensaje += ",AY=";
  mensaje += String(ay, 2);

  mensaje += ",AZ=";
  mensaje += String(az, 2);

  mensaje += ",GX=";
  mensaje += String(gx, 2);

  mensaje += ",GY=";
  mensaje += String(gy, 2);

  mensaje += ",GZ=";
  mensaje += String(gz, 2);


  // ===================================================
  // MOSTRAR MENSAJE
  // ===================================================

  Serial.println();
  Serial.println("ENVIANDO MPU6050 POR LoRa:");
  Serial.println(mensaje);


  // ===================================================
  // ENVIAR
  // ===================================================

  LoRa.beginPacket();

  LoRa.print(mensaje);

  LoRa.endPacket();


  Serial.println("MPU6050 ENVIADO");
}