const int Sensor_Pin = A0;
float voltage;
float celcius;
void setup()
{
Serial.begin(9600);
}
void loop()
{
int sensorValue = analogRead(Sensor_Pin);
  voltage = sensorValue*(0.5/1023.0);
  celcius = (voltage - 0.5)*100.0;
  Serial.print("Temperature");
  Serial.print(celcius);
}