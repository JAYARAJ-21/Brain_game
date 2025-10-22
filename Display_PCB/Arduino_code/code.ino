

#define PT_STB 4  // STROBE / CS
#define PT_CLK 3  // CLOCK
#define PT_DIO 2  // DATA
uint8_t digit_data[10][2]={{0x7f, 0x05}, {0x00, 0x05}, {0x70, 0x06}, {0x50, 0x07}, {0x08, 0x07}, {0x58, 0x03}, {0x78, 0x03}, {0x10, 0x05}, {0x7f, 0x07}, {0x58, 0x07} };
void command(uint8_t cmd);
void data(uint8_t addr, uint8_t data);
void clear(void);

void setup() {
  //Serial.begin(9600);
  pinMode(PT_STB, OUTPUT);
  pinMode(PT_CLK, OUTPUT);
  pinMode(PT_DIO, OUTPUT);
  delay(200);

  command(0x44); // Set auto-increment mode
  
  command(0x8c); // Display ON, brightness max
  clear();
}

void loop() {
   
    // countdown for 5 to start game
    for(int8_t outer=5; outer>=1; outer--)
      {
        data(0xc4, digit_data[outer][0]);
        data(0xc5, digit_data[outer][1]);
        delay(1000);
      }

  // starting from 60
     
     // 6
      data(0xc0, digit_data[6][0]);
      data(0xc1, digit_data[6][1]);
     // 0
      data(0xc4, digit_data[0][0]);
      data(0xc5, digit_data[0][1]);
     // one second delay
     delay(1000);
     // 59 to 0      
      for(int8_t outer=5; outer>=0; outer--)
      {
        data(0xc0, digit_data[outer][0]);
        data(0xc1, digit_data[outer][1]);
        for(int8_t i=9; i>=0; i--)
        {
            data(0xc4, digit_data[i][0]);
            data(0xc5, digit_data[i][1]);
          
            delay(1000);
            
        }
 
      }
      clear();

}

void command(uint8_t cmd){
   digitalWrite(PT_STB, LOW);
     for (int i = 0; i < 8; i++) {
    digitalWrite(PT_CLK, LOW);
    digitalWrite(PT_DIO, cmd & 0x01);
    cmd >>= 1;
    digitalWrite(PT_CLK, HIGH);
  }
   digitalWrite(PT_STB, HIGH);

}

void data(uint8_t addr, uint8_t data)
{
      digitalWrite(PT_STB, LOW);
        for (int i = 0; i < 8; i++) {
        digitalWrite(PT_CLK, LOW);
        digitalWrite(PT_DIO, addr & 0x01);
        addr >>= 1;
        digitalWrite(PT_CLK, HIGH);
      }
      
      for (int i = 0; i < 8; i++) {
        digitalWrite(PT_CLK, LOW);
        digitalWrite(PT_DIO, data & 0x01);
        data >>= 1;
        digitalWrite(PT_CLK, HIGH);
      }

      digitalWrite(PT_STB, HIGH);

}
 
 void clear(void)
 {
      
      data(0xc0, 0x00);
      data(0xc1, 0x00);
        data(0xc2, 0x00);
      data(0xc3, 0x00);
        data(0xc4, 0x00);
          data(0xc5, 0x00);
      data(0xc6, 0x00);
        data(0xc7, 0x00);
      data(0xc8, 0x00);
        data(0xc9, 0x00);
          data(0xca, 0x00);
      data(0xcb, 0x00);
        data(0xcc, 0x00);
      data(0xcd, 0x00);
    
 
 
  //data(0xc1d, 0x00) not working 
 }
 //if need create function for each digit


 
 /*
 #define PT_STB 4  // STROBE / CS
#define PT_CLK 3  // CLOCK
#define PT_DIO 2  // DATA

void sendData(uint8_t data) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(PT_CLK, LOW);
    digitalWrite(PT_DIO, data & 0x01);
    data >>= 1;
    digitalWrite(PT_CLK, HIGH);
  }
}

void sendCommand(uint8_t cmd) {
  digitalWrite(PT_STB, LOW);
  sendData(cmd);
  digitalWrite(PT_STB, HIGH);
}

void setup() {
  pinMode(PT_STB, OUTPUT);
  pinMode(PT_CLK, OUTPUT);
  pinMode(PT_DIO, OUTPUT);
  delay(200);

  sendCommand(0x40); // Set auto-increment mode
  sendCommand(0x80 | 0x0F); // Display ON, brightness max
}

void loop() {
  digitalWrite(PT_STB, LOW);
  sendData(0xC0); // Set start address

  // Send 6 bytes (for 6 grids/digits)
  for (int i = 0; i < 6; i++) {
    sendData(0xFF); // All segments ON for each digit
  }

  digitalWrite(PT_STB, HIGH);
  delay(1000);
}
*/
