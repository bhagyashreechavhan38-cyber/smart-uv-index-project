

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// =====================================
// SMART UV SENTINEL
// ESP32 + GUVA-S12SD + OLED
// 3 WARNING LEDs + BUZZER
// =====================================

// OLED SETTINGS
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ESP32 PIN CONFIGURATION
const int UV_SENSOR = 34;

const int RED_LED = 25;
const int YELLOW_LED = 26;
const int GREEN_LED = 27;

const int BUZZER = 18;

// UV ADC DEMONSTRATION THRESHOLDS
const int LOW_LIMIT = 900;
const int HIGH_LIMIT = 1600;

// SENSOR VARIABLES
int uvValue = 0;

String uvStatus;
String warningMessage;

// BUZZER VARIABLES
unsigned long previousBeep = 0;
bool buzzerState = false;

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  analogReadResolution(12);

  Wire.begin(21, 22);

  // OLED INITIALIZATION
  if (!display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS)) {

    Serial.println("OLED ERROR");

  } else {

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);

    display.setCursor(15, 20);
    display.println("SMART UV SENTINEL");

    display.setCursor(25, 40);
    display.println("System Ready");

    display.display();
  }

  allOutputsOff();

  Serial.println("========================");
  Serial.println("   SMART UV SENTINEL");
  Serial.println("   SYSTEM STARTED");
  Serial.println("========================");

  delay(1500);
}

// =====================================
// TURN OFF ALL OUTPUTS
// =====================================

void allOutputsOff() {

  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  digitalWrite(BUZZER, LOW);
}

// =====================================
// READ UV SENSOR
// =====================================

void readSensor() {

  long total = 0;

  for (int i = 0; i < 10; i++) {

    total += analogRead(UV_SENSOR);
    delay(5);
  }

  uvValue = total / 10;
}

// =====================================
// UV LEVEL DETECTION
// =====================================

void detectUVLevel() {

  if (uvValue < LOW_LIMIT) {

    uvStatus = "LOW";
    warningMessage = "UV LEVEL SAFE";

  }

  else if (uvValue < HIGH_LIMIT) {

    uvStatus = "MODERATE";
    warningMessage = "TAKE PRECAUTIONS";

  }

  else {

    uvStatus = "HIGH";
    warningMessage = "PEAK DANGER!";

  }
}

// =====================================
// AUTOMATIC LED WARNING SYSTEM
// =====================================

void controlLEDs() {

  // Turn OFF all LEDs first

  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  // LOW UV = GREEN

  if (uvValue < LOW_LIMIT) {

    digitalWrite(GREEN_LED, HIGH);

  }

  // MODERATE UV = YELLOW

  else if (uvValue < HIGH_LIMIT) {

    digitalWrite(YELLOW_LED, HIGH);

  }

  // HIGH UV = RED

  else {

    digitalWrite(RED_LED, HIGH);

  }
}

// =====================================
// BUZZER WARNING SYSTEM
// ACTIVE BUZZER
// =====================================

void controlBuzzer() {

  unsigned long currentTime = millis();

  int interval;
  int duration;

  if (uvStatus == "LOW") {

    buzzerState = false;
    digitalWrite(BUZZER, LOW);
    return;

  }

  else if (uvStatus == "MODERATE") {

    interval = 1500;
    duration = 150;

  }

  else {

    interval = 600;
    duration = 300;

  }

  unsigned long waitTime =
    buzzerState ? duration : interval;

  if (currentTime - previousBeep >= waitTime) {

    previousBeep = currentTime;

    buzzerState = !buzzerState;

    digitalWrite(
      BUZZER,
      buzzerState ? HIGH : LOW
    );

  }
}

// =====================================
// OLED DISPLAY
// =====================================

void updateDisplay() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(10, 0);
  display.println("SMART UV SENTINEL");

  display.drawLine(
    0, 12, 127, 12, SSD1306_WHITE
  );

  display.setCursor(0, 20);
  display.print("UV ADC: ");
  display.println(uvValue);

  display.setCursor(0, 33);
  display.print("UV LEVEL: ");
  display.println(uvStatus);

  display.setCursor(0, 47);
  display.println(warningMessage);

  display.display();
}

// =====================================
// SERIAL MONITOR
// =====================================

void printReadings() {

  Serial.println("------------------------");

  Serial.print("UV SENSOR: ");
  Serial.println(uvValue);

  Serial.print("UV LEVEL: ");
  Serial.println(uvStatus);

  Serial.print("STATUS: ");
  Serial.println(warningMessage);

  Serial.println("------------------------");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  readSensor();

  detectUVLevel();

  controlLEDs();

  controlBuzzer();

  updateDisplay();

  printReadings();

  delay(100);
}
