//Ethernet
#include <QNEthernet.h>
using namespace qindesign::network;
EthernetUDP Udp1;
EthernetUDP Udp2;

#include <OSCMessage.h>
OSCMessage msg;

#include <Adafruit_NeoPixel.h>
#include "sACN.h"



uint8_t mac[] = {0x90, 0xA2, 0xDA, 0x10, 0x14, 0x48}; // MAC Adress of your device
IPAddress ip(10, 101, 1, 201); // IP address of your device
IPAddress dns(10, 101, 1, 100); // DNS address of your device
IPAddress gateway(10, 101, 1, 100); // Gateway address of your device
IPAddress subnet(255, 255, 0, 0); // Subnet mask of your device

#define MY_IP             10,32,74,144
#define UDP_INCOMING_PORT 8888
#define SUBNET            255,255,252,0

//EthernetUDP sacn;
Receiver recv1(Udp1); // universe 1
Receiver recv2(Udp2); // universe 2

// Pin Definitions
const uint8_t clock_0 = 12;
const uint8_t latch_0 = 11;

const uint8_t clock_1 = 30;
const uint8_t latch_1 = 29;

const uint8_t networkActivityIndicatorPin = 9;
const uint8_t statusPixelPin = 23;

uint8_t dmxBuffer[512];
uint8_t dmxBuffer2[512];

bool received1 = false;
bool received2 = false;


