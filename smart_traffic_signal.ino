// SMART TRAFFIC SIGNAL AND CONGESTION MANAGEMENT
// Team: INNOV8
// Controller: ESP32
// Sensors: 4 IR Sensors

const int sensorPins[4] = {4, 16, 17, 18};

const int redPins[4]    = {13, 27, 33, 22};
const int yellowPins[4] = {12, 26, 32, 21};
const int greenPins[4]  = {14, 25, 23, 19};

const int SENSOR_ACTIVE = LOW;

const unsigned long DETECTION_TIME = 10000;
const unsigned long TIME_PER_CAR = 2000;
const unsigned long MAX_GREEN_TIME = 30000;
const unsigned long DEBOUNCE_TIME = 300;

int vehicleCount[4] = {0, 0, 0, 0};
int priority[4] = {0, 1, 2, 3};

int previousState[4] = {HIGH, HIGH, HIGH, HIGH};

unsigned long lastDetection[4] = {0, 0, 0, 0};


// Turn all signals red
void allRed() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(redPins[i], HIGH);
    digitalWrite(yellowPins[i], LOW);
    digitalWrite(greenPins[i], LOW);
  }
}


// Initialize vehicle counts
void detectVehicles() {

  for (int i = 0; i < 4; i++) {
    vehicleCount[i] = 0;
    previousState[i] = HIGH;
    lastDetection[i] = 0;
  }

  Serial.println("\nVehicle detection started...");

  unsigned long startTime = millis();

  while (millis() - startTime < DETECTION_TIME) {

    for (int i = 0; i < 4; i++) {

      int currentState = digitalRead(sensorPins[i]);

      if (previousState[i] == HIGH &&
          currentState == SENSOR_ACTIVE) {

        unsigned long currentTime = millis();

        if (currentTime - lastDetection[i] >= DEBOUNCE_TIME) {

          vehicleCount[i]++;

          lastDetection[i] = currentTime;

          Serial.print("Lane ");
          Serial.print(i + 1);
          Serial.print(" Vehicle Count: ");
          Serial.println(vehicleCount[i]);
        }
      }

      previousState[i] = currentState;
    }

    delay(5);
  }

  Serial.println("\nDetection completed.");
}


// Sort lanes based on vehicle count
void sortPriority() {

  for (int i = 0; i < 4; i++) {
    priority[i] = i;
  }

  for (int i = 0; i < 3; i++) {

    for (int j = i + 1; j < 4; j++) {

      if (vehicleCount[priority[j]] >
          vehicleCount[priority[i]]) {

        int temp = priority[i];
        priority[i] = priority[j];
        priority[j] = temp;
      }
    }
  }
}


// Calculate green signal duration
unsigned long calculateGreenTime(int cars) {

  unsigned long greenTime = cars * TIME_PER_CAR;

  if (greenTime > MAX_GREEN_TIME) {
    greenTime = MAX_GREEN_TIME;
  }

  return greenTime;
}


// Give signal to selected lane
void giveSignal(int lane) {

  int cars = vehicleCount[lane];

  // Skip empty lanes
  if (cars == 0) {
    Serial.print("Lane ");
    Serial.print(lane + 1);
    Serial.println(" skipped - No vehicles.");
    return;
  }

  unsigned long greenTime = calculateGreenTime(cars);

  Serial.print("\nLane ");
  Serial.print(lane + 1);
  Serial.println(" gets GREEN signal.");

  Serial.print("Vehicles: ");
  Serial.println(cars);

  Serial.print("Green Duration: ");
  Serial.print(greenTime / 1000);
  Serial.println(" seconds");

  // Green signal
  allRed();
  digitalWrite(redPins[lane], LOW);
  digitalWrite(greenPins[lane], HIGH);

  delay(greenTime);

  // Yellow signal
  digitalWrite(greenPins[lane], LOW);
  digitalWrite(yellowPins[lane], HIGH);

  delay(1000);

  // Return all lanes to red
  allRed();

  delay(500);
}


// Setup
void setup() {

  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {

    pinMode(sensorPins[i], INPUT_PULLUP);

    pinMode(redPins[i], OUTPUT);
    pinMode(yellowPins[i], OUTPUT);
    pinMode(greenPins[i], OUTPUT);
  }

  allRed();

  Serial.println("SMART TRAFFIC MANAGEMENT SYSTEM");
  Serial.println("ESP32 Initialized Successfully");
}


// Main program
void loop() {

  // Step 1: Detect vehicles
  detectVehicles();

  // Step 2: Sort lanes by vehicle count
  sortPriority();

  Serial.println("\n--- TRAFFIC REPORT ---");

  for (int i = 0; i < 4; i++) {

    int lane = priority[i];

    Serial.print("Lane ");
    Serial.print(lane + 1);
    Serial.print(" : ");

    Serial.print(vehicleCount[lane]);
    Serial.println(" vehicles");
  }

  // Step 3: Give green signal according to priority
  for (int i = 0; i < 4; i++) {

    int lane = priority[i];

    giveSignal(lane);
  }

  allRed();

  Serial.println("\nTraffic cycle completed.");
  Serial.println("Starting next detection cycle...\n");

  delay(1000);
}
