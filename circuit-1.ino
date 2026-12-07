// C++ code
//
int soilsensor = 0;
void setup()
{
  pinMode(A0, INPUT);
  Serial.begin(9600);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(2, OUTPUT);
}
void loop()
{
  soilsensor = analogRead(A0);
  Serial.println(soilsensor);
  if (soilsensor < 400){
    digitalWrite(11, HIGH);
    digitalWrite(12, LOW);
    digitalWrite(2, HIGH);
  }else{
    digitalWrite(11, LOW);
    digitalWrite(12, HIGH);
    digitalWrite(2, LOW);
  }
  delay(10); // Delay a little bit to improve simulation performance
}