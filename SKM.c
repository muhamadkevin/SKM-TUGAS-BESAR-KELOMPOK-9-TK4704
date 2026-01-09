#include <DHT.h>
#include <PID_v1.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define ENA 9
#define IN1 8
#define IN2 7

double Setpoint, Input, Output;

// Kp Besar agar respon cepat terlihat di grafik
double Kp = 155.89; 
double Ki = 4.09;
double Kd = 1485.48;

// Mode REVERSE untuk Kipas
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, REVERSE);

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // Target 25 (Sesuaikan agar dekat dengan suhu ruangan untuk tes)
  Setpoint = 27.0; 

  myPID.SetMode(AUTOMATIC);
  myPID.SetOutputLimits(0, 255);
}

void loop() {
  double t = dht.readTemperature();
  
  if (isnan(t)) return; // Jangan print apa-apa kalau error

  Input = t;
  myPID.Compute(); 

  // --- BAGIAN INI KUNCINYA ---
  // HANYA kirim angka dipisah spasi. DILARANG ada huruf/kata.
  Serial.print(Setpoint); 
  Serial.print(" ");      // Spasi pemisah
  Serial.print(Input);    
  Serial.print(" ");      // Spasi pemisah
  Serial.println(Output); // Enter (Garis Baru)

  // Motor Driver Logic
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  
  int pwmKu = (int)Output;
  if (pwmKu > 1 && pwmKu < 200) pwmKu = 200; // Batas bawah
  analogWrite(ENA, pwmKu);
  
  // Delay dipercepat jadi 200ms agar grafik bergerak lebih halus
  delay(200); 
}