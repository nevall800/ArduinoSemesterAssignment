  // define all physial elements with pin numbers and names
  const int ledG = 2;
  const int ledY = 3;
  const int ledR = 4;

  const int buttonPin = 5;

  const int trigPin = 12;
  const int echoPin = 13;

  const int redPin = 9;
  const int greenPin = 10;
  const int bluePin = 11;

  int counter = 0;

void setup() {
  // put your setup code here, to run once:
  // Individual LED setup
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT);
  // Button setup
  pinMode(buttonPin, INPUT_PULLUP);
  // Input and output of distance sensor setup
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  // Single RGB setup, multiple variables because each pin has a different value, like a color picker slider
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  // speed the computer can talk to arduino
  Serial.begin(9600);
}

void setColor(int red, int green, int blue) {
  // use this to select the RGB three colors for game modes
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

void loop() {
  // put your main code here, to run repeatedly:
  

  bool buttonPress = digitalRead(buttonPin);

  if (buttonPress == LOW) {
    counter++;
  }

  if (counter == 1) {
    setColor(0, 128, 200); // Teal
    delay(100);
  }

  else if (counter == 2) {
    setColor(130, 0, 200); // Purple
    delay(100);

  }

  else if (counter == 3) {
    setColor(255, 10, 10); // Pink
    delay(100);
  }

  else {
    counter = 0;
  }

}
