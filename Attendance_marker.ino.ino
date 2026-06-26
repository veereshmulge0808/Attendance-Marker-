#include <Adafruit_Fingerprint.h>

HardwareSerial FingerSerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&FingerSerial);

String studentName[128];
String studentUSN[128];
int assignedPC[128];

bool pcOccupied[31] = {false};

int allocatePC() {
  int availablePCs[30];
  int count = 0;

  for (int i = 1; i <= 30; i++) {
    if (!pcOccupied[i]) {
      availablePCs[count++] = i;
    }
  }

  if (count == 0) return -1;

  int randomIndex = random(count);
  int pcNo = availablePCs[randomIndex];

  pcOccupied[pcNo] = true;

  return pcNo;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  randomSeed(millis());

  FingerSerial.begin(57600, SERIAL_8N1, 2, 4);

  finger.begin(57600);

  if (!finger.verifyPassword()) {
    Serial.println("Fingerprint Sensor NOT Found!");
    while (1);
  }

  Serial.println("================================");
  Serial.println("SMART BIOMETRIC LAB SYSTEM");
  Serial.println("E = Enroll");
  Serial.println("V = Verify/Login");
  Serial.println("D = Delete");
  Serial.println("X = Delete all fingerprints");
  Serial.println("================================");
}

void loop() {

  if (Serial.available()) {

    char choice = toupper(Serial.read());

    while (Serial.available()) {
      Serial.read();
    }

    if (choice == 'E') {
  enrollFingerprint();
  }
  else if (choice == 'V') {
  verifyFingerprint();
  }
  else if (choice == 'D') {
  deleteFingerprint();
  }
  else if (choice == 'X') {
    if (finger.emptyDatabase() == FINGERPRINT_OK) {

    for (int i = 1; i <= 127; i++) {
      studentName[i] = "";
      studentUSN[i] = "";
      assignedPC[i] = 0;
    }

    for (int i = 1; i <= 30; i++) {
      pcOccupied[i] = false;
    }

    Serial.println("All fingerprints and records deleted!");
  }
  else {
    Serial.println("Failed to delete fingerprint database.");
  }
}

    Serial.println();
    Serial.println("================================");
    Serial.println("E = Enroll");
    Serial.println("V = Verify/Login");
    Serial.println("D = Delete");
    Serial.println("X = Delete all fingerprints");
    Serial.println("================================");
  }
}

void enrollFingerprint() {

  Serial.println("Enter Fingerprint ID (1-127):");

  while (!Serial.available()) {
    delay(10);
  }

  int id = Serial.parseInt();

  while (Serial.available()) {
    Serial.read();
  }

  if (id < 1 || id > 127) {
    Serial.println("Invalid ID");
    return;
  }

  Serial.println("Enter Name:");

  while (!Serial.available()) {
    delay(10);
  }

  String name = Serial.readStringUntil('\n');
  name.trim();

  Serial.println("Enter USN:");

  while (!Serial.available()) {
    delay(10);
  }

  String usn = Serial.readStringUntil('\n');
  usn.trim();

  int pcNo = allocatePC();

  studentName[id] = name;
  studentUSN[id] = usn;
  assignedPC[id] = pcNo;

  int p = -1;

  Serial.print("Enrolling ID #");
  Serial.println(id);

  Serial.println("Place Finger");

  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
  }

  if (finger.image2Tz(1) != FINGERPRINT_OK) {
    Serial.println("Image Error");
    return;
  }

  Serial.println("Remove Finger");
  delay(2000);

  p = 0;

  while (p != FINGERPRINT_NOFINGER) {
    p = finger.getImage();
  }

  Serial.println("Place Same Finger Again");

  p = -1;

  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
  }

  if (finger.image2Tz(2) != FINGERPRINT_OK) {
    Serial.println("Image Error");
    return;
  }

  p = finger.createModel();

  if (p != FINGERPRINT_OK) {
    Serial.println("Fingerprints Did Not Match");
    return;
  }

  p = finger.storeModel(id);

  if (p == FINGERPRINT_OK) {

    Serial.println("Enrollment Successful!");

    Serial.print("Name : ");
    Serial.println(studentName[id]);

    Serial.print("USN : ");
    Serial.println(studentUSN[id]);

    if (assignedPC[id] != -1) {
      Serial.print("Allocated PC : PC-");
      Serial.println(assignedPC[id]);
    }
    else {
      Serial.println("No PCs Available");
    }
  }
  else {
    Serial.println("Enrollment Failed");
  }
}

void verifyFingerprint() {

  Serial.println("Place Finger To Login");

  while (finger.getImage() != FINGERPRINT_OK);

  if (finger.image2Tz() != FINGERPRINT_OK) {
    Serial.println("Image Error");
    return;
  }

  if (finger.fingerFastSearch() != FINGERPRINT_OK) {
    Serial.println("Fingerprint Not Found");
    return;
  }

  int id = finger.fingerID;

  Serial.println("====================");
  Serial.println("LOGIN SUCCESS");

  Serial.print("Fingerprint ID : ");
  Serial.println(id);

  Serial.print("Name : ");
  Serial.println(studentName[id]);

  Serial.print("USN : ");
  Serial.println(studentUSN[id]);

  if (assignedPC[id] != -1) {
    Serial.print("Assigned PC : PC-");
    Serial.println(assignedPC[id]);
  }

  Serial.println("Attendance Marked");
  Serial.println("====================");
}

void deleteFingerprint() {

  Serial.println("Enter Fingerprint ID To Delete:");

  while (!Serial.available()) {
    delay(10);
  }

  int id = Serial.parseInt();

  while (Serial.available()) {
    Serial.read();
  }

  if (finger.deleteModel(id) == FINGERPRINT_OK) {

    if (assignedPC[id] >= 1 && assignedPC[id] <= 30) {
      pcOccupied[assignedPC[id]] = false;
    }

    studentName[id] = "";
    studentUSN[id] = "";
    assignedPC[id] = 0;

    Serial.println("Fingerprint Deleted");
  }
  else {
    Serial.println("Delete Failed");
  }
  
}
