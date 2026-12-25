#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Stepper.h>

// ================= CONFIGURAZIONE =================

LiquidCrystal_I2C lcd(0x27, 20, 4);

const int pinX = A0;
const int pinY = A1;
const int pinSW = 2;

const int MOTORE_PINS[] = {8, 9, 10, 11};

const int PASSI_PER_GIRO = 2048;
Stepper motore(PASSI_PER_GIRO, 8, 10, 9, 11);

// PIN amministratore
const byte LUNGHEZZA_PIN = 4;
const byte PIN_CORRETTO[LUNGHEZZA_PIN] = {1, 2, 3, 4};

byte pinInserito[LUNGHEZZA_PIN];
byte cifreInserite = 0;

// Tastiera virtuale
const char tastiera[2][6] = {
  {'0', '1', '2', '3', '4', 'C'},
  {'5', '6', '7', '8', '9', 'V'}
};

int curRiga = 0;
int curCol = 0;

// ================= STATI =================

enum Stato {
  BLOCCATA,
  INSERIMENTO_PIN,
  SBLOCCO,
  APERTA,
  CHIUSURA,
  BLOCCO_TEMPORANEO
};

Stato stato = BLOCCATA;

// ================= TEMPORIZZAZIONI =================

const unsigned long INTERVALLO_RIPETIZIONE = 450;
const unsigned long DEBOUNCE_PULSANTE = 50;

const unsigned long TEMPO_BLOCCO = 15000;

unsigned long ultimoMovimento = 0;
unsigned long inizioStato = 0;

// ================= SICUREZZA =================

byte tentativiErrati = 0;
const byte MAX_TENTATIVI = 3;

bool pulsantePrecedente = HIGH;
unsigned long ultimoCambioPulsante = 0;
bool pulsanteGestito = false;

// ================= MOTORE =================

// 90 gradi = un quarto di giro
const int PASSI_SBLOCCO = PASSI_PER_GIRO / 4;

int passiRimanenti = 0;
int direzioneMotore = 1;

unsigned long ultimoPasso = 0;
const unsigned long INTERVALLO_PASSO = 4;

// ================= DISPLAY =================

void mostraPIN() {
  lcd.setCursor(5, 0);

  for (byte i = 0; i < LUNGHEZZA_PIN; i++) {
    lcd.print("[");

    if (i < cifreInserite) {
      lcd.print("*");
    } else {
      lcd.print("_");
    }

    lcd.print("]");

    if (i < LUNGHEZZA_PIN - 1) {
      lcd.print(" ");
    }
  }
}

void aggiornaDisplay() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("PIN: ");
  mostraPIN();

  for (byte r = 0; r < 2; r++) {
    lcd.setCursor(0, r + 1);

    for (byte c = 0; c < 6; c++) {
      char tasto = tastiera[r][c];

      if (r == curRiga && c == curCol) {
        lcd.print("[");
        lcd.print(tasto);
        lcd.print("]");
      } else {
        lcd.print(" ");
        lcd.print(tasto);
        lcd.print(" ");
      }
    }
  }

  lcd.setCursor(0, 3);

  switch (stato) {
    case BLOCCATA:
      lcd.print("Cassaforte BLOCCATA");
      break;

    case INSERIMENTO_PIN:
      lcd.print("Inserisci il PIN");
      break;

    case SBLOCCO:
      lcd.print("Sblocco in corso...");
      break;

    case APERTA:
      lcd.print("SBLOCCATA - Chiudi");
      break;

    case CHIUSURA:
      lcd.print("Blocco in corso...");
      break;

    case BLOCCO_TEMPORANEO:
      lcd.print("TROPPI ERRORI!");
      break;
  }
}

// ================= PIN =================

void resetPIN() {
  cifreInserite = 0;
}

bool controllaPIN() {
  if (cifreInserite != LUNGHEZZA_PIN) {
    return false;
  }

  for (byte i = 0; i < LUNGHEZZA_PIN; i++) {
    if (pinInserito[i] != PIN_CORRETTO[i]) {
      return false;
    }
  }

  return true;
}

// ================= MOTORE =================

void spegniBobineMotore() {
  for (byte i = 0; i < 4; i++) {
    digitalWrite(MOTORE_PINS[i], LOW);
  }
}

void avviaMotore(int direzione) {
  motore.setSpeed(12);

  direzioneMotore = direzione;
  passiRimanenti = PASSI_SBLOCCO;
  ultimoPasso = millis();
}

