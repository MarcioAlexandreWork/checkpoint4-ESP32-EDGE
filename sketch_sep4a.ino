// ESPK1
// Fábio Apolinário 561828
// Leonardo Lopes 562171
// Márcio Alexandre 566238


#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ThingSpeak.h>



#define DHTTYPE 11
#define DHTPIN 18

DHT dht(DHTPIN, DHTTYPE);



#define SSID "FIAP-IOT"//Definir a rede na faculdade
#define PASSWORD "F!@p25.IOT" //Definir a senha na faculdade
#define APIKEY "JSD8JU4UFM66B381" //API
#define ID_def 3051668



char ssid[] = SSID;   //Rede
char pass[] = PASSWORD;   //Senha
WiFiClient  client;





int ID = ID_def;
const char * myWriteAPIKey = APIKEY;



void setup() {
  Serial.begin(115200);  //Inicializar o serial
  dht.begin();
  WiFi.mode(WIFI_STA);   
  ThingSpeak.begin(client);  // Inicializar o ThingSpeak
  // Connect or reconnect to WiFi
  if(WiFi.status() != WL_CONNECTED){ //Se os status de Wifi não estiverem conectatos, tentar conecatar
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(SSID);
    while(WiFi.status() != WL_CONNECTED){ //Colocar em loop até que a conecção seja feita
      WiFi.begin(ssid, pass); //Wifi beguin rede e senha
      Serial.print(".");
      delay(5000);     
    } 
    Serial.println("\nConnectado.");
  }
}




void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int sen = digitalRead(19);

  ThingSpeak.setField(1, t);
  ThingSpeak.setField(2,h);
  ThingSpeak.setField(3,sen);
  // ThingSpeak.setField(3,sensorValue3);

  if(WiFi.status() == WL_CONNECTED){
    // Write to ThingSpeak. There are up to 8 fields in a channel, allowing you to store up to 8 different
    // pieces of information in a channel.  Here, we write to field 1.
    int httpCode = ThingSpeak.writeFields(3051668, myWriteAPIKey);
    if(httpCode == 200){
      Serial.println("Enviou os dados OK.");

    }
    else{
      Serial.println("Erro ao enviar. HTTP error code " + String(httpCode));
    }
  }
  // change the value
  
 
  
  delay(20000); // Wait 20 seconds to update the channel again
}

