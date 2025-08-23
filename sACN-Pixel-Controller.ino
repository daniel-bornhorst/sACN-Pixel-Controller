#include <Arduino.h>
#include <SPI.h>
#include <Ethernet.h>
#include "sACN.h"
#include "IDTools.h"
#include <Adafruit_NeoPixel.h>


//uint8_t mac[] = {0x90, 0xA2, 0xDA, 0x10, 0x14, 0x48}; // MAC Adress of your device
uint8_t mac[6]; // for use with generator
IPAddress ip(10, 32, 74, 144); // IP address of your device
IPAddress dns(10, 32, 74, 1); // DNS address of your device
IPAddress gateway(10, 32, 72, 1); // Gateway address of your device
IPAddress subnet(255, 255, 252, 0); // Subnet mask of your device

IPAddress ipUnicast(10, 32, 74, 144); // IP Adress of your device


// UDP instances
EthernetUDP sacn1;
EthernetUDP sacn2;
EthernetUDP sacn3;
EthernetUDP sacn4;

// CID fd32aedc-7b94-11e7-bb31-be2e44b06b34
// uint8_t id[16] {0xFD, 0x32, 0xAE, 0xDC, 0x7B, 0x94, 0x11, 0xE7, 0xBB, 0x31, 0xBE, 0x2E, 0x44, 0xB0, 0x6B, 0x34};
uint8_t cid[16]; // for use with ID generator

Receiver recv1(sacn1);
Receiver recv2(sacn2);
Receiver recv3(sacn3);
Receiver recv4(sacn4);

uint8_t recvBuffer1[512];
uint8_t recvBuffer2[512];
uint8_t recvBuffer3[512];
uint8_t recvBuffer4[512];

#define ETH_RST     5
#define ETH_CS      10

#define ENET_RESET	  5
#define ENET_CLK			14
#define ENET_MOSI			7
#define ENET_MISO			8

const uint8_t output_J2 = 3;
const uint8_t output_J3 = 6;

Adafruit_NeoPixel pixelStrip1(340, output_J2, NEO_RGB + NEO_KHZ800);

Adafruit_NeoPixel pixelStrip2(340, output_J3, NEO_RGB + NEO_KHZ800);


void framerate1() {
  Serial.print("Universe 1 DMX framerate ");
  Serial.println(recv1.framerate());
  }

void framerate2() {
  Serial.print("Universe 2 DMX framerate ");
  Serial.println(recv2.framerate());
  }

void framerate3() {
  Serial.print("Universe 1 DMX framerate ");
  Serial.println(recv3.framerate());
  }

void framerate4() {
  Serial.print("Universe 2 DMX framerate ");
  Serial.println(recv4.framerate());
  }

void dmxReceived1() {
  recv1.dmx(recvBuffer1);
  Serial.println("Universe 1 new DMX received ");
  // Serial.print("DMX 1: ");
  // Serial.print(recv1.dmx(1));
  // Serial.print(" DMX 2: ");
  // Serial.println(recv1.dmx(512));

  for (int i = 0; i < 170; i++) {
    pixelStrip1.setPixelColor(i, pixelStrip1.Color(recvBuffer1[i*3], recvBuffer1[i*3+1], recvBuffer1[i*3+2]));
  }
  pixelStrip1.show();
}

void dmxReceived2() {
  recv2.dmx(recvBuffer2);
  Serial.println("Universe 2 new DMX received ");
  // Serial.print("DMX 1: ");
  // Serial.print(recv2.dmx(1));
  // Serial.print(" DMX 2: ");
  // Serial.println(recv2.dmx(512));

  for (int i = 0; i < 170; i++) {
    pixelStrip1.setPixelColor(i+170, pixelStrip1.Color(recvBuffer2[i*3], recvBuffer2[i*3+1], recvBuffer2[i*3+2]));
  }
  pixelStrip1.show();
}

