/******************************************************************************
 * @file    : main.cpp
 * @brief   : Main program body for the Smart Cabinet Light project.
 *              - Handles magnetic induction control, Bluetooth communication,
 *                and TFT screen UI updates(not all).
 * @author  : Leo Stone Lee
 * @date    : 2026.02.06
 * @version : v1.0.0
 *
 * @details :
 *  This module implements the main control loop. Key responsibilities:
 *
 *
 * @copyright : null
 ******************************************************************************/

#include <Arduino.h>
#include <map>
#include "BluetoothSerial.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

/**********************************************************************/
#include <TFT_eSPI.h>
#include <SPI.h>

QueueHandle_t commandQueue;

struct CommandMsg {
    char cmd;        // 1:Y 2:N
    uint8_t source;  // 0=BT, 1=HallSenser
};


/**********************************************************************/

void StartBoard();

void StartBT();

void StartHallSensor();

void StartFreeROTS();

void initTFT();
void drawFourQuadrants();
void updateTopLeftCorner();
/**********************************************************************/

std::map<String,int> dict {
    {"LED_PIN",2},
    {"KEY1",1},//close light
    {"KEY2",2},//open light
    {"KEY3",3}//tft main screen
  
  };

  
/**********************************************************************/

//                           Myself                              

/**********************************************************************/
class Myself {
  private: 
  String MyName = "MICL001"; //Magnetic induction cabinet light

  public:
          
    void Light_up(){
      digitalWrite(2,HIGH);
    }; 
  
    void Light_down(){
      digitalWrite(2,LOW);
    };

    void TFT_(){


    };

  String GetMyName (){
    return MyName;
  }


};

/**********************************************************************/

  Myself myself; 
  BluetoothSerial bt;

TFT_eSPI tft;
bool btIsOpen = false;
bool circleIsRed = true;
bool lastBtConnected = false;
bool btEverConnected = false;   


/**********************************************************************/

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "not open bt function in there"
#endif
/**********************************************************************/

//                             START

/**********************************************************************/
void setup(){
    initTFT();
  StartBoard();
  StartBT();  
  //StartHallSensor();
  StartFreeROTS();
}


/**********************************************************************/

//                             FREE ROTS TASK

/**********************************************************************/

