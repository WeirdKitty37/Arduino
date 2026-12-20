// =========================================================================
// HARDWARE SETTINGS & PIN CONFIGURATION
// =========================================================================
const int pinP = A3;  // Double check if your sensor wire is on A3 or A0!
const unsigned long SAMPLE_INTERVAL_MICROS = 1000; // 1 kHz Master Clock

// =========================================================================
// BIT PACKING & TIMING BUFFER 
// =========================================================================
byte bitBuffer = 0;    
int bitCount = 0;     
unsigned long lastSampleTime = 0;

// DIAGNOSTIC CORE VARIABLES
unsigned long lastDiagnosticTime = 0;
unsigned long totalRawSamples = 0;
unsigned long validBitsGenerated = 0;
int lastRead1 = 0;
int lastRead2 = 0;

void setup() {
  Serial.begin(115200); // Standard stable communication speed
  analogReference(DEFAULT);
  analogRead(pinP);
}

void loop() {
  unsigned long currentTime = micros();
  unsigned long currentMillis = millis();

  // ----------------=====================================================
  // 500ms REAL-TIME DIAGNOSTIC DASHBOARD
  // ------------------------------------------------=====================
  if (currentMillis - lastDiagnosticTime >= 500) {
    lastDiagnosticTime = currentMillis;
    
    /*Serial.print("\n--- VOLTAGE SOURCE INVESTIGATION ---");
    Serial.print("\n[Pin Readings] read1: "); Serial.print(lastRead1);
    Serial.print(" | read2: "); Serial.print(lastRead2);
    Serial.print(" | Delta (read1-read2): "); Serial.print(lastRead1 - lastRead2);
    
    Serial.print("\n[Filter Status] Raw Samples Evaluated: "); Serial.print(totalRawSamples);
    Serial.print(" | Von Neumann Approved Bits: "); Serial.print(validBitsGenerated);*/
    
    if (totalRawSamples > 0) {
      float passRate = (float)validBitsGenerated / (totalRawSamples / 2.0) * 100.0;
      //Serial.print(" | Filter Pass Rate: "); Serial.print(passRate); Serial.print("%");
    }
    //Serial.println("\n-------------------------------------\n");
  }

  // ----------------=====================================================
  // CORE ENTROPY EXTRACTION ENGINE
  // ------------------------------------------------=====================
  if (currentTime - lastSampleTime >= SAMPLE_INTERVAL_MICROS) {
    lastSampleTime = currentTime;

    // STEP 1: Capture Two Sequential Voltage States
    int read1 = analogRead(pinP);
    delayMicroseconds(250); 
    int read2 = analogRead(pinP);

    // Cache values to display on dashboard
    lastRead1 = read1;
    lastRead2 = read2;
    totalRawSamples++;

    int jitterDifference = read1 - read2;
    byte rawBit = jitterDifference & 1; // Isolate the unstable LSB noise bit

    // STEP 2: Von Neumann Whitening Processing
    static bool processingPair = false;
    static byte firstBit = 0;

    if (!processingPair) {
      firstBit = rawBit;
      processingPair = true;
    } 
    else {
      byte secondBit = rawBit;
      processingPair = false; 

      byte extractedBit = 0;
      bool bitValid = false;

      // Extract only the changes (01 -> 0, 10 -> 1). Discard (00) and (11)
      if (firstBit == 0 && secondBit == 1) {
        extractedBit = 0;
        bitValid = true;
      } 
      else if (firstBit == 1 && secondBit == 0) {
        extractedBit = 1;
        bitValid = true;
      }

      // STEP 3: 4-Bit Package Generation
      if (bitValid) {
        validBitsGenerated++;
        bitBuffer = (bitBuffer << 1) | extractedBit;
        bitCount++;

        if (bitCount == 4) {
          // Print the number alongside diagnostics so we see if data is alive
          //Serial.print("DATA_OUT: ");
          Serial.println(bitBuffer);
          
          bitBuffer = 0;
          bitCount = 0;
        }
      }
    }
  }
}