void dmxReceived3() {
  recv3.dmx(recvBuffer3);
  Serial.println("Universe 3 new DMX received ");
  // Serial.print("DMX 1: ");
  // Serial.print(recv3.dmx(1));
  // Serial.print(" DMX 2: ");
  // Serial.println(recv3.dmx(512));

  for (int i = 0; i < 170; i++) {
    pixelStrip2.setPixelColor(i, pixelStrip2.Color(recvBuffer3[i*3], recvBuffer3[i*3+1], recvBuffer3[i*3+2]));
  }
  pixelStrip2.show();
}

void dmxReceived4() {
  recv4.dmx(recvBuffer4);
  Serial.println("Universe 4 new DMX received ");
  // Serial.print("DMX 1: ");
  // Serial.print(recv4.dmx(1));
  // Serial.print(" DMX 2: ");
  // Serial.println(recv4.dmx(512));

  for (int i = 0; i < 170; i++) {
    pixelStrip2.setPixelColor(i+170, pixelStrip2.Color(recvBuffer4[i*3], recvBuffer4[i*3+1], recvBuffer4[i*3+2]));
  }
  pixelStrip2.show();
}

void newSource1() {
  Serial.print("Universe 1 new soure name: ");
  Serial.println(recv1.name());
  }

void newSource2() {
  Serial.print("Universe 2 new soure name: ");
  Serial.println(recv2.name());
  }

void newSource3() {
  Serial.print("Universe 1 new soure name: ");
  Serial.println(recv3.name());
  }

void newSource4() {
  Serial.print("Universe 2 new soure name: ");
  Serial.println(recv4.name());
  }

void timeOut1() {
  Serial.println("Universe 1 Timeout!");
  }

void timeOut2() {
  Serial.println("Universe 2 Timeout!");
  }

void timeOut3() {
  Serial.println("Universe 1 Timeout!");
  }

void timeOut4() {
  Serial.println("Universe 2 Timeout!");
  }

void hardreset(uint8_t pinRST) {
    pinMode(pinRST, OUTPUT);
    digitalWrite(pinRST, HIGH);
    digitalWrite(pinRST, LOW);
    delay(1);
    digitalWrite(pinRST, HIGH);
    delay(150);
  }

void setup() {
  Serial.begin(9600);
  delay(2000);
  
  generateUUID(cid, micros());
  deviceCID(cid);
  deviceName("Arduino");
  generateMAC(mac, micros());

  Serial.println("Lets try ethernet");
  SPI.setMOSI(ENET_MOSI);
	SPI.setMISO(ENET_MISO);
	SPI.setSCK(ENET_CLK);
  Ethernet.init(ETH_CS);
  hardreset(ETH_RST);
  Ethernet.begin(mac, ip, dns, gateway, subnet);
  Serial.println("Ethernet YAY!");

  recv1.callbackDMX(dmxReceived1);
  recv1.callbackSource(newSource1);
  recv1.callbackTimeout(timeOut1);
  recv1.callbackFramerate(framerate1);
  recv1.begin(8831);

  recv2.callbackDMX(dmxReceived2);
  recv2.callbackSource(newSource2);
  recv2.callbackTimeout(timeOut2);
  recv2.callbackFramerate(framerate2);
  recv2.begin(8832);

  recv3.callbackDMX(dmxReceived3);
  recv3.callbackSource(newSource3);
  recv3.callbackTimeout(timeOut3);
  recv3.callbackFramerate(framerate3);
  recv3.begin(8833);
  
  recv4.callbackDMX(dmxReceived4);
  recv4.callbackSource(newSource4);
  recv4.callbackTimeout(timeOut4);
  recv4.callbackFramerate(framerate4);
  recv4.begin(8834);
  Serial.println("sACN start");

  pixelStrip1.begin();
  pixelStrip1.clear();
  pixelStrip1.show();

  pixelStrip2.begin();
  pixelStrip2.clear();
  pixelStrip2.show();

  }

void loop() {
  recv1.update();
  recv2.update();
  recv3.update();
  recv4.update();
  }

