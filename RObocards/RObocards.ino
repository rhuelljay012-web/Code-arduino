#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN       10
#define RST_PIN       9
#define BUZZER_PIN    2
#define SOLENOID_PIN  7   // Relay or MOSFET control pin

MFRC522 rfid(SS_PIN, RST_PIN);

// 👉 CHANGE THESE UIDs TO YOUR CARD UIDs
String authorizedUIDs[] = {
  "79 1F 63 12",
  "C9 FB 76 11",
  "D9 F2 90 11"
};

int authorizedCount = sizeof(authorizedUIDs) / sizeof(authorizedUIDs[0]);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SOLENOID_PIN, OUTPUT);

  digitalWrite(SOLENOID_PIN, LOW); // Solenoid LOCKED
  Serial.println("Scan your card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String cardUID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) cardUID += "0";
    cardUID += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) cardUID += " ";
  }

  cardUID.toUpperCase();

  Serial.print("Card UID: ");
  Serial.println(cardUID);

  if (isAuthorized(cardUID)) {
    accessGranted();
  } else {
    accessDenied();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// 🔐 CHECK AUTHORIZATION
bool isAuthorized(String uid) {
  for (int i = 0; i < authorizedCount; i++) {
    if (uid == authorizedUIDs[i]) {
      return true;
    }
  }
  return false;
}

// ✅ ACCESS GRANTED
void accessGranted() {
  Serial.println("Access Granted");

  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);

  digitalWrite(SOLENOID_PIN, HIGH); // UNLOCK
  delay(3000);                      // 3 seconds
  digitalWrite(SOLENOID_PIN, LOW);  // LOCK
}

// ❌ ACCESS DENIED
void accessDenied() {
  Serial.println("Access Denied");

  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}