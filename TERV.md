# Jósló gép – építési terv (Arduino Mega 2560)

## Alkatrészlista
| Db | Alkatrész |
|----|-----------|
| 1 | Arduino Mega 2560 (klón) + USB kábel |
| 10 | LED (5 mm, bármilyen szín; lehet vegyes is) |
| 10 | 220 Ω ellenállás (piros-piros-barna) – 330 Ω is jó |
| 1 | nyomógomb |
| 1 | kenyérpaláta + jumper vezetékek |

## Bekötés

**LED-ek** (mindegyik ugyanúgy):
`Arduino pin → 220 Ω ellenállás → LED hosszú lába (+, anód)`, a LED **rövid lába (−, katód) → GND**

| LED | Arduino pin |
|-----|-------------|
| 1.  | D2 |
| 2.  | D3 |
| 3.  | D4 |
| 4.  | D5 |
| 5.  | D6 |
| 6.  | D7 |
| 7.  | D8 |
| 8.  | D9 |
| 9.  | D10 |
| 10. | D11 |

**Gomb:** egyik lába → **D12**, a másik lába → **GND**. (Külön ellenállás nem kell, a program a belső felhúzót használja.)

**A0:** hagyd szabadon (nem kötsz rá semmit) – ennek zajából jön a véletlenszám.

## Kapcsolási vázlat
```
 D2 ──[220Ω]──►|── ┐
 D3 ──[220Ω]──►|── │
 D4 ──[220Ω]──►|── │
  ...               ├── GND (kenyérpaláta kék sín → Arduino GND)
 D11 ─[220Ω]──►|── ┘

 D12 ──┤ gomb ├── GND
```
(►| = LED, a nyíl az anódtól a katód felé mutat.)

## Építés lépésről lépésre
1. Az Arduino GND-jét kösd a kenyérpaláta kék (−) sínjére.
2. Tedd be a 10 LED-et sorban egymás mellé, a hosszú láb (+) mindig ugyanarra az oldalra nézzen.
3. Minden LED rövid lábát kösd a GND sínre.
4. Minden LED hosszú lábához kösd az ellenállást, annak másik végéhez a megfelelő pint (D2…D11).
5. Tedd be a gombot, egyik lába D12, másik GND.
6. Töltsd fel a `josloGep.ino` programot (Arduino IDE: Eszközök → Lap: *Arduino Mega or Mega 2560*, helyes port).

## Használat
- Gombnyomás → a fény oda-vissza fut (Knight Rider).
- Újabb gombnyomás → lassulni kezd, és véletlen helyen megáll, majd az eredmény LED villog.
- Eredmény (1–10) a Soros monitoron is megjelenik (9600 baud).
- Újabb gombnyomás → új kör.

## Hangolás (a program elején)
- `GYORS_IDO` – futás sebessége (kisebb szám = gyorsabb)
- `STOP_MIN`, `STOP_MAX` – minél nagyobb, annál hosszabban lassul a végén (izgalmasabb)

## Hibaelhárítás
- **Egy LED sem világít:** fordítva van a LED (hosszú láb a pin felé nézzen, az ellenálláson át).
- **Egy LED nem világít:** ellenőrizd a lábait és a pin számát.
- **A gomb nem reagál:** ellenőrizd, hogy a D12 és a GND között van-e.
- **Mindig ugyanaz az eredmény:** A0-ra ne kössél semmit.

## Ötletek a projekthez
- Dobozba építve, minden LED fölé szám (1–10) vagy jóslat felirat.
- Hangjelző (piezo) a D13-ra → kattogás minden lépésnél.
