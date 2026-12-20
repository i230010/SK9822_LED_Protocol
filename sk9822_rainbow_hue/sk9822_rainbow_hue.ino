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
}

//Copied from internet
static inline uint8_t div255Round(uint32_t x) {
  return (uint8_t)((x + 127u) / 255u);
}

void hsv255ToRgb(uint8_t h, uint8_t s, uint8_t v,
                 uint8_t &r, uint8_t &g, uint8_t &b) {
  if (s == 0) {
    r = g = b = v;
    return;
  }

  uint16_t scaledH = (uint16_t)h * 6u;
  uint8_t region = (uint8_t)(scaledH >> 8);    // 0..5
  uint8_t rem    = (uint8_t)(scaledH & 0xFFu); // 0..255

  uint8_t p = div255Round((uint32_t)v * (255u - s));
  uint8_t q = div255Round((uint32_t)v * (255u - div255Round((uint32_t)s * rem)));
  uint8_t t = div255Round((uint32_t)v * (255u - div255Round((uint32_t)s * (255u - rem))));

  switch (region) {
    case 0:  r = v; g = t; b = p; break;
    case 1:  r = q; g = v; b = p; break;
    case 2:  r = p; g = v; b = t; break;
    case 3:  r = p; g = q; b = v; break;
    case 4:  r = t; g = p; b = v; break;
    default: r = v; g = p; b = q; break;
  }
}

uint32_t shsv(uint8_t h, uint8_t s, uint8_t v) {
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;

  hsv255ToRgb(h, s, v, r, g, b);

  return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}

byte hue;

void loop() {
  for(int i = 0; i < NUM_LEDS; i++){
    leds[i] = shsv(hue + (i*10), 255, 255);
  }
  hue++;
  SK9822show();
  delay(2);
}
