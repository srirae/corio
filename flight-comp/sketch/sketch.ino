#include <ArduinoGraphics.h>
#include <Arduino_LED_Matrix.h>

Arduino_LED_Matrix matrix;


const int scrollSpeed = 50;   
const int yOffset = 1;        


const String key_linked          = "LINKED";
const String key_search          = "SEARCHING";
const String key_tracking        = "TRACKING";
const String key_hold            = "! HOLD!";
const String key_connection_lost = "CONNECTION LOST";

enum Status { ST_NONE, ST_LINKED, ST_SEARCH, ST_TRACKING, ST_HOLD, ST_LOST };
Status currentStatus = ST_SEARCH;  


void setStatus(String term) {
  term.trim();
  term.toUpperCase();

  if (term == "LINKED") {
    currentStatus = ST_LINKED;
  } else if (term == "SEARCHING") {
    currentStatus = ST_SEARCH;
  } else if (term == "TRACKING") {
    currentStatus = ST_TRACKING;
  } else if (term == "HOLD") {
    currentStatus = ST_HOLD;
  } else if (term == "CONNECTION LOST") {
    currentStatus = ST_LOST;
  } else {
    currentStatus = ST_NONE;
  }
}
    

void scrollCustomText(String text, int speed, int yPos) {
  matrix.beginDraw();
  matrix.stroke(0xFFFFFFFF);
  matrix.textScrollSpeed(speed);
  matrix.textFont(Font_5x7);
  matrix.beginText(13, yPos, 0xFFFFFF);   
  matrix.println(text + "    ");          
  matrix.endText(SCROLL_LEFT);
  matrix.endDraw();
}


void runStatus() {
  switch (currentStatus) {
    case ST_LINKED:
      scrollCustomText(key_linked, scrollSpeed, yOffset);
      break;
    case ST_SEARCH:
      scrollCustomText(key_search, scrollSpeed, yOffset);
      break;
    case ST_TRACKING:
      scrollCustomText(key_tracking, scrollSpeed, yOffset);
      break;
    case ST_HOLD:
      scrollCustomText(key_hold, scrollSpeed, yOffset);
      break;
    case ST_LOST:
      scrollCustomText(key_connection_lost, scrollSpeed, yOffset);
      break;
    default:
      matrix.beginDraw();                 
      matrix.endDraw();
      break;
  }
}

void setup() {
  Serial.begin(115200);
  matrix.begin();
}

void loop() {
  if (Serial.available()) {
    setStatus(Serial.readStringUntil('\n'));
  }
  runStatus();
}