#include <LedControl.h>
#include <Servo.h>

String name;
int age;
int userAnswer;
Servo hand1;
Servo hand2;
int pos = 0;

byte smile[8] ={B00000000,
                B00100100,
                B00100100,
                B00000000,
                B00000000,
                B01000010,
                B00111100,
                B00000000};

byte sad[8] = { B00000000,
                B00100100,
                B00100100,
                B00000000,
                B00000000,
                B00111100,
                B01000010,
                B00000000};

byte happy[8] ={B00000000,
                B00100100,
                B00100100,
                B00000000,
                B10000001,
                B01000010,
                B00111100,
                B00000000};

LedControl lc(12, 10, 11, 1);

void setup() {
    pinMode(2, OUTPUT);
    pinMode(4, OUTPUT);
    pinMode(7, OUTPUT);
    pinMode(8, OUTPUT);

    lc.shutdown(0, false);
    lc.setIntensity(0, 8);
    lc.clearDisplay(0);
    showSmileFace();
    blink();

    Serial.begin(9600);

}

void loop() {
    if (Serial.available() > 0) {  // Check if data is received
        char received = Serial.read();  // Read the incoming byte
        
        if (received == '1') {
          showHappyFace();
          blink();
          moveHands();
          delay(2000);
          showSmileFace();
        } 
        else if (received == '0') {
          showSadFace();
          delay(2000);
          showSmileFace();
        }
    }
}

void blink(){
  digitalWrite(2,LOW);
  digitalWrite(4,LOW);
  digitalWrite(7,LOW);
  digitalWrite(8,LOW);
  delay(500);
  digitalWrite(2, HIGH);
  delay(500);
  digitalWrite(4, HIGH);
  delay(500);
  digitalWrite(7, HIGH);
  delay(500);  
  digitalWrite(8, HIGH);
  delay(500);
}

void showHappyFace() {
  lc.clearDisplay(0);
  for(int i=0; i<=7; i++){
    lc.setRow(0, i, happy[i]);
  }
}

void showSmileFace() {
  lc.clearDisplay(0);
  for(int i=0; i<=7; i++){
    lc.setRow(0, i, smile[i]);
  }
}

void showSadFace() {
  lc.clearDisplay(0);
  for(int i=0; i<=7; i++){
    lc.setRow(0, i, sad[i]);
  }
}

void moveHands(){
    hand1.attach(5);
    hand2.attach(6);
    hand1.write(100);
    hand2.write(100);              // tell servo to go to position in variable 'pos'
    delay(1000);
    hand1.detach();
    hand2.detach();
}
