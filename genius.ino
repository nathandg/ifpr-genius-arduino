// --- Mapeamento de Pinos ---
#define BtnAzul     2 
#define BtnAmarelo  3 
#define BtnVerde    4 
#define BtnVermelho 5 
#define Azul        7 
#define Amarelo     8 
#define Verde       9 
#define Vermelho    10 
#define Buzzer      12 

// --- Configurações do Jogo ---
#define MAX_SEQUENCE_LENGTH 4 

// --- Definição das Cores ---
#define RED    0 
#define BLUE   1 
#define GREEN  2 
#define YELLOW 3 

// --- Estados do Jogo ---
#define WAITING_FOR_START 0 
#define PLAYING           1 
#define GAME_OVER         2 
#define WIN               3 

// --- Variáveis Globais ---
int gameState = PLAYING; 


int randomColor() 
{ 
  int random_number = random(0, 4); 
  return random_number; 
} 

int sequence[MAX_SEQUENCE_LENGTH];

void setAllLeds(int state) { 
  digitalWrite(Vermelho, state); 
  digitalWrite(Azul, state); 
  digitalWrite(Verde, state); 
  digitalWrite(Amarelo, state); 
} 

// Música de vitória
int MusicaVitoria() 
{ 
  setAllLeds(HIGH); 
  tone(Buzzer, 500); delay(200); noTone(Buzzer); delay(100); 
  tone(Buzzer, 500); delay(200); noTone(Buzzer); delay(35); 
  tone(Buzzer, 550); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 500); delay(200); noTone(Buzzer); delay(350); 
  tone(Buzzer, 650); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 600); delay(200); noTone(Buzzer); delay(750); 
  tone(Buzzer, 500); delay(200); noTone(Buzzer); delay(100); 
  tone(Buzzer, 500); delay(200); noTone(Buzzer); delay(35); 
  tone(Buzzer, 550); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 500); delay(200); noTone(Buzzer); delay(350); 
  tone(Buzzer, 700); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 650); delay(200); noTone(Buzzer); delay(750); 
  tone(Buzzer, 550); delay(200); noTone(Buzzer); delay(100); 
  tone(Buzzer, 550); delay(200); noTone(Buzzer); delay(100); 
  tone(Buzzer, 850); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 750); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 650); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 600); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 550); delay(200); noTone(Buzzer); delay(750); 
  tone(Buzzer, 850); delay(200); noTone(Buzzer); delay(100); 
  tone(Buzzer, 850); delay(200); noTone(Buzzer); delay(35); 
  tone(Buzzer, 800); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 650); delay(200); noTone(Buzzer); delay(350); 
  tone(Buzzer, 700); delay(200); noTone(Buzzer); delay(300); 
  tone(Buzzer, 650); delay(200); noTone(Buzzer); delay(750); 
  delay(1000); 
  setAllLeds(LOW); 
  return 0; 
} 

// Música de Derrota
int MusicaDerrota() 
{ 
  tone(Buzzer, 450); delay(150); 
  tone(Buzzer, 400); delay(150); 
  tone(Buzzer, 450); delay(1000); noTone(Buzzer); delay(500); 
  tone(Buzzer, 450); delay(100); 
  tone(Buzzer, 400); delay(100); 
  tone(Buzzer, 350); delay(100); 
  tone(Buzzer, 300); delay(100); 
  tone(Buzzer, 250); delay(500); 
  tone(Buzzer, 275); delay(1000); noTone(Buzzer); 
  delay(1000); 
  return 0; 
} 

void setup() 
{ 
  Serial.begin(9600); 
  pinMode(Vermelho, OUTPUT); 
  randomSeed(analogRead(A0)); 
  pinMode(Azul, OUTPUT); 
  pinMode(Verde, OUTPUT); 
  pinMode(Amarelo, OUTPUT); 
  pinMode(BtnVermelho, INPUT); 
  pinMode(BtnAzul, INPUT); 
  pinMode(BtnVerde, INPUT); 
  pinMode(BtnAmarelo, INPUT);
 
  pinMode(Buzzer, OUTPUT);
  
  // Inicializa a sequência
  for(int i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
    sequence[i] = -1;
  }
  sequence[0] = randomColor();
  Serial.println("[DEBUG] Setup completo"); 
} 

