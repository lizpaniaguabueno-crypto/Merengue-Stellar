#include <TinyGPSPlus.h>

TinyGPSPlus gps;

HardwareSerial GPSserial(1);


// ========================================
// PINES GPS NEO-6M PARA T-BEAM
// ========================================

#define GPS_RX 34
#define GPS_TX 12


// ========================================
// INICIAR GPS
// ========================================

void iniciarGPS() {

  GPSserial.begin(
    9600,
    SERIAL_8N1,
    GPS_RX,
    GPS_TX
  );

  Serial.println();
  Serial.println("==============================");
  Serial.println("GPS NEO-6M INICIADO");
  Serial.println("==============================");
  Serial.print("RX GPS: ");
  Serial.println(GPS_RX);
  Serial.print("TX GPS: ");
  Serial.println(GPS_TX);
  Serial.println("Baudrate: 9600");
}


// ========================================
// ACTUALIZAR GPS
// ========================================

void actualizarGPS() {

  while (GPSserial.available() > 0) {

    char c = GPSserial.read();

    gps.encode(c);
  }
}


// ========================================
// LEER GPS
// ========================================

void leerGPS() {

  actualizarGPS();

  Serial.println();
  Serial.println("========== GPS ==========");


  // ----------------------------------------
  // ¿YA RECIBIMOS DATOS?
  // ----------------------------------------

  if (gps.location.isValid()) {

    Serial.println("GPS: POSICION VALIDA");

    Serial.print("Latitud: ");
    Serial.println(
      gps.location.lat(),
      6
    );

    Serial.print("Longitud: ");
    Serial.println(
      gps.location.lng(),
      6
    );

  } else {

    Serial.println("GPS: ESPERANDO SATELITES...");
  }


  // ----------------------------------------
  // ALTITUD
  // ----------------------------------------

  if (gps.altitude.isValid()) {

    Serial.print("Altitud: ");
    Serial.print(
      gps.altitude.meters(),
      1
    );

    Serial.println(" m");
  }


  // ----------------------------------------
  // VELOCIDAD
  // ----------------------------------------

  if (gps.speed.isValid()) {

    Serial.print("Velocidad: ");
    Serial.print(
      gps.speed.kmph(),
      1
    );

    Serial.println(" km/h");
  }


  // ----------------------------------------
  // SATELITES
  // ----------------------------------------

  if (gps.satellites.isValid()) {

    Serial.print("Satelites: ");
    Serial.println(
      gps.satellites.value()
    );
  }

  Serial.println("=========================");
}


// ========================================
// ENVIAR GPS POR LoRa
// ========================================

void enviarGPS() {

  actualizarGPS();


  // ======================================
  // TODAVIA NO HAY POSICION
  // ======================================

  if (!gps.location.isValid()) {

    Serial.println(
      "GPS: sin posicion valida"
    );

    // IMPORTANTE:
    // NO mandamos coordenadas falsas.

    return;
  }


  // ======================================
  // CREAR PAQUETE
  // ======================================

  String mensaje = "";

  mensaje += "LAT=";
  mensaje += String(
    gps.location.lat(),
    6
  );

  mensaje += ",LON=";
  mensaje += String(
    gps.location.lng(),
    6
  );


  // --------------------------------------
  // ALTITUD
  // --------------------------------------

  if (gps.altitude.isValid()) {

    mensaje += ",ALT=";
    mensaje += String(
      gps.altitude.meters(),
      1
    );
  }


  // --------------------------------------
  // VELOCIDAD
  // --------------------------------------

  if (gps.speed.isValid()) {

    mensaje += ",VEL=";
    mensaje += String(
      gps.speed.kmph(),
      1
    );
  }


  // --------------------------------------
  // SATELITES
  // --------------------------------------

  if (gps.satellites.isValid()) {

    mensaje += ",SAT=";
    mensaje += String(
      gps.satellites.value()
    );
  }


  // ======================================
  // MOSTRAR PAQUETE
  // ======================================

  Serial.println();
  Serial.println("GPS -> LoRa");

  Serial.println(mensaje);


  // ======================================
  // ENVIAR
  // ======================================

  LoRa.beginPacket();

  LoRa.print(mensaje);

  LoRa.endPacket();

  Serial.println(
    "GPS enviado correctamente"
  );
}