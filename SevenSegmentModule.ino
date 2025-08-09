// Pin assignments for segments a-g
#define SEG_A PD4  
#define SEG_B PD5  
#define SEG_C PD6  
#define SEG_D PD7  
#define SEG_E PC7  
#define SEG_F PD2  
#define SEG_G PD3  

#define PULSEIN PA1
#define PULSEOUT PA2

#define MAXCOUNT 10
#define MINCOUNT 0
#define MODE_UP 1
#define MODE_DOWN 2
#define MODE_DECODE 3
#define MODE_BLANK 0


// To handle PC/PD port difference, you may need to use special functions
// This code assumes pinMode(pin, OUTPUT) and digitalWrite(pin, HIGH/LOW) work as expected
// Adjust for your Arduino core/board as needed (e.g., using alternate pin API).
uint8_t i=0;
uint8_t currentMode=MODE_UP;
const uint8_t pinSegments[7] = {
    SEG_A, // PD5
    SEG_B, // PD0
    SEG_C, // PC4
    SEG_D, // PD7
    SEG_E, // PD6
    SEG_F, // PD2
    SEG_G  // PC7
};

// 7-segment digit bitmaps (abcdefg)
// 0 is segment a, 1 is b, ... 6 is g
const uint8_t segmentMap[16] = {
  // 0b0gfedcba
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111, // 9
  0b01110111, // A
  0b01111100, // b
  0b00111001, // C
  0b01011110, // d
  0b01111001, // E
  0b01110001  // F
};

void setup() {
  
  
  // Set segment pins as output
  pinMode(SEG_A, OUTPUT); // PD5
  pinMode(SEG_B, OUTPUT); // PD0
  pinMode(SEG_C, OUTPUT); // PC4
  pinMode(SEG_D, OUTPUT); // PD7
  pinMode(SEG_E, OUTPUT); // PD6
  pinMode(SEG_F, OUTPUT); // PD2
  pinMode(SEG_G, OUTPUT); // PC7
  pinMode(PULSEOUT, OUTPUT); // PC7
  pinMode(PULSEIN, INPUT_PULLUP); // PC7
  
  
  // Attach interrupt on PD1 pin
  attachInterrupt(PULSEIN, INPUT_PULLUP, ISR_PULSEIN,0, 0x0C); 
  // Trigger interrupt on falling edge; use RISING, CHANGE, or LOW as needed
  // Set PA1 and PA2 to be GPIOs
  AFIO->PCFR1 &= 0xFFFF7FFF;
  for (i=0;i<16;i++)
  {
    displayHex(i); 
    delay(50);
  }
  
}

void displayHex(uint8_t hexNum) {
  uint8_t segs = segmentMap[hexNum & 0x0F];
  // Segments connected: a,b,c,d,e,f,g
  // Bit order in segs: 0=a, 1=b, ... 6=g
  digitalWrite(SEG_A, segs & 0x01);
  digitalWrite(SEG_B, (segs >> 1) & 0x01);
  digitalWrite(SEG_C, (segs >> 2) & 0x01);
  digitalWrite(SEG_D, (segs >> 3) & 0x01);
  digitalWrite(SEG_E, (segs >> 4) & 0x01);
  digitalWrite(SEG_F, (segs >> 5) & 0x01);
  digitalWrite(SEG_G, (segs >> 6) & 0x01);
  //delay(1);

  
}

uint8_t a=0;
uint8_t pulseCount=4;
// Main loop cycles through 0 to F
void loop() {
  

  if (pulseCount==MAXCOUNT)
  {
    //pulseCount=0;
    digitalWrite(PULSEOUT,HIGH);
    delay(1);
    digitalWrite(PULSEOUT,LOW);
    delay(1);    
        
  }
  displayHex(pulseCount); 
  
   
}

void ISR_PULSEIN() {
    // Increment counter quickly inside ISR
  if (currentMode==MODE_UP)
  {
    pulseCount++;
    if (pulseCount==MAXCOUNT)
    {
      pulseCount=0;
      digitalWrite(PULSEOUT,LOW);
      return;
    }
    
    if (pulseCount!=MAXCOUNT)
    {
      
      digitalWrite(PULSEOUT,HIGH);
      return;
    }
  }

  if (currentMode==MODE_DOWN)
  {
    
    if (pulseCount==MINCOUNT)
    {
      pulseCount=9;
      digitalWrite(PULSEOUT,LOW);
      return;
    }
    
    if (pulseCount!=MINCOUNT)
    {
      
      digitalWrite(PULSEOUT,HIGH);
      //return;
    }
    pulseCount--;
  }
}
