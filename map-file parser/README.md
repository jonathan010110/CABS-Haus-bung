gleichen Sektion addiert.
# Map-File Parser (Aufgabe Teil 2)

Dieses C#-Konsolenprogramm liest IAR-`*.map`-Dateien ein, parst die top-level
Sektionen aus der Sektionstabelle und gibt eine Zusammenfassung aus:
- je Sektion: Bytes in Dezimal und Hexadezimal
- Gesamtsumme: Bytes in Dezimal und Hexadezimal

## Voraussetzungen

- .NET SDK 10.0+ (`dotnet`)

## Dateien

- `MapFileParser.csproj`
- `Program.cs` (CLI-Programm)
- `tiger_freertos_cm7.map`
- `tiger_freertos_cm33_core0(1).map`
- `tiger_freertos_cm33.map`

## Build

Im Ordner `map-file parser`:

```powershell
dotnet build
```

## Aufruf (Windows CMD oder PowerShell)

Eine Datei:

```powershell
dotnet run -- tiger_freertos_cm7.map
```

Drei Beispieldateien:

```powershell
dotnet run -- tiger_freertos_cm7.map "tiger_freertos_cm33_core0(1).map" tiger_freertos_cm33.map
```

Ohne Dateiangabe werden automatisch alle `*.map` im aktuellen Ordner verarbeitet:

```powershell
dotnet run
```

## Aufruf (WSL)

```bash
dotnet run -- tiger_freertos_cm7.map
```

## Hinweise zur Parser-Logik

Das Programm summiert Zeilen mit folgendem Muster aus der Sektionstabelle:
- `"A0": ... 0x...`
- `"P3-P5", part 1 of 2: ... 0x...`

Wenn eine Sektion in mehreren Teilen (`part x of y`) auftaucht, werden die
Teilgroessen zur gleichen Sektion addiert.
