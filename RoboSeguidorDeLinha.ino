// ------------------------------
// CONFIGURAÇÃO
// ------------------------------
#define sensorE 3 
#define sensorD 2

#define motorE1 5
#define motorE2 6
#define motorD1 9
#define motorD2 10

int vel_base = 140;        // Velocidade padrão
int vel_interna = 70;      // Velocidade do motor interno da curva
int vel_busca = 80;        // Velocidade ao procurar a linha

int filtroMinimo = 3;      // Nº minimo de leituras iguais para confirmar mudança, vai fazer 3 leituras antes de fazer qualquer mudança 

// Estados dos sensores estabilizados
int E_filtrado = 0;
int D_filtrado = 0;

int ultimoE = 0, ultimoD = 0;
int countE = 0, countD = 0;

// Memória da última direção tomada
int ultimoMovimento = 0;  // -1 = esquerda, +1 = direita, 0 = frente

// ------------------------------
// SETUP
// ------------------------------
void setup() {
  Serial.begin(9600);

  pinMode(sensorE, INPUT);
  pinMode(sensorD, INPUT);
  
  pinMode(motorE1, OUTPUT);
  pinMode(motorE2, OUTPUT);
  pinMode(motorD1, OUTPUT);
  pinMode(motorD2, OUTPUT);

  Serial.println("Robo seguidor de linha - Versão Minuciosa");
}

// ------------------------------
// FUNÇÃO DE FILTRAGEM DIGITAL (debounce)
// ------------------------------
int filtrar(int leitura, int &ultimo, int &count) {
  if (leitura == ultimo) {
    count = 0;  
    return ultimo;  
  }

  count++;
  if (count >= filtroMinimo) {
    ultimo = leitura;
    count = 0;
  }
  return ultimo;
}

// ------------------------------
// LOOP PRINCIPAL
// ------------------------------
void loop() {
  int E = filtrar(digitalRead(sensorE), ultimoE, countE);
  int D = filtrar(digitalRead(sensorD), ultimoD, countD);

  Serial.print("E: "); Serial.print(E);
  Serial.print("  D: "); Serial.print(D);
  Serial.print("  -> ");

  // ------------------------------
  // LÓGICA PRINCIPAL
  // ------------------------------
  if (E == 0 && D == 0) {
    frente();
    ultimoMovimento = 0;
    Serial.println("Frente");
  }
  // ------------------------------
  // CURVA À ESQUERDA
  // ------------------------------
  else if (E == 0 && D == 1) {
    esquerda();
    ultimoMovimento = -1;
    Serial.println("Esquerda");
  }
  // ------------------------------
  // CURVA À DIREITA
  // ------------------------------
  else if (E == 1 && D == 0) {
    direita();
    ultimoMovimento = +1;
    Serial.println("Direita");
  }
  // ------------------------------
  // LINHA PERDIDA → recuperação inteligente
  // ------------------------------
  else {
    Serial.print("Perdeu linha. Recuperando: ");
    
    if (ultimoMovimento == -1) {
      Serial.println("buscando ESQUERDA");
      buscaEsquerda();
    } 
    else if (ultimoMovimento == +1) {
      Serial.println("buscando DIREITA");
      buscaDireita();
    } 
    else {
      Serial.println("buscando FRENTE");
      frente();
    }
  }
}

// ------------------------------
// MOVIMENTOS
// ------------------------------
void frente() {
  analogWrite(motorE1, vel_base);
  analogWrite(motorE2, 0);
  analogWrite(motorD1, vel_base);
  analogWrite(motorD2, 0);
}

void esquerda() {
  analogWrite(motorE1, vel_interna); // motor interno reduzido
  analogWrite(motorE2, 0);
  analogWrite(motorD1, vel_base);
  analogWrite(motorD2, 0);
}

void direita() {
  analogWrite(motorE1, vel_base);
  analogWrite(motorE2, 0);
  analogWrite(motorD1, vel_interna); // motor interno reduzido
  analogWrite(motorD2, 0);
}

void buscaEsquerda() {
  analogWrite(motorE1, 0);
  analogWrite(motorE2, vel_busca);
  analogWrite(motorD1, vel_busca);
  analogWrite(motorD2, 0);
}

void buscaDireita() {
  analogWrite(motorE1, vel_busca);
  analogWrite(motorE2, 0);
  analogWrite(motorD1, 0);
  analogWrite(motorD2, vel_busca);
}

void stop() {
  analogWrite(motorE1, 0);
  analogWrite(motorE2, 0);
  analogWrite(motorD1, 0);
  analogWrite(motorD2, 0);
}
