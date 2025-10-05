#include <SPI.h>
#include <MFRC522.h>

// Definisikan pin untuk RC522
#define RST_PIN 9
#define SS_PIN 10

MFRC522 mfrc522(SS_PIN, RST_PIN);  // Membuat instance MFRC522

void setup() {
  Serial.begin(115200);   // Inisialisasi komunikasi serial dengan baud rate 115200
  SPI.begin();            // Inisialisasi bus SPI
  mfrc522.PCD_Init();     // Inisialisasi modul RC522

  Serial.println("Siap memindai kartu RFID...");
}

void loop() {
  // Mencari kartu baru
  if ( ! mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Pilih kartu
  if ( ! mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Membaca UID
  String uid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
     // Format UID menjadi string Hex
     uid += (mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
     uid += String(mfrc522.uid.uidByte[i], HEX);
  }
  
  // Ubah ke huruf besar dan kirim ke Serial
  uid.toUpperCase(); 
  Serial.println("UID_SCAN:" + uid); // Kirim data dalam format yang mudah diparse

  // Hentikan pemindaian hingga kartu dipindahkan
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  
  delay(500); // Tunggu sebentar sebelum scan lagi
}