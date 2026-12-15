# WSJT-SWISS 3 – Anleitung

WSJT-SWISS 3 ist eine Ausgabe von [WSJT-X](https://wsjt.sourceforge.io/wsjtx.html) 3.0.2 für den **Swiss XMAS Contest** der USKA. Während eines Contest-QSOs tauschen die Stationen ihren Kanton aus, z. B. **ZH** oder **BE**. WSJT-SWISS 3 loggt die QSOs, erstellt das Cabrillo-Log und sendet es direkt an die USKA.

Das Reglement des Contests: https://uska.ch/contest/schweizer-contest-kw/

**Wichtig:**

- WSJT-SWISS 3 wird **neben** deinem normalen WSJT-X installiert. Dein WSJT-X und seine Einstellungen werden nicht verändert.
- Rufzeichen mit Zusatz (/P, /M usw.) und Rufzeichen mit vier Buchstaben nach der Ziffer (z. B. HB9HSLU) funktionieren im Contest nicht.
- Kantone werden nur von WSJT-SWISS 3 richtig angezeigt. Deine Gegenstationen brauchen deshalb ebenfalls WSJT-SWISS 3.

---

## 1. Herunterladen

**[⬇ WSJT-SWISS 3 für Windows herunterladen](https://github.com/gregmag/wsjtx-swiss-3/releases/download/v3.0.2-swiss5/wsjtx-3.0.2-swiss5-win64.exe)** (Version 3.0.2-swiss5, Datei `wsjtx-3.0.2-swiss5-win64.exe`)

Ältere Versionen findest du auf der [Releases-Seite](https://github.com/gregmag/wsjtx-swiss-3/releases).

Browser und Virenscanner können bei einem unbekannten Installer warnen. Prüfe vor dem Behalten oder Ausführen, ob die Datei von der Releases-Seite des Projekts stammt und zur gewünschten Version gehört.

- **Chrome:** «Behalten» klicken oder unter «Downloads» «Gefährliche Datei behalten» wählen.
- **Edge:** «Behalten» → «Weitere Informationen» → «Trotzdem behalten».

## 2. Installieren

1. Den Installer ausführen.
2. Erscheint «Der Computer wurde durch Windows geschützt» (SmartScreen), prüfe Quelle und Version. **Weitere Informationen** zeigt Details; mit **Trotzdem ausführen** kannst du danach die Installation fortsetzen.
3. WSJT-SWISS 3 wird in `C:\WSJTX-SWISS3` installiert. Im Startmenü heisst es **WSJT-SWISS 3**.

Entfernen kannst du es nach dem Contest unter **Windows-Einstellungen → Apps** («WSJT-SWISS 3» deinstallieren).

## 3. Erster Start

### Einstellungen übernehmen

Beim ersten Start fragt WSJT-SWISS 3, ob es auf deinem PC nach Einstellungen von WSJT-X oder einer früheren WSJT-SWISS-Version suchen soll. Ohne deine Bestätigung wird nichts gesucht und nichts kopiert.

1. **«Suchen»** klicken.
2. Die Liste zeigt alle gefundenen Einstellungen mit Rufzeichen, Funkgerät und dem Datum der letzten Verwendung. Unten siehst du die Details des gewählten Eintrags, z. B. Soundkarten und Speicherort.
3. Den Eintrag wählen, den du für deine Station verwendest, und **«Auswahl übernehmen»** klicken.

Die Einstellungen werden für WSJT-SWISS 3 kopiert; das Original bleibt unverändert. Prüfe danach unter **File → Settings** die Register **Radio** und **Audio**, bevor du sendest.

Die Sprache der WSJT-SWISS-Fenster (Deutsch, Français, Italiano, English) kannst du oben im Fenster wählen. Sie gilt auch für die übrigen WSJT-SWISS-Meldungen. Die restliche Bedienoberfläche von WSJT-X ist englisch.

### Kanton wählen

Danach fragt WSJT-SWISS 3 nach deinem Kanton. Er wird mit jedem Contest-QSO gesendet. Ändern kannst du ihn später unter **File → Settings → Advanced**.

Der Swiss-XMAS-Modus ist bereits eingeschaltet (**File → Settings → Advanced → Special operating activity: Swiss XMAS**), und du rufst «CQ XMAS».

## 4. Betrieb

1. Unter **Mode** die Betriebsart **FT4** wählen.
2. **3.580 MHz (80 m)** oder **7.055 MHz (40 m)** in der Frequenzliste wählen. Beide Einträge tragen die Beschreibung **Swiss**. Beachte die aktuelle Ausschreibung.
3. **Enable Tx** klicken, um CQ zu rufen, oder eine Station doppelklicken, um zu antworten.

Der Kantonsaustausch läuft automatisch im QSO-Ablauf:

```
Station A (ZH)                 Station B (BE)
──────────────────────────────────────────────
CQ XMAS HB9AAA JN47
                               HB9AAA HB9BBB 1A BE
HB9BBB HB9AAA R 1A ZH
                               HB9AAA HB9BBB RR73
```

Das «1A» vor dem Kanton gehört zum Nachrichtenformat und hat keine Bedeutung.

Abgeschlossene QSOs werden automatisch ins Contest-Log eingetragen, mit **599** und dem Kanton als Rapport (z. B. «599 BE»). Das Contest-Log siehst du unter **View → Contest log**.

### Kantone, Multiplikatoren und Doppelverbindungen

Das USKA-Reglement zählt einen Punkt pro QSO und einen Multiplikator pro Kanton **und Band** (80 m und 40 m). Eine Station zählt pro Band nur einmal, in FT4 **oder** FT8. Jeder Tag ist ein eigener Wettbewerb.

WSJT-SWISS 3 berücksichtigt das in der Band Activity. Massgebend sind das Contest-Log des Tages und das aktuelle Band (nicht das ADIF-Log aller Jahre):

| CQ-Zeile | Bedeutung |
|---|---|
| Magenta, `BE +MULT` | Kanton auf diesem Band noch nicht gearbeitet: neuer Multiplikator, das wertvollste QSO. |
| Türkis, `BE` | Neue Station, Kanton auf diesem Band schon gearbeitet. |
| Türkis, `??` | Kanton noch unbekannt. |
| Grau, `BE DUPE` | Heute auf diesem Band schon gearbeitet, in FT4 oder FT8: keine Punkte. |

Ein CQ enthält nur den Locator. Der Kanton kommt aus dem **Kantonsbuch**: WSJT-SWISS 3 merkt sich den Kanton, den jede Station in den auf dem Band gehörten Kontrollgruppen sendet (z. B. `HB9AAA HB9BBB 1A BE`: HB9BBB ist in BE). Das Buch bleibt von Tag zu Tag und von Jahr zu Jahr erhalten (Datei `swiss_cantons.txt` im Log-Ordner).

Die Statusleiste zeigt `Kantone 80m 14/26 · 40m 9/26`. Ein Klick darauf (oder **View → Swiss-XMAS-Kantone ...**) öffnet die Einzelheiten: die gearbeiteten Kantone pro Band, die Punkte des Tages und für jeden Kanton, der auf dem aktuellen Band fehlt, die bekannten Stationen dieses Kantons, die dort noch nicht gearbeitet sind. Das hilft beim Bandwechsel: Eine auf 80 m gearbeitete Station zählt auf 40 m wieder.

Der Knopf **Best S+P** funktioniert in FT4 und FT8: Wenn du ihn beim Anrufen scharf machst, antwortet er selbst auf den wertvollsten CQ der Periode, zuerst auf einen neuen Multiplikator, sonst auf eine neue Station, nie auf eine Doppelverbindung.

### QSO-Log und QRZ.com

**View → QSO-Log ...** zeigt alle geloggten QSOs (das ADIF-Log `wsjtx_log.adi`), die neuesten zuerst. Das Suchfeld filtert alle Spalten: Rufzeichen, Datum, Band, Mode, Locator. Ein Klick auf einen Spaltenkopf sortiert.

Die Knöpfe wirken auf die markierten QSOs, sonst auf alle angezeigten:

- **ADIF exportieren ...** schreibt eine ADIF-Datei. Ohne QRZ.com-Abo importierst du diese Datei auf QRZ.com (My Logbook → Settings → Import).
- **An QRZ.com senden** sendet die QSOs, die noch nicht dort sind. Die Spalte **QRZ** zeigt ✓ für die dort vorhandenen (auch wenn sie schon dort waren), **!** bei einem Fehler (Meldung als Tooltip).
- **QRZ.com-Einstellungen ...**: der **API-Schlüssel** deines Logbuchs (auf QRZ.com: My Logbook → Settings) und die Option **Jedes geloggte QSO automatisch senden**.

QRZ.com erlaubt die API nur für Logbücher, deren Besitzer ein Abo ab Stufe XML hat. Ohne Abo wird das Senden abgelehnt: nimm dann den ADIF-Export. Der Schlüssel steht im Klartext in der Einstellungsdatei, wie die anderen Einstellungen von WSJT-X.

### Best S+P: den richtigen CQ wählen

**Best S+P** funktioniert in FT4 und FT8, im Contest wie im normalen Betrieb. Scharf gemacht, antwortet es auf den CQ der Periode mit dem besten Produkt **Wert × Chance**:

- **Wert**: zuerst neuer Multiplikator oder neues DXCC, dann neue Zone oder neues Locatorfeld, dann neue Station. Im Contest ist eine Doppelverbindung nichts wert; ausserhalb behält eine schon gearbeitete Station einen kleinen Wert;
- **Chance**: ein starkes Signal zählt mehr als ein schwaches (eine Station, die du mit −12 dB empfängst, hört dich etwa mit 50 % Wahrscheinlichkeit). Eine Station mit Pile-up, eine, die mit jemand anderem arbeitet, oder eine, die du in den letzten 5 Minuten vergeblich angerufen hast, zählt weniger.

Die Wahl kann sich während der Periode ändern, solange deine Sendung nicht begonnen hat. Die Statusleiste zeigt die gewählte Station und ihren Wert.

**Abbruch:** Sobald die angerufene Station mit jemand anderem arbeitet, wird der Anruf beendet («X arbeitet mit Y: Anruf beendet»).

**Weitermachen** (View → **Best S+P: automatisch weitermachen**, standardmässig aus): Nach jedem QSO oder nach 3 unbeantworteten Anrufen macht sich Best S+P selbst wieder scharf und ruft den nächstbesten CQ, mit eingeschalteter Sendung. Bleib an der Station: Das verlangt der HAM-Spirit des Reglements.

### Gerade und ungerade Perioden

Du sendest in den geraden oder ungeraden Perioden (**Tx even/1st**) und empfängst in den anderen. Während du CQ rufst, hörst du also die Stationen nicht, die in deiner eigenen Periode senden, und sie hören dich auch nicht.

- **Kontrollhören:** Nach 3 unbeantworteten CQ in Folge lässt WSJT-SWISS 3 eine Sendung aus und hört in deiner eigenen Periode. Eine Zeile «Swiss XMAS: Hören in der eigenen Sendeperiode» zeigt das in der Band Activity an. Die gehörten Stationen erscheinen mit den üblichen Farben, und **Best S+P** kann einen neuen Multiplikator anrufen. Du kannst das Kontrollhören unter **View** ausschalten.
- **Periode wechseln:** WSJT-SWISS 3 merkt sich 5 Minuten lang, in welcher Periode jede Station sendet. Ist in deiner eigenen Periode deutlich mehr zu holen (ein neuer Multiplikator zählt doppelt), zeigt die Statusleiste **Sendeperiode wechseln?** in Rot. Ein Klick schaltet **Tx even/1st** um.
- Im Kantonsfenster senden die Stationen in *Kursiv* in deiner eigenen Periode: Du hörst sie nicht, während du CQ rufst.

### Zweiter Contest-Tag

Die beiden digitalen Contest-Tage sind getrennte Contests mit getrennter Logeinsendung. Stationen vom ersten Tag darfst du am zweiten Tag wieder arbeiten.

Startest du WSJT-SWISS 3 an einem neuen Tag und das Contest-Log enthält noch QSOs eines früheren Tages, fragt das Programm:

- **«Zuerst dieses Log exportieren»** – das alte Log als Cabrillo-Datei speichern (und einsenden), danach mit einem leeren Log beginnen.
- **«Neues Contest-Log beginnen»** – sofort mit einem leeren Log beginnen.
- **«Log behalten»** – nichts ändern.

Die QSOs bleiben in jedem Fall in deiner ADIF-Logdatei (`wsjtx_log.adi`).

## 5. Log einsenden

Beachte die Einsendefrist im aktuellen Contest-Reglement.

1. Prüfe **View → Contest log** und wähle **File → Log an die USKA senden …**.
2. Prüfe das UTC-Datum des aktuellen Logs und die vorausgefüllten Stationsangaben. Ergänze beim ersten Mal Name, Adresse und E-Mail. Die Angaben bleiben gespeichert. Das Rufzeichen stammt aus **Settings → General**.
3. Klicke **Weiter**. Das Programm erstellt die Cabrillo-Datei automatisch und öffnet das Einsendefenster. Du musst vorher weder eine Datei exportieren noch einen Ordner auswählen.
4. Prüfe QSO-Anzahl, Contest und E-Mail-Adresse. Bei einem Contest-Datum im Dezember wird der passende digitale Contest vorgewählt, sofern das Portal ihn anbietet. Wähle ihn andernfalls selbst aus.
5. Lies die Erklärung, kreuze **Ich gebe diese Erklärung ab** an und klicke **Log senden**.

Die USKA bestätigt den Empfang per E-Mail mit dem Log im Anhang. Prüfe den Spam-Ordner, falls sie fehlt. Ein leeres Contestlog kann nicht eingesendet werden. Bei Warnungen kannst du die Einsendung abbrechen oder nach Prüfung trotzdem fortsetzen. Korrigiere ein abgewiesenes Log im Programm und beginne die Einsendung erneut.

Die automatisch erzeugten Dateien bleiben im Unterordner **Cabrillo** des WSJT-SWISS-Logverzeichnisses erhalten, jede Einsendung in einem eigenen Ordner. **File → Open log directory** öffnet das Verzeichnis. Bei Verbindungsproblemen kannst du die Datei auf https://contestlog.uska.ch/submit hochladen. Meldet das Programm einen ungewissen Empfang, prüfe zuerst deine E-Mail, bevor du erneut einsendest.

Für eine separate Sicherung gibt es weiterhin **File → Export Cabrillo log …**. Nach **Save** wählst du einen `.cbr`-Dateinamen. Der Dialog beginnt im Logverzeichnis und merkt sich den zuletzt erfolgreich verwendeten Exportordner. Danach kannst du sofort einsenden, die Webseite öffnen oder mit **Später** nur die lokale Kopie behalten.

## 6. Kompatibilität

**New Call on Band** ist im Standardschema unter **Settings → Colors** eingeschaltet. Gespeicherte Einstellungen bleiben beim Import oder Update erhalten. Falls die Option dort ausgeschaltet ist, kannst du sie ankreuzen oder mit **Reset Highlighting** das Standardschema laden.

| Situation | Ergebnis |
|---|---|
| WSJT-SWISS 3 ↔ WSJT-SWISS 3 | Contest mit Kantonsaustausch |
| WSJT-SWISS 3 ↔ WSJT-X | Normale QSOs funktionieren; Kantone werden falsch angezeigt |
| Normale FT4/FT8-QSOs ausserhalb des Contests | Wie mit WSJT-X; dafür «Special operating activity» ausschalten |

## 7. Fenster und Bildschirmfotos

Die [Fensterreferenz mit Bildschirmfotos](Window-reference.md) beschreibt die Startdialoge, alle Einstellungen, das Contestlog, die Einsendung, den Export und die zusätzlichen Anzeigen. Die ausführliche Referenz ist auf Englisch; die meisten Fenster verwenden ohnehin englische Beschriftungen. Die Bildschirmfotos zeigen ein separates Beispielprofil ohne angeschlossenes Funkgerät.

| Fenster | Zweck |
|---|---|
| First start / Einstellungen übernehmen | Sprache wählen, vorhandene Stationsdaten suchen und vor dem Kopieren prüfen. |
| Swiss XMAS Contest | Stationskanton auswählen; später unter Advanced änderbar. |
| Hauptfenster / Wide Graph | Stationen decodieren, Frequenz wählen und QSOs führen; der Wasserfall zeigt die empfangenen Signale. |
| Settings: General, Radio, Audio | Rufzeichen, Locator, Region, Funkgerätesteuerung und Audiogeräte einstellen. |
| Settings: Tx Macros, Reporting | Freie Nachrichten und automatische Protokollierung einrichten. |
| Settings: Frequencies, Colors | Arbeitsfrequenzen und die Hervorhebung neuer Rufzeichen pro Band festlegen. |
| Settings: Advanced, Alerts, Filters | Swiss XMAS und Kanton, akustische Hinweise und Anzeigefilter einstellen. |
| Contest Log / Log QSO | Kontakte prüfen oder einen Kontakt manuell protokollieren. |
| Neuer Contest-Tag | Altes Log zuerst sichern, behalten oder eine neue Contest-Tabelle beginnen. |
| Log an die USKA senden | Stationsangaben prüfen, automatisch eine Datei erzeugen und nach der Erklärung einsenden. |
| Export Cabrillo | Bei Bedarf eine zusätzliche Datei speichern; für die normale Einsendung nicht nötig. |
| Portalwarnung / Empfangsbestätigung | Logfehler prüfen; die E-Mail mit dem angehängten Log bestätigt den Empfang. |
| Astronomical Data, Echo/Fast Graph, Message Averaging | Zusätzliche Anzeigen für andere Betriebsarten; für den Swiss-FT4-Contest nicht nötig. |
| Fox Log, Active Stations, Message Creator, QSY Monitor | DXpeditions-, Stations- und Frequenzwechsel-Werkzeuge. |
| Palette Designer / Farbschema | Farben des Wasserfalls und der Decodes anpassen. |
| Configurations / Change Operator | Stationskonfiguration oder Operator wechseln. |
| Datei-, Schrift- und Farbauswahl | Die im Fenstertitel genannte Datei oder Darstellung auswählen; Abbrechen verwirft die Auswahl. |
| Download Samples, Equalization Tools, Help | Beispielaufnahmen, Kalibrierung und Programminformationen. |
| Fehler- und Rückfragedialoge | Genannten Pfad, Gerät oder Datensatz prüfen; bei Löschfragen das Ziel vor dem Bestätigen kontrollieren. |
