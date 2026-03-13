# Memory Footprint Analyse

Aufgabe: Analyse der Map-Datei **tiger_freertos_cm33_core0.map**

---

# 1 Einleitung

In dieser Aufgabe wird die Map-Datei des Programms **tiger_freertos_cm33_core0** analysiert.  
Das Programm läuft auf dem **NXP RT700EVK Board mit Cortex-M33** und verwendet **FreeRTOS**.

Ziel ist es herauszufinden:

- welche Segmente im **Flash**
- und welche im **SRAM**

liegen.

Der externe **HyperRAM wird nicht verwendet** und wird deshalb nicht berücksichtigt.

---

# 2 Speicherbereiche des Systems

| Speicher | Adressbereich | Beschreibung |
|---|---|---|
| NOR Flash | 0x28000000 – 0x28400000 | Speicher für Programmcode |
| SRAM | 0x20000000 – 0x2077FFFF | RAM für Variablen |
| HyperRAM | 0x60000000 – 0x62000000 | Externer RAM (hier nicht verwendet) |

---

# 3 Flash Segmente

Diese Segmente liegen im **Flash Speicher**.

| Segment | Adresse | Bedeutung |
|---|---|---|
| `.flash_conf` | 0x28000000 | Flash Konfiguration |
| `.intvec` | 0x28004000 | Interrupt Vector Table |
| `.text` | ab 0x28004300 | Programmcode |
| `.rodata` | ab 0x28004300 | Konstanten und Strings |

### Erklärung

**.flash_conf**

- enthält Konfigurationsdaten für den Flash Speicher.

**.intvec**

- enthält die **Interrupt Vector Table**
- dort stehen die Adressen der Interrupt Handler.

**.text**

- enthält den **Programmcode** des Programms.

**.rodata**

- enthält **konstante Daten**
- z.B. Strings oder Tabellen.

---

# 4 SRAM Segmente

Diese Segmente liegen im **SRAM**.

| Segment | Adresse | Bedeutung |
|---|---|---|
| `.data` | 0x20080000 | initialisierte Variablen |
| `.bss` | ab 0x20086410 | nicht initialisierte Variablen |
| `heap` | im SRAM | dynamischer Speicher |
| `CSTACK` | 0x201FF000 | Stack Speicher |
| `NonCacheable` | 0x20200000 | RAM ohne Cache |

---

## Beschreibung

### .data

- enthält **initialisierte globale Variablen**
- wird beim Start aus dem Flash in den RAM kopiert.

### .bss

- enthält **nicht initialisierte Variablen**
- wird beim Programmstart automatisch auf **0 gesetzt**.

### Heap

- wird für **dynamischen Speicher** verwendet  
- im Projekt verwendet FreeRTOS den **heap_4 allocator**.

### Stack

- wird für **Funktionsaufrufe und lokale Variablen** benötigt.

### NonCacheable RAM

Dieser Bereich wird für:

- Hardware
- DMA
- Grafik (VG-Lite)

verwendet.

---

# 5 Zusammenfassung

Die Map-Datei zeigt, wie das Programm im Speicher verteilt ist.

**Flash enthält**

- Programmcode (`.text`)
- Konstanten (`.rodata`)
- Interrupt Tabelle (`.intvec`)
- Flash Konfiguration (`.flash_conf`)

Diese Daten bleiben nach einem Neustart erhalten.

**SRAM enthält**

- Variablen (`.data`)
- nicht initialisierte Variablen (`.bss`)
- Heap
- Stack

Diese Daten werden während der Programmausführung verändert.

---

# Quelle

Map-Datei: tiger_freertos_cm33_core0.map