Adafruit_NeoPixel pixel(1, statusPixelPin, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel pixelStrip(170, clock_0, NEO_GRB + NEO_KHZ800);

void dmxReceived() {
  recv1.dmx(dmxBuffer);
  //received1 = true;

  // uint8_t r = recv1.dmx(1);
  // uint8_t g = recv1.dmx(2);
  // uint8_t b = recv1.dmx(3);

  uint8_t r = dmxBuffer[0];
  uint8_t g = dmxBuffer[1];
  uint8_t b = dmxBuffer[2];

  for (int i = 0; i < 170; i++) {
    pixelStrip.setPixelColor(i, pixelStrip.Color(dmxBuffer[i*3], dmxBuffer[i*3+1], dmxBuffer[i*3+2]));
  }
  pixelStrip.show();

	// Serial.println("New DMX data received ");
	// Serial.print("DMX Slot 1: ");
	// Serial.print(r);
	// Serial.print(" DMX Slot 2: ");
	// Serial.print(g);
  // Serial.print(" DMX Slot 3: ");
	// Serial.println(b);

  pixel.setPixelColor(0, pixel.Color(r, g, b));
  pixel.show();
}

void dmxReceived2() {
  recv2.dmx(dmxBuffer2);
  received2 = true;

  for (int i = 0; i < 170; i++) {
    pixelStrip.setPixelColor(i+170, pixelStrip.Color(dmxBuffer2[i*3], dmxBuffer2[i*3+1], dmxBuffer2[i*3+2]));
  }
  pixelStrip.show();
}

void newSource() {
	Serial.print("new soure name: ");
	Serial.println(recv1.name());
}

void newSource2() {
	Serial.print("new soure name: ");
	Serial.println(recv2.name());
}

void framerate() {
  Serial.print("Framerate 1 fps: ");
  Serial.println(recv1.framerate());
}

void framerate2() {
  Serial.print("Framerate 2 fps: ");
  Serial.println(recv2.framerate());
}

void timeOut() {
	Serial.println("Timeout!");
}

void timeOut2() {
	Serial.println("Timeout!");
}

void setup() {
	Serial.begin(9600);
	delay(100);

	ethernetSetup();

  pinMode(clock_0, OUTPUT);
  pinMode(latch_0, OUTPUT);

  pinMode(clock_1, OUTPUT);
  pinMode(latch_1, OUTPUT);

  pinMode(networkActivityIndicatorPin, OUTPUT);
  pinMode(statusPixelPin, OUTPUT);

	recv1.callbackDMX(dmxReceived);
	recv1.callbackSource(newSource);
	recv1.callbackFramerate(framerate);
	recv1.callbackTimeout(timeOut);
	recv1.begin(8822);
	Serial.println("sACN 1 start");


  recv2.callbackDMX(dmxReceived2);
	recv2.callbackSource(newSource2);
	recv2.callbackFramerate(framerate2);
	recv2.callbackTimeout(timeOut2);
	recv2.begin(8823);
	Serial.println("sACN 2 start");


  pixel.begin();
  pixel.clear(); // Set all pixel colors to 'off'
  pixel.setPixelColor(0, pixel.Color(0, 0, 0));
  pixel.show();

  pixelStrip.begin();
  pixelStrip.clear();
  pixelStrip.show();

}

void loop() {
	recv1.update();
  recv2.update();
  //checkForOSCMessage();

  // if (received1 && received2) { 
  //   writePixels();
  //   received1 = false;
  //   received2 = false;
  // }
}


// void writePixels() {
//   for (int i = 0; i < 170; i++) {
//     pixelStrip.setPixelColor(i, pixelStrip.Color(dmxBuffer[i*3], dmxBuffer[i*3+1], dmxBuffer[i*3+2]));
//   }
//   for (int i = 0; i < 170; i++) {
//     pixelStrip.setPixelColor(i+171, pixelStrip.Color(dmxBuffer2[i*3], dmxBuffer2[i*3+1], dmxBuffer2[i*3+2]));
//   }
  
//   pixelStrip.show();
// }


void checkForOSCMessage() {
  OSCMessage msgIn;
  int s;
  if( (s = Udp1.parsePacket() ) > 0) {
    Serial.println("got message!");
    
    while(s--) {
      msgIn.fill(Udp1.read());
    }
    
    if(!msgIn.hasError()) {
      // OSC Command response functions
      // You can add as many callbacks here as you want
      // msgIn.route("/reboot", rebootHandler);
      // msgIn.route("/halt", haltHandler);

      // msgIn.route("/temperature", temperatureRequestHandler);

      // msgIn.route("/reset_touch", touchResetHandler);

      // msgIn.route("/fan", fanControlHandler);
      
    }
    else {
      Serial.println("[OSC ERROR] --- MSG_HAS_ERROR");
    }
  }
}


void ethernetSetup() {
  //Ethernet
	uint8_t mac[6];
	Ethernet.macAddress(mac);  // This is informative; it retrieves, not sets
  Serial.printf("MAC = %02x:%02x:%02x:%02x:%02x:%02x\r\n",
		mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
	
	Ethernet.onLinkState([](bool state) {
		if (state) {
      digitalWrite(networkActivityIndicatorPin, HIGH);
			Serial.printf("[Ethernet] Link ON: %d Mbps, %s duplex, %s crossover\r\n",
				Ethernet.linkSpeed(),
				Ethernet.linkIsFullDuplex() ? "full" : "half",
				Ethernet.linkIsCrossover() ? "is" : "not");
		} 
    else {
      digitalWrite(networkActivityIndicatorPin, LOW);
			Serial.printf("[Ethernet] Link OFF\r\n");
		}
	});


	Ethernet.begin({MY_IP}, {SUBNET}, {MY_IP});
	
	
	// if ( Udp1.begin(UDP_INCOMING_PORT) == 1 ) {
	// 	Serial.print("My IP address: ");
	// 	Serial.println(Ethernet.localIP());	
	// } 
  // else {
	// 	Serial.println("No ethernet");
	// }

  // if ( Udp2.begin(UDP_INCOMING_PORT+1) == 1 ) {
	// 	Serial.print("My IP address: ");
	// 	Serial.println(Ethernet.localIP());	
	// } 
  // else {
	// 	Serial.println("No ethernet");
	// }
	
	Ethernet.setRetransmissionTimeout(20);
	Ethernet.setRetransmissionCount(1);
}
