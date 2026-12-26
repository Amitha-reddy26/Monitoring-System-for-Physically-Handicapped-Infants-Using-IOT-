/*
 * InfantCare - IoT Motion Monitoring Prototype
 *
 * Microcontroller: ESP32
 * Sensor: MPU6050
 * Communication: I2C and Wi-Fi
 *
 * Educational bench prototype.
 * Not validated for infant monitoring or medical use.
 */

 #include <Wire.h>
 #include <WiFi.h>
 #include <WebServer.h>
 #include <Adafruit_MPU6050.h>
 #include <Adafruit_Sensor.h>
 #include <esp_system.h>
 #include <math.h>
 
 // Initialize MPU6050
 
 Adafruit_MPU6050 mpu;
 
 // Initialize web server
 
 WebServer server(80);
 
 // I2C pin configuration
 
 const int SDA_PIN = 21;
 const int SCL_PIN = 22;
 
 // Gravitational acceleration
 
 const float GRAVITY = 9.80665;
 
 // Illustrative motion detection thresholds
 
 const float LOW_ACCELERATION = 0.35;
 const float IMPACT_THRESHOLD = 2.5;
 const float GESTURE_THRESHOLD = 0.8;
 
 const unsigned long IMPACT_WINDOW = 600;
 
 // Accelerometer readings
 
 float accelerationX = 0;
 float accelerationY = 0;
 float accelerationZ = 0;
 
 float totalAcceleration = 0;
 
 // Gyroscope readings
 
 float gyroX = 0;
 float gyroY = 0;
 float gyroZ = 0;
 
 // Sensor temperature
 
 float sensorTemperature = 0;
 
 // Event counters
 
 unsigned long gestureCount = 0;
 unsigned long fallCount = 0;
 
 // Motion detection variables
 
 bool lowAccelerationDetected = false;
 bool gestureDetected = false;
 bool sensorAvailable = false;
 
 // Timing variables
 
 unsigned long lowAccelerationTime = 0;
 unsigned long previousReading = 0;
 unsigned long previousPrint = 0;
 
 const unsigned long SENSOR_INTERVAL = 20;
 const unsigned long PRINT_INTERVAL = 1000;
 
 // Current status
 
 String motionStatus = "Initializing";
 
 
 // Initialize MPU6050 sensor
 
 bool initializeSensor() {
 
     Serial.println("Initializing MPU6050...");
 
     if (!mpu.begin()) {
 
         Serial.println("MPU6050 connection failed.");
 
         Serial.println("Check sensor wiring.");
 
         return false;
 
     }
 
     Serial.println("MPU6050 connected.");
 
     // Configure accelerometer range
 
     mpu.setAccelerometerRange(
         MPU6050_RANGE_8_G
     );
 
     // Configure gyroscope range
 
     mpu.setGyroRange(
         MPU6050_RANGE_500_DEG
     );
 
     // Configure digital filter
 
     mpu.setFilterBandwidth(
         MPU6050_BAND_21_HZ
     );
 
     return true;
 
 }
 
 
 // Initialize local Wi-Fi access point
 
 void initializeWiFi() {
 
     WiFi.mode(WIFI_AP);
 
     // Generate a temporary password on startup
 
     String password =
         String(esp_random(), HEX) +
         String(esp_random(), HEX) +
         "IoT8";
 
     bool connected = WiFi.softAP(
         "InfantCare-Demo",
         password.c_str()
     );
 
     if (connected) {
 
         Serial.println("Wi-Fi access point started.");
 
         Serial.print("Network: ");
 
         Serial.println("InfantCare-Demo");
 
         Serial.print("Temporary password: ");
 
         Serial.println(password);
 
         Serial.print("IP Address: ");
 
         Serial.println(WiFi.softAPIP());
 
     } else {
 
         Serial.println("Wi-Fi initialization failed.");
 
     }
 
 }
 
 
 // Read accelerometer and gyroscope data
 
 bool readSensorData() {
 
     sensors_event_t acceleration;
 
     sensors_event_t gyroscope;
 
     sensors_event_t temperature;
 
     if (!mpu.getEvent(
         &acceleration,
         &gyroscope,
         &temperature
     )) {
 
         motionStatus = "Sensor Read Error";
 
         lowAccelerationDetected = false;
 
         gestureDetected = false;
 
         return false;
 
     }
 
     // Convert acceleration from m/s² to g
 
     accelerationX =
         acceleration.acceleration.x / GRAVITY;
 
     accelerationY =
         acceleration.acceleration.y / GRAVITY;
 
     accelerationZ =
         acceleration.acceleration.z / GRAVITY;
 
     // Gyroscope values in radians per second
 
     gyroX = gyroscope.gyro.x;
 
     gyroY = gyroscope.gyro.y;
 
     gyroZ = gyroscope.gyro.z;
 
     // Internal sensor temperature
 
     sensorTemperature = temperature.temperature;
 
     // Calculate acceleration magnitude
 
     totalAcceleration = sqrt(
         accelerationX * accelerationX +
         accelerationY * accelerationY +
         accelerationZ * accelerationZ
     );
 
     return true;
 
 }
 
 
 // Detect motion patterns
 
 void detectMotionPatterns() {
 
     unsigned long currentTime = millis();
 
     // Expire previous low-acceleration event
 
     if (
         lowAccelerationDetected &&
         currentTime - lowAccelerationTime > IMPACT_WINDOW
     ) {
 
         lowAccelerationDetected = false;
 
     }
 
     // Detect low acceleration
 
     if (
         totalAcceleration < LOW_ACCELERATION &&
         !lowAccelerationDetected
     ) {
 
         lowAccelerationDetected = true;
 
         lowAccelerationTime = currentTime;
 
         motionStatus = "Low Acceleration";
 
         Serial.println("Low acceleration detected.");
 
     }
 
     // Detect impact after low acceleration
 
     if (
         lowAccelerationDetected &&
         totalAcceleration > IMPACT_THRESHOLD
     ) {
 
         fallCount++;
 
         lowAccelerationDetected = false;
 
         motionStatus = "Possible Fall Pattern";
 
         Serial.println("-------------------------");
 
         Serial.println("Possible fall pattern");
 
         Serial.print("Acceleration: ");
 
         Serial.println(totalAcceleration);
 
         Serial.println("-------------------------");
 
         return;
 
     }
 
     // Detect tilt gestures
 
     if (
         !lowAccelerationDetected &&
         abs(accelerationX) > GESTURE_THRESHOLD &&
         totalAcceleration > 0.85 &&
         totalAcceleration < 1.15
     ) {
 
         if (!gestureDetected) {
 
             gestureCount++;
 
             gestureDetected = true;
 
             Serial.println("Tilt gesture detected.");
 
         }
 
         motionStatus = "Gesture Detected";
 
         return;
 
     }
 
     // Reset gesture state
 
     if (abs(accelerationX) < 0.4) {
 
         gestureDetected = false;
 
     }
 
     // Classify general activity
 
     if (lowAccelerationDetected) {
 
         motionStatus = "Low Acceleration";
 
     }
 
     else if (
         abs(totalAcceleration - 1.0) > 0.2 ||
         abs(gyroX) > 0.5 ||
         abs(gyroY) > 0.5 ||
         abs(gyroZ) > 0.5
     ) {
 
         motionStatus = "Movement Detected";
 
     }
 
     else {
 
         motionStatus = "Idle";
 
     }
 
 }
 
 
 // Display readings in Serial Monitor
 
 void printSensorData() {
 
     Serial.println("===== Sensor Readings =====");
 
     if (!sensorAvailable) {
 
         Serial.println("Sensor unavailable");
 
         return;
 
     }
 
     Serial.print("X-Axis: ");
     Serial.print(accelerationX);
     Serial.println(" g");
 
     Serial.print("Y-Axis: ");
     Serial.print(accelerationY);
     Serial.println(" g");
 
     Serial.print("Z-Axis: ");
     Serial.print(accelerationZ);
     Serial.println(" g");
 
     Serial.print("Total Acceleration: ");
     Serial.print(totalAcceleration);
     Serial.println(" g");
 
     Serial.print("Gyroscope X: ");
     Serial.println(gyroX);
 
     Serial.print("Gyroscope Y: ");
     Serial.println(gyroY);
 
     Serial.print("Gyroscope Z: ");
     Serial.println(gyroZ);
 
     Serial.print("Sensor Temperature: ");
     Serial.print(sensorTemperature);
     Serial.println(" C");
 
     Serial.print("Motion Status: ");
     Serial.println(motionStatus);
 
     Serial.print("Gesture Count: ");
     Serial.println(gestureCount);
 
     Serial.print("Fall Pattern Count: ");
     Serial.println(fallCount);
 
     Serial.println("===========================");
 
 }
 
 
 // Create JSON API for sensor readings
 
 void handleSensorData() {
 
     if (!sensorAvailable) {
 
         server.send(
             503,
             "application/json",
             "{\"error\":\"Sensor unavailable\"}"
         );
 
         return;
 
     }
 
     String json = "{";
 
     json += "\"x\":" +
         String(accelerationX, 2) + ",";
 
     json += "\"y\":" +
         String(accelerationY, 2) + ",";
 
     json += "\"z\":" +
         String(accelerationZ, 2) + ",";
 
     json += "\"acceleration\":" +
         String(totalAcceleration, 2) + ",";
 
     json += "\"gyroX\":" +
         String(gyroX, 2) + ",";
 
     json += "\"gyroY\":" +
         String(gyroY, 2) + ",";
 
     json += "\"gyroZ\":" +
         String(gyroZ, 2) + ",";
 
     json += "\"sensorTemperature\":" +
         String(sensorTemperature, 2) + ",";
 
     json += "\"motionStatus\":\"" +
         motionStatus + "\",";
 
     json += "\"gestureCount\":" +
         String(gestureCount) + ",";
 
     json += "\"fallCount\":" +
         String(fallCount);
 
     json += "}";
 
     server.send(
         200,
         "application/json",
         json
     );
 
 }
 
 
 // Local ESP32 monitoring webpage
 
 void handleRoot() {
 
     String html = R"rawliteral(
 
     <!DOCTYPE html>
 
     <html lang="en">
 
     <head>
 
         <meta charset="UTF-8">
 
         <meta name="viewport"
               content="width=device-width, initial-scale=1.0">
 
         <title>InfantCare Sensor Dashboard</title>
 
         <style>
 
             body {
                 background: #f1f5f9;
                 font-family: Arial, sans-serif;
                 padding: 25px;
                 color: #1e293b;
             }
 
             .container {
                 max-width: 600px;
                 margin: auto;
                 background: white;
                 padding: 25px;
                 border-radius: 18px;
             }
 
             h1 {
                 color: #2563eb;
             }
 
             .reading {
                 background: #eff6ff;
                 padding: 15px;
                 margin: 12px 0;
                 border-radius: 10px;
             }
 
             .warning {
                 color: #991b1b;
                 background: #fee2e2;
                 padding: 15px;
                 border-radius: 10px;
             }
 
         </style>
 
     </head>
 
     <body>
 
         <div class="container">
 
             <h1>InfantCare</h1>
 
             <h3>ESP32 Sensor Dashboard</h3>
 
             <p class="warning">
                 Educational bench prototype only.
                 Never use for infant safety monitoring.
             </p>
 
             <div id="readings">
 
                 Loading sensor readings...
 
             </div>
 
         </div>
 
         <script>
 
             async function loadData() {
 
                 const readings =
                     document.getElementById("readings");
 
                 try {
 
                     const response =
                         await fetch("/data");
 
                     if (!response.ok) {
                         throw new Error("Sensor unavailable");
                     }
 
                     const data = await response.json();
 
                     readings.replaceChildren();
 
                     const values = [
 
                         ["X-Axis", data.x + " g"],
 
                         ["Y-Axis", data.y + " g"],
 
                         ["Z-Axis", data.z + " g"],
 
                         ["Acceleration",
                          data.acceleration + " g"],
 
                         ["Motion", data.motionStatus],
 
                         ["Gestures", data.gestureCount],
 
                         ["Possible Fall Patterns",
                          data.fallCount]
 
                     ];
 
                     values.forEach(([label, value]) => {
 
                         const row =
                             document.createElement("div");
 
                         row.className = "reading";
 
                         row.textContent =
                             label + ": " + value;
 
                         readings.appendChild(row);
 
                     });
 
                 } catch (error) {
 
                     readings.textContent =
                         "Sensor data unavailable.";
 
                 }
 
                 setTimeout(loadData, 1000);
 
             }
 
             loadData();
 
         </script>
 
     </body>
 
     </html>
 
     )rawliteral";
 
     server.send(200, "text/html", html);
 
 }
 
 
 // Configure web server routes
 
 void initializeWebServer() {
 
     server.on("/", HTTP_GET, handleRoot);
 
     server.on("/data", HTTP_GET, handleSensorData);
 
     server.onNotFound([]() {
 
         server.send(
             404,
             "text/plain",
             "Page not found"
         );
 
     });
 
     server.begin();
 
     Serial.println("Web server started.");
 
 }
 
 
 // Arduino setup function
 
 void setup() {
 
     Serial.begin(115200);
 
     delay(1000);
 
     Serial.println("Starting InfantCare prototype...");
 
     // Initialize I2C communication
 
     Wire.begin(SDA_PIN, SCL_PIN);
 
     sensorAvailable = initializeSensor();
 
     if (!sensorAvailable) {
 
         motionStatus = "Sensor Unavailable";
 
         Serial.println("Check MPU6050 connection.");
 
         while (true) {
 
             delay(1000);
 
         }
 
     }
 
     initializeWiFi();
 
     initializeWebServer();
 
     Serial.println("Initialization complete.");
 
 }
 
 
 // Main execution loop
 
 void loop() {
 
     server.handleClient();
 
     unsigned long currentTime = millis();
 
     // Read sensor approximately every 20 ms
 
     if (
         currentTime - previousReading >= SENSOR_INTERVAL
     ) {
 
         previousReading = currentTime;
 
         sensorAvailable = readSensorData();
 
         if (sensorAvailable) {
 
             detectMotionPatterns();
 
         }
 
     }
 
     // Print readings every second
 
     if (
         currentTime - previousPrint >= PRINT_INTERVAL
     ) {
 
         previousPrint = currentTime;
 
         printSensorData();
 
     }
 
 }