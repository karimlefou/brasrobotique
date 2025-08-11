#include <Servo.h>
#include <SoftwareSerial.h>

// Configuration
const byte SERVO_PINS[4] = {9, 10, 11, 12};
const float INIT_POS[4] = {90, 90, 90, 90};
const float MIN_MAX[4][2] = {{0,180}, {0,180}, {0,180}, {10,170}}; // Limites par servo

SoftwareSerial bluetooth(2, 3); // RX, TX
Servo servos[4];
float targetPos[4] = {90, 90, 90, 90};

void setup() {
  bluetooth.begin(9600);
  
  // Initialisation servos
  for (byte i = 0; i < 4; i++) {
    if (i == 3) servos[i].attach(SERVO_PINS[i], 500, 2500); // MG90S
    else servos[i].attach(SERVO_PINS[i]); // FS90
    servos[i].write(INIT_POS[i]);
  }
  
  bluetooth.println("READY"); // Message d'initialisation
  delay(1000); // Stabilisation
}

void loop() {
  handleBluetooth();
  updateServos();
}

void handleBluetooth() {
  static String buffer;
  
  while (bluetooth.available()) {
    char c = bluetooth.read();
    
    if (c == '\n') {
      processCommand(buffer);
      buffer = "";
    } else if (c >= 32 && c <= 126) { // Filtre ASCII
      buffer += c;
    }
  }
}

void processCommand(String cmd) {
  cmd.trim();
  
  // Détection commande POSx=value
  if (cmd.startsWith("POS") && cmd.indexOf('=') > 3) {
    byte servoNum = cmd.substring(3, cmd.indexOf('=')).toInt() - 1;
    
    if (servoNum < 4) {
      float newPos = cmd.substring(cmd.indexOf('=')+1).toFloat();
      targetPos[servoNum] = constrain(newPos, MIN_MAX[servoNum][0], MIN_MAX[servoNum][1]);
    }
  } 
  else if (cmd == "STOP") {
    stopAllServos();
  }
  
  bluetooth.print("ACK:"); bluetooth.println(cmd); // Acquittement
}

void updateServos() {
  static unsigned long lastUpdate;
  if (millis() - lastUpdate < 20) return; // 50Hz max
  lastUpdate = millis();

  for (byte i = 0; i < 4; i++) {
    servos[i].write(targetPos[i]); 
  }
}

void stopAllServos() {
  for (byte i = 0; i < 4; i++) {
    targetPos[i] = INIT_POS[i];
    servos[i].write(INIT_POS[i]);
  }
  bluetooth.println("STOPPED");
}