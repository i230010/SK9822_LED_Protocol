#define DAT 6
#define CLK 5

#define NUM_LEDS 60

uint32_t leds[NUM_LEDS];

//Write data and clock (after a short timing)
//SK9822 receives it in falling edge
//  --- ---
//  - - - -
// -- --- --
//  ^
//  clkin
//  ---
//  - -
// -- ------
//  ^ ^
//  ^ sk9822 read
//  datin
//  --- ---
//  - - - -
// -- --- --
//      ^
//      clkin
//  ---
//  - -
// -- ------
//      ^ ^
//      ^ sk9822 read
//      datin
void writeDataBit(bool data) {
  digitalWrite(DAT, data);
  _delay_us(12);
  digitalWrite(CLK, 1);
  _delay_us(12);
  digitalWrite(CLK, 0);
  _delay_us(12);
}

//SK9822 Start from tail end of the data; eg 11001110 is 01110011
void writeDateByte(byte data) {
  for (int i = 7; i >= 0; i--) {
    writeDataBit((data >> i) & 1);
  }
}

void SK9822show() {
  writeDateByte(0);
  writeDateByte(0);
  writeDateByte(0);
  writeDateByte(0);

  /*
   *#python hex to rgb
    var = 0x38aaff
    red = (var >> 0x10)
    green = (var >> 0x8) - (red*0x100)
    blue = var - (red*0x10000) - (green*0x100)
    print(hex(red))
    print(hex(green))
    print(hex(blue))
  */
  
  for (int i = 0; i < NUM_LEDS; i++) {
    uint32_t var = leds[i];
    byte red = (var >> 0x10);
    byte green = (var >> 0x8) - (red * 0x100);
    byte blue = var - (red * 0x10000) - (green * 0x100);
    writeDateByte(0xff);
    writeDateByte(blue);
    writeDateByte(green);
    writeDateByte(red);
  }

  writeDateByte(0xff);
  writeDateByte(0xff);
  writeDateByte(0xff);
  writeDateByte(0xff);
}
void setup() {
  pinMode(DAT, OUTPUT);
  pinMode(CLK, OUTPUT);
  digitalWrite(DAT, 0);
  digitalWrite(CLK, 0);
  delay(100);
  leds[0] = 0xff0000;
  leds[1] = 0x00ff00;
  leds[2] = 0x0000ff;
  SK9822show();
  delay(1000);
}

void loop() {
  for(int i = 0; i < NUM_LEDS; i++){
    leds[i] = 0xff0000;
  }
  SK9822show();
  delay(500);
  for(int i = 0; i < NUM_LEDS; i++){
    leds[i] = 0x00ff00;
  }
  SK9822show();
  delay(500);
  for(int i = 0; i < NUM_LEDS; i++){
    leds[i] = 0x0000ff;
  }
  SK9822show();
  delay(500);
  for(int i = 0; i < NUM_LEDS; i++){
    leds[i] = 0x000000;
  }
  SK9822show();
  delay(1000);
}
