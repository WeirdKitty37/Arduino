void setup()
{
  Serial.begin(9600);
  pinMode(A5, INPUT);
  pinMode(3, OUTPUT);
}

void loop()
{
  int read, write;
  
  // Read the real-world photoresistor value
  read = analogRead(A5);
  Serial.print("Raw Sensor: ");
  Serial.print(read);
  
  // MAP THE REAL-WORLD VALUES:
  // When read is 25 (Dark)  -> write becomes 255 (LED Full Bright)
  // When read is 300 (Bright)-> write becomes 0   (LED Completely Off)
  write = map(read, 25, 300, 255, 0);
  
  // Constrain ensures the PWM value stays strictly between 0 and 255
  // even if the room gets slightly darker than 25 or brighter than 300
  write = constrain(write, 0, 255);
  
  Serial.print("  |  Calculated PWM: ");
  Serial.println(write);
  
  // Send the calibrated fading signal to the LED
  analogWrite(3, write);
  
  delay(200); 
}