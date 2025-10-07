#include <ESP32Servo.h>
#include <WiFi.h>

// ESC Configuration
const int ESC_PIN = 13;       // ESC signal wire connected to GPIO 13
const int MIN_PULSE = 1000;   // Full Reverse
const int NEUTRAL = 1500;     // Stop
const int MAX_PULSE = 2000;   // Full Forward

Servo esc;                    // create a servo object for esc
int currentSpeed = NEUTRAL;    // Start at neutral
int totalSpeed = 1500;
// WiFi Credentials
const char* ssid = "Gech";     // wifi network name
const char* password = "hayat19945154";  //wifi password
WiFiServer server(80);         // webserver run on port 80(HTTP)

void setup() {
  Serial.begin(115200);        // Start serial communication at 115200 baud

  // Initialize ESC
  esc.attach(ESC_PIN, MIN_PULSE, MAX_PULSE);  // Attach ESC to GPIO 13
  esc.writeMicroseconds(NEUTRAL);  // Start at neutral (stop)
  delay(2000);                   // Wait 2 sec for ESC to initialize

  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {  // Wait until connected
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());  // Print ESP32's IP address

  // Start Web Server
  server.begin();
}

void loop() {
  WiFiClient client = server.available();  // Check for incoming clients
  if (client) {
    String request = client.readStringUntil('\r');  // Read HTTP request
    client.flush();  // Clear buffer

    // Handle Speed Change (Slider)
    if (request.indexOf("/speed=") != -1) {
      int speedVal = request.substring(request.indexOf("=") + 1).toInt();
      currentSpeed = constrain(speedVal, MIN_PULSE, MAX_PULSE);   // Limit to 1000-2000
      esc.writeMicroseconds(currentSpeed);   // Update ESC speed
    }
    // Handle Direction Buttons
    else if (request.indexOf("/forward") != -1) {
      currentSpeed = constrain(currentSpeed + 100, NEUTRAL, MAX_PULSE);
      Serial.println("forward speed");
      esc.writeMicroseconds(currentSpeed);
      totalSpeed += 100;
    }
    else if (request.indexOf("/reverse") != -1) {
     currentSpeed = constrain(currentSpeed + 100, NEUTRAL, MAX_PULSE);
      Serial.println("forward speed");
      esc.writeMicroseconds(currentSpeed);
      totalSpeed -= 100;
    }
    else if (request.indexOf("/stop") != -1) {
      currentSpeed = NEUTRAL;
      esc.writeMicroseconds(NEUTRAL);
    }
    // Send HTML Page with Enhanced CSS
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println("Connection: close");
    client.println();
    
    client.println("<!DOCTYPE html>");
    client.println("<html lang='en'>");
    client.println("<head>");
    client.println("<meta charset='UTF-8'>");
    client.println("<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
    client.println("<title>ESP32 Motor Control</title>");
    client.println("<style>");
    client.println(":root {");
    client.println("  --primary: #4361ee;");
    client.println("  --secondary: #3f37c9;");
    client.println("  --accent: #4895ef;");
    client.println("  --light: #f8f9fa;");
    client.println("  --dark: #212529;");
    client.println("  --success: #4cc9f0;");
    client.println("  --danger: #f72585;");
    client.println("  --warning: #f8961e;");
    client.println("  --border-radius: 12px;");
    client.println("  --box-shadow: 0 4px 6px rgba(0, 0, 0, 0.1);");
    client.println("  --transition: all 0.3s ease;");
    client.println("}");
    client.println("body {");
    client.println("  font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;");
    client.println("  background: linear-gradient(135deg, #f5f7fa 0%, #c3cfe2 100%);");
    client.println("  min-height: 100vh;");
    client.println("  margin: 0;");
    client.println("  padding: 2rem;");
    client.println("  display: flex;");
    client.println("  flex-direction: column;");
    client.println("  align-items: center;");
    client.println("  justify-content: center;");
    client.println("  color: var(--dark);");
    client.println("}");
    client.println(".container {");
    client.println("  background: white;");
    client.println("  padding: 2rem;");
    client.println("  border-radius: var(--border-radius);");
    client.println("  box-shadow: var(--box-shadow);");
    client.println("  width: 100%;");
    client.println("  max-width: 500px;");
    client.println("  text-align: center;");
    client.println("}");
    client.println("h1 {");
    client.println("  color: var(--primary);");
    client.println("  margin-bottom: 1.5rem;");
    client.println("}");
    client.println(".speed-display {");
    client.println("  font-size: 1.5rem;");
    client.println("  font-weight: bold;");
    client.println("  margin: 1rem 0;");
    client.println("  color: var(--secondary);");
    client.println("}");
    client.println("input[type='range'] {");
    client.println("  -webkit-appearance: none;");
    client.println("  width: 100%;");
    client.println("  height: 10px;");
    client.println("  border-radius: 5px;");
    client.println("  background: #e0e0e0;");
    client.println("  outline: none;");
    client.println("  margin: 2rem 0;");
    client.println("}");
    client.println("input[type='range']::-webkit-slider-thumb {");
    client.println("  -webkit-appearance: none;");
    client.println("  appearance: none;");
    client.println("  width: 25px;");
    client.println("  height: 25px;");
    client.println("  border-radius: 50%;");
    client.println("  background: var(--primary);");
    client.println("  cursor: pointer;");
    client.println("  transition: var(--transition);");
    client.println("}");
    client.println("input[type='range']::-webkit-slider-thumb:hover {");
    client.println("  background: var(--secondary);");
    client.println("  transform: scale(1.1);");
    client.println("}");
    client.println(".btn-group {");
    client.println("  display: flex;");
    client.println("  flex-direction: column;");
    client.println("  gap: 1rem;");
    client.println("  width: 100%;");
    client.println("  margin-top: 1rem;");
    client.println("}");
    client.println("button {");
    client.println("  padding: 0.8rem 1.5rem;");
    client.println("  border: none;");
    client.println("  border-radius: var(--border-radius);");
    client.println("  font-size: 1rem;");
    client.println("  font-weight: 600;");
    client.println("  cursor: pointer;");
    client.println("  transition: var(--transition);");
    client.println("  display: flex;");
    client.println("  align-items: center;");
    client.println("  justify-content: center;");
    client.println("  gap: 0.5rem;");
    client.println("}");
    client.println(".btn-forward {");
    client.println("  background-color: var(--success);");
    client.println("  color: white;");
    client.println("}");
    client.println(".btn-stop {");
    client.println("  background-color: var(--danger);");
    client.println("  color: white;");
    client.println("}");
    client.println(".btn-reverse {");
    client.println("  background-color: var(--warning);");
    client.println("  color: white;");
    client.println("}");
    client.println("button:hover {");
    client.println("  transform: translateY(-2px);");
    client.println("  box-shadow: 0 4px 8px rgba(0, 0, 0, 0.2);");
    client.println("}");
    client.println("button:active {");
    client.println("  transform: translateY(0);");
    client.println("}");
    client.println(".status {");
    client.println("  margin-top: 2rem;");
    client.println("  padding: 0.5rem;");
    client.println("  border-radius: var(--border-radius);");
    client.println("  background-color: rgba(0, 0, 0, 0.05);");
    client.println("  font-size: 0.9rem;");
    client.println("}");
    client.println("</style>");
    client.println("</head>");
    client.println("<body>");
    client.println("<div class='container'>");
    client.println("<h1>ESP32 Brushless Motor Control</h1>");
    client.println("<div class='speed-display'>Speed: " + String(totalSpeed) + "µs</div>");
    client.println("<input type='range' min='" + String(MIN_PULSE) + "' max='" + String(MAX_PULSE) + "' value='" + String(totalSpeed) + "' onchange='updateSpeed(this.value)'/>");
    client.println("<div class='btn-group'>");
    client.println("<button class='btn-forward' onclick=\"window.location.href='/forward'\">▲ Forward</button>");
    client.println("<button class='btn-stop' onclick=\"window.location.href='/stop'\">■ Stop</button>");
    client.println("<button class='btn-reverse' onclick=\"window.location.href='/reverse'\">▼ Reverse</button>");
    client.println("</div>");
    client.println("<div class='status'>Connected to: " + String(ssid) + "<br>IP: " + WiFi.localIP().toString() + "</div>");
    client.println("</div>");
    client.println("<script>");
    client.println("function updateSpeed(val) {");
    client.println("  document.querySelector('.speed-display').textContent = 'Speed: ' + val + 'µs';");
    client.println("  fetch('/speed=' + val).catch(err => console.log(err));");
    client.println("}");
    client.println("</script>");
    client.println("</body>");
    client.println("</html>");
    
    delay(10);
  }
}