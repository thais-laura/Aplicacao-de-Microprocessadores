#include "DHTesp.h"     // Biblioteca para o sensor digital de umidade e temperatura (DHT)
const int LED_PIN = 22; // Pino do led
const int PIR_PIN = 13; // Pino do sensor de movimento infravermelho passivo (PIR)
const int DHT_PIN = 15; // Pino do sensor DHT

DHTesp dhtSensor;
/*Utiliza o atributo IRAM_ATTR para ter certeza que a funçãoo
será armazenada na RAM interna do microcontrolador e não
na memória flash externa, tornando a execução mais ágil */
void IRAM_ATTR ledf();

void setup()
{ // Configurações dos pinos e da interrupção
  Serial.begin(115200);
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT_PULLDOWN);                              // Inicia em low
  attachInterrupt(digitalPinToInterrupt(PIR_PIN), ledf, RISING); // Borda de subida
}

void loop()
{
  digitalWrite(LED_PIN, LOW);
  TempAndHumidity data = dhtSensor.getTempAndHumidity(); // Detecta os níveis de temperatura e umidade
  // Saída no monitor serial
  Serial.println("Temperatura: " + String(data.temperature, 2) + "°C");
  Serial.println("Umidade: " + String(data.humidity, 1) + "%");
  Serial.println("---");
  delay(2000); // Adotando frequência de operação do DHT como 0.5 Hz
}

void IRAM_ATTR ledf()
{ // Função de interrupção
  digitalWrite(LED_PIN, HIGH);
}