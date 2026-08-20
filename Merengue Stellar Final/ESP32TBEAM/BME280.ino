#include <Adafruit_BME280.h>

Adafruit_BME280 bme;

float temperatura;
float humedad;
float presion;
float altitud;

void iniciarBME280() {

  if (!bme.begin(0x76)) {
    Serial.println("BME280 ERROR");
  } else {
    Serial.println("BME280 OK");
  }

}

 void leerBME280() {

   temperatura = bme.readTemperature();
  humedad = bme.readHumidity();
  presion = bme.readPressure() / 100.0F;
  altitud = bme.readAltitude(1013.25);

  Serial.println("--- BME280 ---");

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.println(" C");

  Serial.print("Humedad: ");
  Serial.print(humedad);
  Serial.println(" %");

  Serial.print("Presion: ");
  Serial.print(presion);
  Serial.println(" hPa");

  Serial.print("Altitud: ");
  Serial.print(altitud);
  Serial.println(" m");

}

void enviarBME280() {

  String mensaje = "";

  mensaje += "T=";
  mensaje += temperatura;
  mensaje += ",H=";
  mensaje += humedad;
  mensaje += ",P=";
  mensaje += presion;
  mensaje += ",A=";
  mensaje += altitud;

  Serial.print("Enviando BME280: ");
  Serial.println(mensaje);

  LoRa.beginPacket();
  LoRa.print(mensaje);
  LoRa.endPacket();
}