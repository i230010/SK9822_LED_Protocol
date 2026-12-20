#define DAT 6
#define CLK 5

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
void writeDataBit(bool data){
  digitalWrite(DAT, data);
  _delay_us(12);
  digitalWrite(CLK, 1);
  _delay_us(12);
  digitalWrite(CLK, 0);
  _delay_us(12);
}

//SK9822 Start from tail end of the data; eg 11001110 is 01110011
void writeDateByte(byte data){
  for(int i = 7; i >= 0; i--){
    writeDataBit((data >> i) & 1);
  }
}

void setup() {
  pinMode(DAT, OUTPUT);
  pinMode(CLK, OUTPUT);
  digitalWrite(DAT, 0);
  digitalWrite(CLK, 0);
  delay(100);
  writeDateByte(0);
  writeDateByte(0);
  writeDateByte(0);
  writeDateByte(0);

  writeDateByte(0xff);
  writeDateByte(0);
  writeDateByte(0);
  writeDateByte(255);

  writeDateByte(0xff);
  writeDateByte(0);
  writeDateByte(255);
  writeDateByte(0);

  writeDateByte(0xff);
  writeDateByte(255);
  writeDateByte(0);
  writeDateByte(0);

  writeDateByte(0xff);
  writeDateByte(0xff);
  writeDateByte(0xff);
  writeDateByte(0xff);
}

void loop() {
  // put your main code here, to run repeatedly:

}
