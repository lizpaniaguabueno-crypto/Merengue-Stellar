#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL375.h>


Adafruit_ADXL375 adxl = Adafruit_ADXL375(12345);



void iniciarADXL375(){

 if(!adxl.begin()){

   Serial.println("ADXL375 ERROR");

 }else{

   Serial.println("ADXL375 OK");

 }

}



void leerADXL375(){

 sensors_event_t event;

 adxl.getEvent(&event);


 Serial.println("--- ADXL375 ---");


 Serial.print("X: ");
 Serial.println(event.acceleration.x);


 Serial.print("Y: ");
 Serial.println(event.acceleration.y);


 Serial.print("Z: ");
 Serial.println(event.acceleration.z);

}