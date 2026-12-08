/*
  Jósló gép - Arduino Mega 2560
  1. gombnyomás: 10 LED "Knight Rider" módon fut oda-vissza
  2. gombnyomás: a futás lassulni kezd, és véletlenszerű helyen megáll
  Az eredmény: a megállt LED sorszáma (1-10), a Soros monitoron (9600) is látszik.
*/

const byte LED_DB = 10;
const byte LED_PIN[LED_DB] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};  // 1. ... 10. LED
const byte GOMB_PIN = 12;           // másik lába GND-re megy (belső felhúzó ellenállás)

const unsigned int GYORS_IDO   = 55;   // ms / lépés futás közben (kisebb = gyorsabb)
const unsigned int STOP_MIN    = 280;  // ms: ennél lassabb lépésnél állhat meg (alsó határ)
const unsigned int STOP_MAX    = 520;  // ms: felső határ (véletlenül választ a kettő közül)

enum Allapot { PIHEN, FUT, LASSUL };
Allapot allapot = PIHEN;

int  pozicio = 0;                  // melyik LED világít (0-9)
int  irany   = 1;                  // +1 jobbra, -1 balra
unsigned int lepesIdo = GYORS_IDO; // aktuális várakozás két lépés között
unsigned int megallIdo = 400;      // ennél a lépésidőnél áll meg
unsigned long utolsoLepes = 0;

// gomb kezelés (debounce)
bool gombElozo = HIGH;
unsigned long gombIdo = 0;

void ledekKi() {
  for (byte i = 0; i < LED_DB; i++) digitalWrite(LED_PIN[i], LOW);
}

void ledBe(int p) {
  ledekKi();
  digitalWrite(LED_PIN[p], HIGH);
}

// true, ha most nyomták meg a gombot
bool gombLenyomva() {
  bool most = digitalRead(GOMB_PIN);
  bool esemeny = false;
  if (most != gombElozo && millis() - gombIdo > 40) {
    gombIdo = millis();
    if (most == LOW) esemeny = true;
    gombElozo = most;
  }
  return esemeny;
}

void leptet() {
  pozicio += irany;
  if (pozicio >= LED_DB - 1) { pozicio = LED_DB - 1; irany = -1; }
  if (pozicio <= 0)          { pozicio = 0;          irany = 1;  }
  ledBe(pozicio);
}

void eredmenyVillogtat() {
  for (byte i = 0; i < 6; i++) {
    digitalWrite(LED_PIN[pozicio], LOW);
    delay(150);
    digitalWrite(LED_PIN[pozicio], HIGH);
    delay(150);
  }
}

void setup() {
  for (byte i = 0; i < LED_DB; i++) pinMode(LED_PIN[i], OUTPUT);
  pinMode(GOMB_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  randomSeed(analogRead(A0));      // A0 szabadon lóg -> zajból jön a véletlen
  ledekKi();

  // indulás: kis fényjáték, hogy lássuk, minden LED él
  for (byte i = 0; i < LED_DB; i++) { ledBe(i); delay(40); }
  ledekKi();
  Serial.println(F("Nyomd meg a gombot!"));
}

void loop() {
  bool gomb = gombLenyomva();

  switch (allapot) {

    case PIHEN:
      if (gomb) {
        randomSeed(analogRead(A0) + micros());  // minden indításnál más
        pozicio = 0; irany = 1;
        lepesIdo = GYORS_IDO;
        ledBe(pozicio);
        utolsoLepes = millis();
        allapot = FUT;
        Serial.println(F("Fut... (nyomd meg újra a megállításhoz)"));
      }
      break;

    case FUT:
      if (gomb) {
        // a megállási "lassúság" véletlenül dől el -> ettől random a végeredmény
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
          // megállt
          eredmenyVillogtat();
          Serial.print(F("EREDMENY: "));
          Serial.println(pozicio + 1);
          allapot = PIHEN;
        } else {
          leptet();
          // minden lépésnél kb. 12%-kal lassabb (+3 ms), így fokozatosan lassul
          lepesIdo = lepesIdo + lepesIdo / 8 + 3;
        }
      }
      break;
  }
}
