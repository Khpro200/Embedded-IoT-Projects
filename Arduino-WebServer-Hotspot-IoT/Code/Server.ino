#include <EtherCard.h>

//set pins
const int L1 = 7;
const int L2 = 6;
const int L3 = 5;

const int Tpin = A0;

//Led States
bool st1 = false;
bool st2 = false;
bool st3 = false;

//Network sittings
static byte mymac[] = {0xDE,0xAD,0xBE,0xEF,0xFE,0xED};
static byte myip[]  = {169,254,132,100}; //
static byte gwip[]  = {169,254,132,1};   //GetwayIP

byte Ethernet::buffer[700]; 
BufferFiller bfill;

float GetTemp();
void HandelInput(char *msg);
void init_();

void setup () {
  Serial.begin(9600);
  Serial.println("Starting...");
   init_();
  //Enable Ethernet Not:Get Faild Message in simulation.
  if (ether.begin(sizeof Ethernet::buffer, mymac, 10) == 0) // 10 = CS Pin
    Serial.println("Failed to access Ethernet controller");
  else
    Serial.println("Ethernet controller found");
    
  ether.staticSetup(myip, gwip);
  
  Serial.print("Server IP: ");
  ether.printIp("IP: ", ether.myip);
  Serial.println("Waiting for client...");
}

void loop () {
  
  word len = ether.packetReceive();
  word pos = ether.packetLoop(len);
  
  if (pos) {
    Serial.println("Client Connected!");
    char *data = (char *)Ethernet::buffer + pos;

    HandelInput(data);
    float T = GetTemp();
    
    bfill = ether.tcpOffset();
    bfill.emit_p(PSTR(
      "HTTP/1.0 200 OK\r\n"
      "Content-Type: text/html\r\n\r\n"
      "<!DOCTYPE html>"
      "<html>"
      "<head>"
      "<meta charset='UTF-8'>"
      "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">"
      "<title> Arduino IoT </title>"
      "<style>body{text-align:center;font-family:Arial;}button{width:90%;padding:20px;font-size:20px;}</style>"
      "</head>"
      "<body>"
      "<h1> Simple Web Server Project </h1>"
      "<p>Temperture: $D.$D </p>"
      "<p>LED1:  <a href='/?L1=TOGGLE'><button>$S</button></a></p>"
      "<p>LED2:  <a href='/?L2=TOGGLE'><button>$S</button></a></p>"
      "<p>LED3:  <a href='/?L3=TOGGLE'><button>$S</button></a></p>"
      "</body>"
      "</html>"
      ),
      (int)T,(int)(T * 10)%10,
      st1 ? "ON " : "OFF",
      st2 ? "ON " : "OFF",
      st3 ? "ON " : "OFF"
      );
    ether.httpServerReply(bfill.position());
  }
}
void HandelInput(char *msg)
{
  if(strstr(msg,"L1=TOGGLE"))
  {
    st1 = !st1;
    digitalWrite(L1,st1);
  }
  if(strstr(msg,"L2=TOGGLE"))
  {
    st2 = !st2;
    digitalWrite(L2,st2);
  }
  if(strstr(msg,"L3=TOGGLE"))
  {
    st3 = !st3;
    digitalWrite(L3,st3);
  }
}
void init_()
{
  pinMode(L1,OUTPUT);
  pinMode(L2,OUTPUT);
  pinMode(L3,OUTPUT);
  pinMode(Tpin,INPUT);
  digitalWrite(L1,st1);
  digitalWrite(L2,st2);
  digitalWrite(L3,st3);
}
float GetTemp()
{
  int val = analogRead(Tpin);
  float temp = val * 5.0/1023.0 * 100.0;
  return temp;
}
