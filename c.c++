
#include <Servo.h>


#define BLUETOOTH_RX 19
#define BLUETOOTH_TX 18
#define SERVO_FRENTE_ESQ 2
#define SERVO_FRENTE_DIR 3
#define SERVO_TRAS_ESQ 4
#define SERVO_TRAS_DIR 5
#define SERVO_EXPRESSAO 6
#define ULTRASONIC_TRIG 7
#define ULTRASONIC_ECHO 8
#define TRIMPOT_PIN 12
#define SOUND_SENSOR_1 A0
#define SOUND_SENSOR_2 A1
#define LIMIAR_SOM 500
#define BOTAO_MODO_CALMA 22
#define BOTAO_MODO_FELIZ 23
#define BOTAO_MODO_ALERTA 24
#define BOTAO_PARAR 25
#define BOTAO_INICIAR 26
#define LED_1 40
#define LED_2 41
#define LED_3 42
#define LED_4 43


Servo servoFrenteEsq, servoFrenteDir, servoTrasEsq, servoTrasDir, servoExpressao;

long duracao, distancia;
char comandoBluetooth;
int velocidadeBase = 0;
int velocidadeMaxima = 45;
bool modoExploracao = false;


unsigned long tempoUltimaAcao = 0;
const long TEMPO_TEDIO = 30000;


void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);


  pinMode(ULTRASONIC_TRIG, OUTPUT);
  pinMode(LED_1, OUTPUT); pinMode(LED_2, OUTPUT); pinMode(LED_3, OUTPUT); pinMode(LED_4, OUTPUT);
  pinMode(ULTRASONIC_ECHO, INPUT);
  pinMode(TRIMPOT_PIN, INPUT_PULLUP);
  pinMode(BOTAO_MODO_CALMA, INPUT_PULLUP);
  pinMode(BOTAO_MODO_FELIZ, INPUT_PULLUP);
  pinMode(BOTAO_MODO_ALERTA, INPUT_PULLUP);
  pinMode(BOTAO_PARAR, INPUT_PULLUP);
  pinMode(BOTAO_INICIAR, INPUT_PULLUP);


  servoFrenteEsq.attach(SERVO_FRENTE_ESQ);
  servoFrenteDir.attach(SERVO_FRENTE_DIR);
  servoTrasEsq.attach(SERVO_TRAS_ESQ);
  servoTrasDir.attach(SERVO_TRAS_DIR);
  servoExpressao.attach(SERVO_EXPRESSAO);

  parar();
  servoExpressao.write(90);
  tempoUltimaAcao = millis(); 
  Serial.println("Cachorro-Robo V4.0 Inicializado. Au au!");
}


void loop() {
  if (digitalRead(TRIMPOT_PIN) == LOW) { velocidadeMaxima = 90; } else { velocidadeMaxima = 45; }

  gerenciarEntradas(); /
  gerenciarComportamentoAutonomo(); 
  
  delay(50); 
}


void gerenciarEntradas() {
  
  if (digitalRead(BOTAO_MODO_CALMA) == LOW) { acaoUsuario(); modoCalma(); return; }
  if (digitalRead(BOTAO_MODO_FELIZ) == LOW) { acaoUsuario(); modoFeliz(); return; }
  if (digitalRead(BOTAO_MODO_ALERTA) == LOW) { acaoUsuario(); modoAlerta(); return; }
  if (digitalRead(BOTAO_PARAR) == LOW) { acaoUsuario(); parar(); return; }
  if (digitalRead(BOTAO_INICIAR) == LOW) { acaoUsuario(); frente(velocidadeMaxima / 2); return; }

 
  if (Serial1.available()) {
    comandoBluetooth = Serial1.read();
    Serial.print("Comando Bluetooth: "); Serial.println(comandoBluetooth);
    acaoUsuario();

    switch (comandoBluetooth) {
      case 'F': modoExploracao = false; frente(velocidadeMaxima); break;
      case 'S': modoExploracao = false; parar(); break;
      case 'L': modoExploracao = false; girarEsquerda(velocidadeMaxima); break;
      case 'R': modoExploracao = false; girarDireita(velocidadeMaxima); break;
      case 'E': modoExploracao = true; frente(velocidadeMaxima / 2); Serial.println("Modo Exploracao Ativado!"); break;
      case 'C': modoExploracao = false; modoCalma(); break;
      case 'H': modoExploracao = false; modoFeliz(); break;
      case 'A': modoExploracao = false; modoAlerta(); break;
    }
  }
}

void gerenciarComportamentoAutonomo() {
  if (somAltoDetectado()) {
    modoAssustado();
    return;
  }

  if (velocidadeBase > 0 || modoExploracao) {
    if (lerDistancia() < 25) {
      desviarDeObstaculo();
      if (modoExploracao) { frente(velocidadeMaxima / 2); } 
    }
  }

  if (velocidadeBase == 0 && !modoExploracao && (millis() - tempoUltimaAcao > TEMPO_TEDIO)) {
    modoEntediado();
  }
}

void acaoUsuario() {
  tempoUltimaAcao = millis(); 
  modoExploracao = false;    
}



void parar() { }
void frente(int v) {  }
void girarDireita(int v) {  }
void girarEsquerda(int v) {  }
long lerDistancia() {  }
bool somAltoDetectado() {  }

void desviarDeObstaculo() {
  Serial.println("Opa! Deixa eu ver pra onde ir...");
  parar();
  delay(300);
  servoExpressao.write(0); delay(500);
  long distDir = lerDistancia();
  servoExpressao.write(180); delay(500); 
  long distEsq = lerDistancia();
  servoExpressao.write(90); delay(300); 

  if (distDir > distEsq && distDir > 25) {
    Serial.println("Direita parece melhor!");
    girarDireita(velocidadeMaxima); delay(800);
  } else if (distEsq > 25) {
    Serial.println("Esquerda parece melhor!");
    girarEsquerda(velocidadeMaxima); delay(800);
  } else {
    Serial.println("Estou encurralado! Dando re...");
   
    girarDireita(velocidadeMaxima); delay(1200); 
  }
  parar();
}



void modoCalma() {  }
void modoAlerta() {  }
void modoAssustado() {  }

void modoFeliz() {
  parar();
  Serial.println("Dancinha da felicidade! Au au!");
  for(int i=0; i<2; i++) {
    servoExpressao.write(135); girarDireita(70); delay(250);
    girarEsquerda(70); delay(250);
    servoExpressao.write(45); girarDireita(70); delay(250);
    girarEsquerda(70); delay(250);
  }
  parar();
  servoExpressao.write(90);
}

void modoEntediado() {
  Serial.println("Aff, que tedio... Ei, to aqui!");
  acaoUsuario(); 
  servoExpressao.write(70); delay(800);
  servoExpressao.write(110); delay(800);
  servoExpressao.write(90);
  for (int i=0; i<4; i++) { digitalWrite(LED_1+i, HIGH); }
  delay(150);
  for (int i=0; i<4; i++) { digitalWrite(LED_1+i, LOW); }
}
