# Smart Caveau

Progetto di **Sistemi Embedded e Distribuiti (SED)**: realizzazione di una cassaforte elettronica con autenticazione tramite PIN e apertura/chiusura motorizzata.

> **Project timeline:** [th3-7rue.github.io/smart-caveau](https://th3-7rue.github.io/smart-caveau/)

## Obiettivo

Smart Caveau è un prototipo di cassaforte controllato da una scheda Arduino. L'utente interagisce con una tastiera virtuale visualizzata sul display LCD e navigabile tramite joystick. Quando il PIN è corretto, un motore stepper aziona il meccanismo di sblocco. La chiusura viene avviata dall'utente quando la cassaforte è aperta.

## Funzionalità implementate

- Inserimento di un PIN numerico a 4 cifre.
- Navigazione della tastiera virtuale tramite joystick.
- Visualizzazione di PIN, tastiera e stato del sistema su LCD.
- Sblocco e blocco meccanico tramite motore stepper.
- Blocco temporaneo dopo 3 tentativi errati, della durata di 15 secondi.
- Gestione degli stati della cassaforte: bloccata, inserimento PIN, sblocco, aperta, chiusura e blocco temporaneo.

## Hardware

Configurazione riportata nello sketch attuale:

| Componente | Collegamento / Note |
|---|---|
| Arduino Uno | Scheda di controllo usata per lo sviluppo |
| Joystick | Asse X → A0, asse Y → A1, pulsante → D2 |
| Display LCD I2C 20×4 | Indirizzo I2C `0x27` |
| Motore stepper | Comandi sui pin digitali 8, 9, 10 e 11 |
| Driver del motore | Da utilizzare in base al motore e al cablaggio adottati |

Il firmware configura il motore con **2048 passi per giro** e usa un movimento di un quarto di giro per il blocco/sblocco.

## Software e librerie

- Arduino IDE
- C++ / Arduino framework
- `Wire`
- `LiquidCrystal_I2C`
- `Stepper`

Il codice sorgente si trova in [`smart-caveau.ino`](./smart-caveau.ino).

## Avvio

1. Clonare o scaricare questo repository.
2. Aprire `smart-caveau.ino` con Arduino IDE.
3. Installare la libreria `LiquidCrystal_I2C`, se non già disponibile.
4. Collegare i componenti rispettando i pin configurati nello sketch.
5. Selezionare la scheda e la porta corretta nell'Arduino IDE.
6. Caricare lo sketch sulla scheda.

Verificare sempre alimentazione, cablaggio e compatibilità del driver prima di collegare il motore.

## Configurazione del PIN

Il PIN è attualmente definito nello sketch tramite l'array `PIN_CORRETTO`. Modificarlo prima di una dimostrazione o di un utilizzo diverso dai test.

**Nota:** il PIN è memorizzato nel firmware e non costituisce un sistema di autenticazione crittograficamente sicuro. Il prototipo ha finalità didattiche e dimostrative.

## Repository

- [Codice sorgente](./smart-caveau.ino)
- [Project timeline](https://th3-7rue.github.io/smart-caveau/)
- [GitHub Actions](../../actions) — workflow di pubblicazione della timeline

---

**SED Project · Smart Caveau**
