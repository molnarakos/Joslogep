/*
  Jósló gép - Arduino Mega 2560
  - Bekapcsoláskor a 10 LED "Knight Rider" módon fut oda-vissza.
  - Gombnyomás (12-es pin): a futás egyre jobban lelassul,
    véletlenszerű helyen megáll, majd a megállt LED villogni kezd.
  - 5 másodperc villogás után a LED kialszik, és a gép vár.
  - Gombnyomásra (villogás közben vagy utána) újraindul a futás.
  Az eredmény (1-10) a Soros monitoron (9600) is látszik.
*/

const byte LED_DB = 10;
const byte LED_PIN[LED_DB] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};  // 1. ... 10. LED
const byte GOMB_PIN = 12;           // másik lába GND-re megy (belső felhúzó ellenállás)

const unsigned int GYORS_IDO   = 55;     // ms / lépés futás közben
const unsigned int STOP_MIN    = 280;    // ms: ennél a lépésidőnél állhat meg (alsó határ)
const unsigned int STOP_MAX    = 520;    // ms: felső határ
const unsigned int VILLOG_IDO  = 200;    // ms: villogás üteme
const unsigned long VILLOG_HOSSZ = 5000; // ms: ennyi ideig villog

enum Allapot { FUT, LASSUL, VILLOG, VAR };
Allapot allapot = FUT;

int  pozicio = 0;                   // melyik LED világít (0-9)
int  irany   = 1;                   // +1 jobbra, -1 balra
unsigned int lepesIdo  = GYORS_IDO; // aktuális várakozás két lépés között
unsigned int megallIdo = 400;       // ennél a lépésidőnél áll meg
unsigned long utolsoLepes = 0;
unsigned long utolsoVillog = 0;
unsigned long villogKezdet = 0;
bool villogAllapot = true;

void ledekKi() {
  for (byte i = 0; i < LED_DB; i++) digitalWrite(LED_PIN[i], LOW);
}

void ledBe(int p) {
  ledekKi();
  digitalWrite(LED_PIN[p], HIGH);
}

// true, ha most nyomták meg a gombot (stabil állapotváltás alapján)
bool gombLenyomva() {
  static bool stabil = HIGH;
  static bool utolso = HIGH;
  static unsigned long valtasIdo = 0;

  bool most = digitalRead(GOMB_PIN);
  if (most != utolso) {          // változott az állás -> újraindul az idő
    utolso = most;
    valtasIdo = millis();
  }
  if (millis() - valtasIdo > 30 && most != stabil) {
    stabil = most;               // 30 ms-ig nem változott -> elfogadjuk
    if (stabil == LOW) return true;
  }
  return false;
}

void leptet() {
  pozicio += irany;
  if (pozicio >= LED_DB - 1) { pozicio = LED_DB - 1; irany = -1; }
  if (pozicio <= 0)          { pozicio = 0;          irany = 1;  }
  ledBe(pozicio);
}

void futasIndit() {
  lepesIdo = GYORS_IDO;
  ledBe(pozicio);
  utolsoLepes = millis();
  allapot = FUT;
}

void setup() {
  for (byte i = 0; i < LED_DB; i++) pinMode(LED_PIN[i], OUTPUT);
  pinMode(GOMB_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  randomSeed(analogRead(A0));      // A0 szabadon lóg -> zajból jön a véletlen
  ledekKi();

  // indulás: kis fényjáték
  for (byte i = 0; i < LED_DB; i++) { ledBe(i); delay(40); }
  ledekKi();

  Serial.println(F("Fut... nyomd meg a gombot a lassitashoz!"));
  pozicio = 0; irany = 1;
  futasIndit();
}

void loop() {
  bool gomb = gombLenyomva();

  switch (allapot) {

    case FUT:
      if (gomb) {
        randomSeed(analogRead(A0) + micros());
        // véletlen, hogy mennyire lassuljon -> ettől random, hol áll meg
        megallIdo = random(STOP_MIN, STOP_MAX + 1);
        allapot = LASSUL;
        Serial.println(F("Lassul..."));
      } else if (millis() - utolsoLepes >= lepesIdo) {
        utolsoLepes = millis();
        leptet();
      }
      break;

    case LASSUL:
      if (millis() - utolsoLepes >= lepesIdo) {
        utolsoLepes = millis();
        if (lepesIdo >= megallIdo) {
          // megállt -> villogás
          allapot = VILLOG;
          villogAllapot = true;
          villogKezdet = millis();
          utolsoVillog = millis();
          ledBe(pozicio);
          Serial.print(F("EREDMENY: "));
          Serial.println(pozicio + 1);
        } else {
          leptet();
          // minden lépésnél kb. 12%-kal lassabb (+3 ms)
          lepesIdo = lepesIdo + lepesIdo / 8 + 3;
        }
      }
      break;

    case VILLOG:
      if (gomb) {
        Serial.println(F("Fut..."));
        futasIndit();
      } else if (millis() - villogKezdet >= VILLOG_HOSSZ) {
        // 5 mp letelt -> a LED kialszik, várakozás
        ledekKi();
        allapot = VAR;
        Serial.println(F("Kesz. Nyomd meg a gombot az ujrainditashoz."));
      } else if (millis() - utolsoVillog >= VILLOG_IDO) {
        utolsoVillog = millis();
        villogAllapot = !villogAllapot;
        digitalWrite(LED_PIN[pozicio], villogAllapot ? HIGH : LOW);
      }
      break;

    case VAR:
      if (gomb) {
        Serial.println(F("Gomb erzekelve, ujrainditas"));
        Serial.println(F("Fut..."));
        futasIndit();
      }
      break;
  }
}