void BTTask(void* parameter) {
    bool currentBtConnected = bt.connected();

if (currentBtConnected && !btEverConnected) {
  btEverConnected = true;

  CommandMsg msg;
  msg.cmd = 'B';   // Bluetooth ever connected
  msg.source = 0;
  xQueueSend(commandQueue, &msg, portMAX_DELAY);
}


  while (1) {

    bool currentBtConnected = bt.connected();
    if(currentBtConnected != lastBtConnected) {
      btIsOpen = currentBtConnected;
      
      lastBtConnected = currentBtConnected;
      
      Serial.printf("[TFT] BT %s CONNECT\n", 
        currentBtConnected ? "YES" : "NO");
    }

    
    if (bt.available()) {
      char message = bt.read();

      CommandMsg msg;
      msg.cmd = message;
      msg.source = 0;

      xQueueSend(commandQueue, &msg, portMAX_DELAY);
    }

    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}


bool LastState = false;


void SenserTask(void * parameter){
while (1)
{

  CommandMsg msg;

  bool DoorOpen = (digitalRead (4)==0 );
  if(DoorOpen != LastState){

    msg.source = 1;

    if(DoorOpen){
      msg.cmd = '1';
      Serial.println("Hall say : door open");
    }
    else{
      msg.cmd = '2';
      Serial.println("Hall say : door close");
    }

    xQueueSend(commandQueue, &msg, 0);
    LastState = DoorOpen;

  }

  vTaskDelay(100 / portTICK_PERIOD_MS);

}
}




/**********************************************************************/

//****************************MAIN START*******************************

/**********************************************************************/

void loop(){
CommandMsg msg;

if(xQueueReceive(commandQueue, &msg, 20 / portTICK_PERIOD_MS) == pdTRUE) {

  switch (msg.cmd)
  {

     case 'B':  
      circleIsRed = false;      
      updateTopLeftCorner();
      Serial.println("[UI] Bluetooth ever connected");
      break;

  case '1':

    myself.Light_up();
    Serial.printf("people say, i need led up\n");

    break;

  case '2':

    myself.Light_down();
    Serial.printf("people say, i need led down\n");

  default:

    Serial.printf("I don't know the cmd");
  
    break;
  }
  
  }


  static unsigned long lastTimeUpdate = 0;
  if(millis() - lastTimeUpdate > 1000) {
    tft.fillRect(130, 160, 100, 20, TFT_WHITE);
    tft.setTextColor(TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(130, 160);
    tft.printf("Time: %lus", millis() / 1000);
    lastTimeUpdate = millis();
  }

  
  vTaskDelay(10 / portTICK_PERIOD_MS);


}

/**********************************************************************/

//****************************MAIN END*********************************

/**********************************************************************/

void StartBoard(){

pinMode(2,OUTPUT);
digitalWrite(2, LOW);
Serial.begin(115200);
delay(5000);  

}

/**********************************************************************/

//                             START FUNCTION

/**********************************************************************/

void StartBT(){
  Serial.println("starting bt...");
  delay(1000);  
  

  if (!bt.begin("MICL001")) {
    Serial.println("bt start error...");
    

    while(1) {
      digitalWrite(2, HIGH);
      delay(200);
      digitalWrite(2, LOW);
      delay(200);
    }
  }
  
  // 3 times light if start
  Serial.println("start correct , waiting connect...");
  for(int i = 0; i < 3; i++) {
    digitalWrite(2, HIGH);
    delay(300);
    digitalWrite(2, LOW);
    delay(300);
  }
  

  while(!bt.connected()) {
    // wait
    digitalWrite(2, HIGH);
    delay(1000);
    digitalWrite(2, LOW);
    delay(1000);
  }
  
 // 3 times light if connect
  Serial.println("bt connect！");
  for(int i = 0; i < 3; i++) {
    digitalWrite(2, HIGH);
    delay(150);
    digitalWrite(2, LOW);
    delay(150);
  }
  
  bt.println("ready");
}

void StartHallSensor(){

  int HallPin = 4;

  pinMode(HallPin, INPUT_PULLUP);
  
}

void StartFreeROTS(){
  
  commandQueue = xQueueCreate(10 , sizeof(CommandMsg));
  
  Serial.println("Loading FreeRTOS ...");

  xTaskCreatePinnedToCore(
    BTTask,
    "BlueeTooth task",
    8192,
    NULL,
    3,
    NULL,
    1
  );
  Serial.println("Create BTTask Core:1 Priority:3(H)");
  
//   xTaskCreatePinnedToCore(
//     SenserTask,
//     "HallSenser task",
//     2048,
//     NULL,
//     2,
//     NULL,
//     1
//   );

  Serial.println("Create SenserTask Core:1 Priority:2(M)");

  Serial.println("FreeROTS is ready !!!");

}

void initTFT() {
    Serial.println("Initializing TFT...");
    
    pinMode(4, OUTPUT);
    digitalWrite(4, HIGH);
    delay(100);
    
    tft.init();
    tft.setRotation(1);
    tft.setTextWrap(false);
    
    drawFourQuadrants();
    
    Serial.println("TFT initialized");
}

void drawFourQuadrants() {
    tft.fillScreen(TFT_WHITE);
    
    tft.drawFastVLine(120, 0, 240, TFT_BLACK);
    tft.drawFastHLine(0, 120, 240, TFT_BLACK);
    
    uint16_t borderColor = 0x7BEF;  
    tft.drawRect(0, 0, 120, 120, borderColor);
    tft.drawRect(120, 0, 120, 120, borderColor);
    tft.drawRect(0, 120, 120, 120, borderColor);
    tft.drawRect(120, 120, 120, 120, borderColor);
    
    updateTopLeftCorner();
    
    tft.setTextColor(TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(135, 20);
    tft.println("MICL001");
    tft.setCursor(130, 45);
    tft.println("240x240 TFT");
    
    tft.setCursor(15, 140);
    tft.println("bt");
    tft.setCursor(10, 160);
    tft.println("R/G");
    
    tft.setCursor(135, 140);
    tft.println("time");
}

void updateTopLeftCorner() {

    tft.fillRect(1, 1, 118, 118, TFT_WHITE);
    
    int circleX = 60;
    int circleY = 60;
    int radius = 25;
    
    if (circleIsRed) {

        tft.fillCircle(circleX, circleY, radius, TFT_RED);
        tft.drawCircle(circleX, circleY, radius, TFT_BLACK);
        tft.setTextColor(TFT_WHITE);
        tft.setTextSize(2);
        tft.setCursor(circleX - 6, circleY - 8);
        tft.print("R");
    } else {

        tft.fillCircle(circleX, circleY, radius, TFT_GREEN);
        tft.drawCircle(circleX, circleY, radius, TFT_BLACK);
        tft.setTextColor(TFT_WHITE);
        tft.setTextSize(2);
        tft.setCursor(circleX - 6, circleY - 8);
        tft.print("G");
    }
    

    tft.setTextColor(TFT_BLACK);
    tft.setTextSize(1);
    tft.setCursor(15, 95);
    tft.println(btIsOpen ? "bt:YES" : "bt:NO");
    
    tft.setCursor(15, 110);
    tft.println(circleIsRed ? "statu:RED" : "statu:GREEN");
}