int readButtons() 
{ 
  if (digitalRead(BtnVermelho) == HIGH) return RED; 
  if (digitalRead(BtnAzul) == HIGH) return BLUE; 
  if (digitalRead(BtnVerde) == HIGH) return GREEN; 
  if (digitalRead(BtnAmarelo) == HIGH) return YELLOW; 
  return -1; // No button pressed 
} 

void showPressedButtonWithLed(int color) 
{ 
  Serial.print("[DEBUG] LED aceso: "); Serial.println(color); 
  switch (color) 
  { 
    case RED: 
      digitalWrite(Vermelho, HIGH); tone(Buzzer, 300); delay(500); noTone(Buzzer); digitalWrite(Vermelho, LOW); 
      break; 
    case BLUE: 
      digitalWrite(Azul, HIGH); tone(Buzzer, 320); delay(500); noTone(Buzzer); digitalWrite(Azul, LOW); 
      break; 
    case GREEN: 
      digitalWrite(Verde, HIGH); tone(Buzzer, 340); delay(500); noTone(Buzzer); digitalWrite(Verde, LOW); 
      break; 
    case YELLOW: 
      digitalWrite(Amarelo, HIGH); tone(Buzzer, 360); delay(500); noTone(Buzzer); digitalWrite(Amarelo, LOW); 
      break; 
  } 
} 

void runSequence() { 
  int i = 0; 
  Serial.print("[DEBUG] Rodando sequência: "); 
  while (i < MAX_SEQUENCE_LENGTH && sequence[i] != -1) { 
    Serial.print(sequence[i]); Serial.print(" "); 
    showPressedButtonWithLed(sequence[i]); 
    delay(500); 
    i++; 
  } 
  Serial.println(); 
} 

void readAndCheckPlayerInput() 
{ 
  int currentLength = 0;
  while(currentLength < MAX_SEQUENCE_LENGTH && sequence[currentLength] != -1) {
    currentLength++;
  }

  Serial.println("[DEBUG] Aguardando entrada do jogador...");
  for (int i = 0; i < currentLength; i++)
  {
    int buttonPressed = -1;
    // Espera até que um botão seja pressionado
    while (buttonPressed == -1)
    {
      buttonPressed = readButtons();
      delay(10);
    }
    
    showPressedButtonWithLed(buttonPressed);
    Serial.print("[DEBUG] Jogador pressionou: "); Serial.println(buttonPressed);

    if (buttonPressed != sequence[i])
    {
      Serial.print("[DEBUG] Erro na posição "); Serial.println(i);
      gameState = GAME_OVER;
      return; 
    }

    while (readButtons() != -1) { delay(10); }
  }

  // Se chegou até aqui, o jogador acertou a rodada.
  Serial.println("[DEBUG] Sequência correta!");
  delay(500);

  if (currentLength == MAX_SEQUENCE_LENGTH) {
    Serial.println("[DEBUG] Jogador venceu!");
    gameState = WIN;
  } else {
    sequence[currentLength] = randomColor();
    Serial.println("[DEBUG] Próxima rodada, sequência aumentada");
  }
} 

void resetGame() 
{ 
  for (int i = 0; i < MAX_SEQUENCE_LENGTH; i++) 
  { 
    sequence[i] = -1; 
  } 
  sequence[0] = randomColor(); 
  Serial.println("[DEBUG] Jogo reiniciado");
  gameState = PLAYING; // Muda o estado para PLAYING para recomeçar
} 

void loop() 
{ 
  Serial.print("[DEBUG] Estado do jogo: "); Serial.println(gameState); 
  switch (gameState) 
  { 
    case WIN: 
      MusicaVitoria(); 
      resetGame(); 
      break; 
    case PLAYING: 
      delay(1000); 
      runSequence(); 
      readAndCheckPlayerInput();
      break; 
    case GAME_OVER: 
      MusicaDerrota(); 
      resetGame(); 
      break; 
    default: 
      break; 
  } 
}