void gestisciMotore() {
  if (passiRimanenti <= 0) {
    spegniBobineMotore();

    if (stato == SBLOCCO) {
      stato = APERTA;
    } 
    else if (stato == CHIUSURA) {
      stato = BLOCCATA;
      resetPIN();
    }

    aggiornaDisplay();
    return;
  }

  unsigned long ora = millis();

  if (ora - ultimoPasso >= INTERVALLO_PASSO) {
    ultimoPasso = ora;

    motore.step(direzioneMotore);
    passiRimanenti--;
  }
}

// ================= AUTENTICAZIONE =================

void verificaPIN() {
  if (controllaPIN()) {
    tentativiErrati = 0;

    stato = SBLOCCO;
    avviaMotore(-1);

  } else {
    tentativiErrati++;
    resetPIN();

    if (tentativiErrati >= MAX_TENTATIVI) {
      stato = BLOCCO_TEMPORANEO;
      inizioStato = millis();
    } else {
      stato = INSERIMENTO_PIN;
    }
  }

  aggiornaDisplay();
}

// ================= TASTIERA =================

void gestisciTasto() {
  char tasto = tastiera[curRiga][curCol];

  if (tasto >= '0' && tasto <= '9') {

    if (cifreInserite < LUNGHEZZA_PIN) {
      pinInserito[cifreInserite] = tasto - '0';
      cifreInserite++;
    }

  } 
  else if (tasto == 'C') {

    if (cifreInserite > 0) {
      cifreInserite--;
    }

  } 
  else if (tasto == 'V') {

    verificaPIN();
    return;
  }

  aggiornaDisplay();
}

// ================= JOYSTICK =================

void gestisciJoystick() {
  unsigned long ora = millis();

  int x = analogRead(pinX);
  int y = analogRead(pinY);

  if (ora - ultimoMovimento < INTERVALLO_RIPETIZIONE) {
    return;
  }

  bool mosso = false;

  if (y < 250) {
    curRiga = (curRiga - 1 + 2) % 2;
    mosso = true;
  } 
  else if (y > 770) {
    curRiga = (curRiga + 1) % 2;
    mosso = true;
  } 
  else if (x < 250) {
    curCol = (curCol - 1 + 6) % 6;
    mosso = true;
  } 
  else if (x > 540) {
    curCol = (curCol + 1) % 6;
    mosso = true;
  }

  if (mosso) {
    ultimoMovimento = ora;
    aggiornaDisplay();
  }
}

// ================= PULSANTE =================

void gestisciPulsante() {
  unsigned long ora = millis();

  bool lettura = digitalRead(pinSW);

  if (lettura != pulsantePrecedente) {
    ultimoCambioPulsante = ora;
  }

  if (ora - ultimoCambioPulsante > DEBOUNCE_PULSANTE) {

    if (lettura == LOW && !pulsanteGestito) {

      pulsanteGestito = true;

      if (stato == BLOCCATA) {
        stato = INSERIMENTO_PIN;
        aggiornaDisplay();
      } 
      else if (stato == INSERIMENTO_PIN) {
        gestisciTasto();
      } 
      else if (stato == APERTA) {
        stato = CHIUSURA;
        avviaMotore(1);
        aggiornaDisplay();
      }
    }

    if (lettura == HIGH) {
      pulsanteGestito = false;
    }
  }

  pulsantePrecedente = lettura;
}

// ================= GESTIONE STATI =================

void gestisciStati() {
  unsigned long ora = millis();

  switch (stato) {

    case SBLOCCO:
    case CHIUSURA:
      gestisciMotore();
      break;

    case APERTA:
    case BLOCCATA:
    case INSERIMENTO_PIN:
      gestisciJoystick();
      gestisciPulsante();
      break;

    case BLOCCO_TEMPORANEO:

      if (ora - inizioStato >= TEMPO_BLOCCO) {
        tentativiErrati = 0;
        stato = BLOCCATA;
        aggiornaDisplay();
      }

      break;
  }
}

// ================= SETUP =================

void setup() {
  pinMode(pinSW, INPUT_PULLUP);

  for (byte i = 0; i < 4; i++) {
    pinMode(MOTORE_PINS[i], OUTPUT);
  }

  spegniBobineMotore();

  lcd.init();
  lcd.backlight();

  stato = BLOCCATA;
  aggiornaDisplay();
}

// ================= LOOP =================

void loop() {
  gestisciStati();
}
