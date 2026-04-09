#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define BUFFER_SIZE 10  // Para números hasta 9999999999

DHT sensorDHT(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  sensorDHT.begin();
}

void loop() {
  if (Serial.available() > 0) {
    // Leer número de transacción
    char buffer[BUFFER_SIZE];
    uint8_t index = 0;
    unsigned long startTime = millis();
    
    // Esperar datos completos (con timeout de 1s)
    while ((millis() - startTime < 1000) && (index < BUFFER_SIZE - 1)) {
      if (Serial.available() > 0) {
        char c = Serial.read();
        
        if (c == '\n' || c == '\r') {  // Fin del número
          break;
        }
        
        if (isdigit(c)) {  // Solo aceptar dígitos
          buffer[index++] = c;
        }
      }
    }
    
    buffer[index] = '\0';  // Terminar cadena
    
    // Convertir a número
    long nTrans = atol(buffer);

    // Lectura del sensor
    float humedad = sensorDHT.readHumidity();
    float temperaturaC = sensorDHT.readTemperature();
    float temperaturaF = sensorDHT.readTemperature(true);

    // Verificar lecturas válidas
    if (isnan(humedad) || isnan(temperaturaC) || isnan(temperaturaF)) {
      Serial.println("Error en sensor!");
      return;
    }

    // Cálculo de sensación térmica
    float sensacionC = sensorDHT.computeHeatIndex(temperaturaC, humedad, false);
    float sensacionF = sensorDHT.computeHeatIndex(temperaturaF, humedad, true);

    // Enviar datos con número de transacción
    Serial.print(nTrans);       // Número recibido
    Serial.print(",");
    Serial.print(humedad);
    Serial.print(",");
    Serial.println(temperaturaC);
   // Salto de línea final

    delay(10); // Pequeña pausa
  }
}