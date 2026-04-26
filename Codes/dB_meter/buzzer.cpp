#include "buzzer.h"
#include "pitches.h"

const float DB_DANGER = 85.0;
const float DB_WARNING = 75.0;

int melody[] = {
  NOTE_E5, NOTE_D5, NOTE_FS4, NOTE_GS4, 
  NOTE_CS5, NOTE_B4, NOTE_D4, NOTE_E4, 
  NOTE_B4, NOTE_A4, NOTE_CS4, NOTE_E4,
  NOTE_A4
};

int durations[] = {
  8, 8, 4, 4,
  8, 8, 4, 4,
  8, 8, 4, 4,
  2
};

void setupBuzzer() {
  pinMode(BUZZER_PIN, OUTPUT);
  
  noTone(BUZZER_PIN);
  
  music();

  /*// AMONG US
  tone(BUZZER_PIN, 1046); 
  delay(250);
  tone(BUZZER_PIN, 1244);   
  delay(250); 
  tone(BUZZER_PIN, 1400); 
  delay(250); 
  tone(BUZZER_PIN,   1510); 
  delay(250);
  tone(BUZZER_PIN, 1400); 
  delay(250);
  tone(BUZZER_PIN,   1244); 
  delay(250); 
  tone(BUZZER_PIN, 1046); 
  delay(250); 
  noTone(BUZZER_PIN);   
  delay(500); 
  tone(BUZZER_PIN, 932); 
  delay(125);
  tone(BUZZER_PIN, 1174);   
  delay(125); 
  tone(BUZZER_PIN, 1046); 
  delay(250);
  // end of first
   noTone(BUZZER_PIN); 
  delay(500); 
  tone(BUZZER_PIN, 780); 
  delay(250); 
   tone(BUZZER_PIN, 525); 
  delay(250); 
  noTone(BUZZER_PIN); 
  delay(250);
   //secont part
  tone(BUZZER_PIN, 1046); 
  delay(250);
  tone(BUZZER_PIN, 1244);   
  delay(250); 
  tone(BUZZER_PIN, 1400); 
  delay(250); 
  tone(BUZZER_PIN,   1510); 
  delay(250);
  tone(BUZZER_PIN, 1400); 
  delay(250);
  tone(BUZZER_PIN,   1244); 
  delay(250);
  tone(BUZZER_PIN, 1400); 
  delay(250);
  noTone(BUZZER_PIN);   
  delay(750);
  //fast part
  tone(BUZZER_PIN, 1510); 
  delay(125);
   tone(BUZZER_PIN, 1400); 
  delay(125);
  tone(BUZZER_PIN, 1244); 
  delay(125);
   tone(BUZZER_PIN, 1510); 
  delay(125);
  tone(BUZZER_PIN, 1400); 
  delay(125);
   tone(BUZZER_PIN, 1244); 
  delay(125);
  tone(BUZZER_PIN, 1510); 
  delay(125);
   tone(BUZZER_PIN, 1400); 
  delay(125);
  tone(BUZZER_PIN, 1244); 
  delay(125);
   tone(BUZZER_PIN, 1510); 
  delay(125);
  tone(BUZZER_PIN, 1400); 
  delay(125);
   tone(BUZZER_PIN, 1244); 
  delay(125);
   tone(BUZZER_PIN, 1510); 
  delay(125);
   noTone(BUZZER_PIN); 
  delay(500);
  */

  /*
  tone(BUZZER_PIN, 1000, 150);
  delay(200);

  tone(BUZZER_PIN, 1500, 150);
  delay(200);
  
  tone(BUZZER_PIN, 2000, 300);
  delay(300);
  */ 
  
  noTone(BUZZER_PIN); 
}

void music() {
  int size = sizeof(durations) / sizeof(int);

  for (int note = 0; note < size; note++) {
    //to calculate the note duration, take one second divided by the note type.
    //e.g. quarter note = 1000 / 4, eighth note = 1000/8, etc.
    int duration = 1000 / durations[note];
    tone(BUZZER_PIN, melody[note], duration);

    //to distinguish the notes, set a minimum time between them.
    //the note's duration + 30% seems to work well:
    int pauseBetweenNotes = duration * 1.30;
    delay(pauseBetweenNotes);
    
    //stop the tone playing:
    noTone(BUZZER_PIN);
  }
}

void handleBuzzer(float db) {
  static unsigned long lastBeep = 0;
  static bool toneState = false;
  unsigned long now = millis();

  if (db >= DB_DANGER) {

    // fast beep 
    if (now - lastBeep > 150) {
      lastBeep = now;
      toneState = !toneState;

      if (toneState) {
        tone(BUZZER_PIN, 2500);  
      } else {
        noTone(BUZZER_PIN);       // silence gap
      }
    }

  } else if (db >= DB_WARNING) {

    // slow warning beep
    if (now - lastBeep > 400) {
      lastBeep = now;
      tone(BUZZER_PIN, 1500, 100);
    }

  } else {
    noTone(BUZZER_PIN);
    toneState = false;
  }
}