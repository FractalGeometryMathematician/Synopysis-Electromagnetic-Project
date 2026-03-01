const int pwmPin = 1;      
const int ledPin = 13;     

// Technical Specs for 27 AWG Series Array
const float voltage = 12.0;      // Fixed Buck Converter Output
const float resistance = 16.0;   // 4 Coils x 4 Ohms in Series
const int maxPower = 255;        // 100% Duty Cycle (Constant DC)

unsigned long startTime;

void setup() {
  Serial.begin(115200); 
  pinMode(pwmPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  
  // Frequency is set but 100% DC bypasses the switching cycles
  analogWriteFrequency(pwmPin, 1000); 
  analogWriteResolution(8);

  Serial.println("--- EXPERIMENT: ABSOLUTE MAXIMUM OUTPUT ---");
  Serial.println("Mode: Constant DC (Series 27 AWG)");
  
  digitalWrite(ledPin, HIGH);

  // Soft Start to protect the Buck Converter
  for(int i = 0; i <= maxPower; i++) {
    analogWrite(pwmPin, i);
    delay(10);
  }
  
  startTime = millis();
}

void loop() {
  // Lock at 100% Output
  analogWrite(pwmPin, maxPower);

  // Report Real-Time Experiment Data
  static unsigned long lastReport = 0;
  if (millis() - lastReport > 2000) {
    printExperimentData();
    lastReport = millis();
  }
}

void printExperimentData() {
  // Math: I = V / R
  float current = voltage / resistance; 
  // Math: P = V * I
  float wattage = voltage * current; 
  long runtime = (millis() - startTime) / 1000;

  Serial.println("\n--- EXPERIMENT TELEMETRY ---");
  Serial.print("Output State:  MAXIMUM (100% DC)\n");
  Serial.print("System Current: "); Serial.print(current); Serial.println(" Amps");
  Serial.print("Power Consumption: "); Serial.print(wattage); Serial.println(" Watts");
  Serial.print("Test Duration: "); Serial.print(runtime); Serial.println(" seconds");
  Serial.println("----------------------------");
}