#include <AsyncTCP.h>
#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

AsyncWebServer server(80);

const char* ssid = "*****"; //your ssid
const char* password = "******"; //your password
String MESSAGE;
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html><head>
  <title>Sam's Controller</title>
  <h1>Controller</h1>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  </head><body>
  <br>
  <p>input your direction </p>
  <form action="/get">
  <label for="direction">direction</label><br>
  <input type="text" id="direction" name="direction" ><br>
  <input type="submit" value="Submit">
  </form><br>
</body></html>)rawliteral";
//basic html to take inputs from user side

int motor1Pin1 = 27; 
int motor1Pin2 = 26; 
int motor2Pin1 = 25; 
int motor2Pin2 = 13; 
//choosing pins for direction of motors 1 and 2 

int enable1Pin = 14; 
int enable2Pin = 12;
//choosing pins for the speed of each motor

void setup() {
 pinMode(motor1Pin1,OUTPUT);
 pinMode(motor1Pin2,OUTPUT);
 pinMode(motor2Pin1,OUTPUT);
 pinMode(motor2Pin2,OUTPUT);
 pinMode(enable1Pin,OUTPUT);
 pinMode(enable2Pin,OUTPUT);
//setting pin type
  
  Serial.begin(115200);
  WiFi.begin(ssid, password); 
  //connecting to wifi
  
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("WiFi connecting"); //waiting for the wifi to connec
  }
  
  Serial.println();
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  //shows the IP address of the network

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/html", index_html);
  });
  //creates an http server based on the html and which takes GET requests

 
  server.on("/get", HTTP_GET, [] (AsyncWebServerRequest *request) {
     if(request->hasParam("direction")){
       String dir = request->getParam("direction")->value();
              //looks for the parameter "direction" in the get request and checks the value of the parameter 
     if(dir=="L"){
  analogWrite(enable1Pin,128);
  analogWrite(enable2Pin,128);
       
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW); 
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);
  }
   else if(dir=="R"){
  analogWrite(enable1Pin,128);
  analogWrite(enable2Pin,128);
     
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH); 
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
  }
   else if(dir=="F"){
  analogWrite(enable1Pin,128);
  analogWrite(enable2Pin,128);
     
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH); 
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);
  }
   else if(dir=="B"){
  analogWrite(enable1Pin,128);
  analogWrite(enable2Pin,128);
     
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor1Pin1, HIGH); 
  digitalWrite(motor2Pin2, LOW);
  digitalWrite(motor2Pin1, HIGH);
  }
  else if(dir=="s"){
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor1Pin1, LOW); 
  digitalWrite(motor2Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  }
  }
//based on the value of the parameter "direction" gives the motor right, left, forward, backward or stop input
    
    request->send(200, "text/html", "HTTP GET request sent to your ESP on input field <a href='/'>Go back</a>");});
  //provides a link to go back to the original control panel page
  
  server.begin();
   
  

}

void loop(){
}
