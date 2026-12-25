/* Serial packets between two Arduino Unos. The protocol matches serial_packets.c.
 * Load this on one board with SENDER 1 and on the other with SENDER 0.
 * Connect pin 1 (TX) of the sender to pin 0 (RX) of the receiver, and join the
 * grounds. Unplug that wire while uploading, because USB uses the same pins.
 * The sender reads A0. The receiver blinks its LED for each good packet.
 */
#define SENDER 1
const byte START = 0x7E, MAX_PAYLOAD = 32;

byte crc8(const byte *data, int n) {
  byte crc = 0;
  while (n--) {
    crc ^= *data++;
    for (int i = 0; i < 8; i++) crc = crc & 0x80 ? (crc << 1) ^ 0x07 : crc << 1;
  }
  return crc;
}

int state = 0, got = 0;
byte length_ = 0, buffer_[MAX_PAYLOAD];

bool receive(byte b) { // true when a complete, undamaged packet is in buffer_
  switch (state) {
    case 0: if (b == START) state = 1; return false;
    case 1:
      if (b == 0 || b > MAX_PAYLOAD) { state = b == START; return false; }
      length_ = b; got = 0; state = 2; return false;
    case 2: buffer_[got++] = b; if (got == length_) state = 3; return false;
    default: state = 0; return b == crc8(buffer_, length_);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
#if SENDER
  int reading = analogRead(A0);
  byte payload[2] = {highByte(reading), lowByte(reading)};
  Serial.write(START);
  Serial.write((byte)2);
  Serial.write(payload, 2);
  Serial.write(crc8(payload, 2));
  delay(500);
#else
  while (Serial.available())
    if (receive(Serial.read())) { digitalWrite(LED_BUILTIN, HIGH); delay(50); digitalWrite(LED_BUILTIN, LOW); }
#endif
}
