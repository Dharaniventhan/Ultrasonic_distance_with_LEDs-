#define TRIG 9   // output: sends ultrasonic pulse
#define ECHO 10  // input: receives reflected signal

#define RED 2     // LED pins (must assign numbers)
#define YELLOW 3
#define GREEN 4

long duration;   // stores time taken by sound wave
int distance;    // stores distance in cm

void setup()
{
  pinMode(ECHO, INPUT);
  pinMode(TRIG, OUTPUT);

  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  
  Serial.begin(9600);  // used to see values in Serial Monitor
}

void loop()
{
  // Step 1: Send trigger pulse
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);   // sensor off initially
  
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);  // send 10us pulse
  digitalWrite(TRIG, LOW); 
  
  // Step 2: Read echo time
  duration = pulseIn(ECHO, HIGH);  // time in microseconds
  
  // Step 3: Convert time to distance
  // distance = (time × speed of sound) / 2
  distance = duration * 0.034 / 2;
  
  Serial.print("Distance in cm: ");
  Serial.println(distance);  // print value
  
  // Step 4: Conditions based on distance
  
  if (distance <= 5) {
    // very close → RED blinking
    digitalWrite(YELLOW, LOW);
    digitalWrite(GREEN, LOW);

    digitalWrite(RED, HIGH);
    delay(300);
    digitalWrite(RED, LOW);
    delay(300);
  }
  
  else if (distance > 5 && distance <= 10) {
    // medium distance → YELLOW ON
    digitalWrite(RED, LOW);
    digitalWrite(YELLOW, HIGH);
    digitalWrite(GREEN, LOW);
  }
  
  else {
    // far → GREEN ON
    digitalWrite(RED, LOW);
    digitalWrite(YELLOW, LOW);
    digitalWrite(GREEN, HIGH);
  }
  
  delay(100);  // small delay for stability
}