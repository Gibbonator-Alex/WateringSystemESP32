#define soilMoistureSensorPin 34
#define ledPin 13
#define pumpPin 14
#define floatSwitchPin 27

const int MOISTURE_MIN_VALUE = 930;
const int MOISTURE_MAX_VALUE = 2560;
const int ACTIVATE_PUMP_PERCENTAGE = 33;
const int DEACTIVATE_PUMP_PERCENTAGE = 80;

void setup() {
  pinMode(FLOAT_SWITCH_PIN, INPUT_PULLUP);
  
  Serial.begin(9600);
}

int getMoistureValInPercentage(){
  int moistureVal = analogRead(soilMoistureSensorPin);
  int moisturePercentage = map(moistureVal, MOISTURE_MAX_VALUE, MOISTURE_MIN_VALUE, 0, 100);
  moisturePercentage = constrain(moisturePercentage, 0, 100);

  return moisturePercentage;
}

void loop() {
  int moisturePercentage = getMoistureValInPercentage();
  int floatSwitchState = digitalRead(floatSwitchPin);

  Serial.print("Moisture Value in percentage: ");
  Serial.println(moisturePercentage);
  
  if( floatSwitchState == LOW ){
    if( moisturePercentage <= ACTIVATE_PUMP_PERCENTAGE ){
      do{
        digitalWrite(pumpPin, HIGH);
        delay(1000);
        moisturePercentage = getMoistureValInPercentage();
      } while( moisturePercentage <= DEACTIVATE_PUMP_PERCENTAGE );
      digitalWrite(pumpPin, LOW);
    }
  }
  
  delay(500);
}
