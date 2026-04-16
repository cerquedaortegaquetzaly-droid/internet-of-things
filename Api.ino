#include <esp_wifi.h>
#include <WebServer.h>
#include <esp_http_client.h>
#include <ArduinoJson.h> //para ue nos deje usar json

const char* ssid = "ALUMNOS TEC";
const char* password = "";

WebServer server (80);

const char* htmlPage = R"rawliteral()rawliteral";
<!DOCTYPE html>
    <head>
        </style>
    </head>
    <body>
        <h1>Temperatura actual rn Puebla</h1>
        <p id="tempValue">-----</p>
        <script>
            function updateWeather(){
                fetch('/weat')
                .then(response => response.text()) //se uso una funi flecha de java
                .then(data=>
                    document.getElmentById('tempValue')
                    .innerText = data + "^C" //cambiar por grados
                )
            }
        </script>
    </bodybody>
</html>

void handleWeather(){
  if(WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    float longitud =19.04;
    String url = "https://api.open-meto.com/v1/forecast?latitude="+ //aqui va la direccion de la API, esta en res por eso va /version de la api
                  string(latitude,2)+
                  "&longitude="+String(longitude,2)+
                  "&current_weather="+
                  String(current_weather ? "true":"false");
    http.begin(url);
    int httpCode = http.GET(); //iniciamos una peticion get
    //si nos da una resp mayor de 0 es que si se hizo

    if(httpCode > 0){
      String payload = http.getString(); //nos regresa un jason
      StaticJsonDocument<1024> doc;

      DeserializationError error = deserializeJson(doc,payload); 

      if(!error ){
        float temperatura = doc["current_whater"]["temperature"];

        server.send(200,"text/plain",String(temperatura));
        http.end();
        return
      }

    }
    http.end();

  }
  server.send(200, "text/plain", "ERROR");//tambien se puedem mandar como html pero en este caso solo queremos que sea un mensaje
}

void setup() {
  Serial.begin();inicializar la comunicacion serial 
  Wifi.begin(ssid, password);

  Serial.print("Conectandoa Wifi...")
  while (Wifi.status() !=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("/nConectado!");
  Serial.println("IP del Servidor: ");
  Serial.printlN(Wifi.local)
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
