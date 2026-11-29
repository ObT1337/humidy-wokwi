// Demo-Firmware für die Wokwi-Simulation (das echte Board läuft mit ESPHome)
// DHT22 an GPIO4 (entspricht D2 am D1 Mini), IR-Receiver an GPIO14 (entspricht D5)

#include <DHT.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

DHT dht(4, DHT22);
IRrecv irrecv(14);
decode_results results;

void setup() {
  Serial.begin(115200);
  dht.begin();
  irrecv.enableIRIn();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) Serial.printf("Temperatur: %.1f C, Luftfeuchte: %.1f %%\n", t, h);
  else           Serial.println("DHT: keine Messung");

  if (irrecv.decode(&results)) {
    Serial.print("IR-Code: ");
    Serial.println(resultToHexidecimal(&results));
    irrecv.resume();
  }
  delay(2000);
}
