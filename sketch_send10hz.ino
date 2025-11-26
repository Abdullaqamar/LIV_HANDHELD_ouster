

#include <Arduino.h>

#define PPS_PIN PB5          // 1 Hz PPS output (Timer3 CH2 PWM)
#define CAM_TRIGGER_PIN PA1   // 10 Hz camera trigger (Timer2 CH2 PWM)

HardwareSerial& gpsSerial = Serial1;

int hour = 12, minute = 35, second = 19;
int day = 7, month = 7, year = 25;

unsigned long lastGPSTime = 0;
const unsigned long intervalGPS = 1000000;   // 1 Hz in microseconds

bool ppsHigh = false;
unsigned long ppsStartTime = 0;

// Hardware timer objects for PWM generation
HardwareTimer timer2(TIM2);  // 10 Hz camera trigger
HardwareTimer timer3(TIM3);  // 1 Hz PPS + interrupt for sync

byte calculateChecksum(const char* sentence) {
  byte checksum = 0;
  for (int i = 0; sentence[i] != '\0' && sentence[i] != '*'; ++i)
    checksum ^= sentence[i];
  return checksum;
}

void incrementTime() {
  second++;
  if (second >= 60) { second = 0; minute++; }
  if (minute >= 60) { minute = 0; hour++; }
  if (hour >= 24)   { hour = 0; day++; }

  int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
  if (day > daysInMonth[month - 1]) {
    day = 1; month++;
    if (month > 12) { month = 1; year++; }
  }
}

// Timer3 interrupt handler for 1 Hz PPS and synchronization
void onTimer3Update() {
  incrementTime();

  // Generate GPRMC message
  char timeStr[16], dateStr[16];
  snprintf(timeStr, sizeof(timeStr), "%02d%02d%02d.00", hour, minute, second);
  snprintf(dateStr, sizeof(dateStr), "%02d%02d%02d", day, month, year);

  const char* sentenceFmt = "GPRMC,%s,A,4807.038,N,01131.000,E,0.00,0.00,%s,,A";
  char sentence[128];
  snprintf(sentence, sizeof(sentence), sentenceFmt, timeStr, dateStr);

  byte checksum = calculateChecksum(sentence);
  char fullSentence[128];
  snprintf(fullSentence, sizeof(fullSentence), "$%s*%02X\r\n", sentence, checksum);
  gpsSerial.print(fullSentence);

  // CRITICAL: Reset camera timer to maintain perfect sync
  // This is equivalent to STM32's TIM2->CNT=TIM2->ARR/2
  timer2.setCount(timer2.getOverflow() / 2);
}

void setup() {
  gpsSerial.begin(9600);
  lastGPSTime = micros();

  // Setup Timer2 for 10 Hz camera trigger PWM (PA1)
  // Equivalent to STM32's TIM2_PWM_Init(999,7199) for 10 Hz
  timer2.pause();
  timer2.setPrescaleFactor(7199);  // 72MHz / 7200 = 10kHz
  timer2.setOverflow(999);         // 10kHz / 1000 = 10 Hz
  timer2.setMode(2, TIMER_OUTPUT_COMPARE_PWM1, CAM_TRIGGER_PIN);
  timer2.setCaptureCompare(2, 500); // 50% duty cycle (500/1000)
  timer2.resume();

  // Setup Timer3 for 1 Hz PPS PWM (PB5) + interrupt
  // Equivalent to STM32's TIM3_PWM_Init(9999,7199) for 1 Hz
  timer3.pause();
  timer3.setPrescaleFactor(7199);  // 72MHz / 7200 = 10kHz
  timer3.setOverflow(9999);        // 10kHz / 10000 = 1 Hz
  timer3.setMode(2, TIMER_OUTPUT_COMPARE_PWM1, PPS_PIN);
  timer3.setCaptureCompare(2, 5000); // 50% duty cycle (5000/10000)
  timer3.attachInterrupt(onTimer3Update);
  timer3.resume();
}

void loop() {
  // Hardware PWM handles all timing automatically
  // No software intervention needed for trigger generation
  // Both PPS and camera triggers run with zero jitter

  // Optional: Add any other non-timing-critical tasks here
  delay(1); // Small delay to prevent busy waiting
}
