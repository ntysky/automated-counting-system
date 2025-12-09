const int SENSOR_PIN = 18; 

volatile int contagemTotalGlobal = 0; 
volatile unsigned long lastDebounceTime = 0; 
const unsigned long DEBOUNCE_DELAY = 200; 

const long INTERVALO_ENVIO = 5000; 
unsigned long tempoAnterior = 0;

void IRAM_ATTR incrementaContador() {
  unsigned long currentTime = millis();
  
  if (currentTime - lastDebounceTime > DEBOUNCE_DELAY) {
    contagemTotalGlobal++;
    lastDebounceTime = currentTime; 
  }
}

void setup() {
  Serial.begin(115200); 

  pinMode(SENSOR_PIN, INPUT);

  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN), incrementaContador, FALLING);
  
  Serial.println("--- Contador Global (Serial) Iniciado com Debounce ---");
  Serial.println("Enviando CONTAGEM TOTAL a cada 5 segundos.");
}

void loop() {
  unsigned long tempoAtual = millis();
  
  if (tempoAtual - tempoAnterior >= INTERVALO_ENVIO) {
    tempoAnterior = tempoAtual;

    noInterrupts();
    int contagemAtual = contagemTotalGlobal;
    interrupts();

    Serial.print("CONTAGEM_TOTAL:");
    Serial.println(contagemAtual); 
    Serial.print("Contagem TOTAL enviada (debug): ");
    Serial.println(contagemAtual);
  }
}