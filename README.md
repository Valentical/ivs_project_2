# Kamkumačka – kalkulačka v C++ a Qt

Desktopová kalkulačka s grafickým rozhraním a vlastní matematickou knihovnou. Vznikla jako týmový projekt do předmětu IVS (Praktické aspekty vývoje software) na FIT VUT v Brně.

![Screenshot kalkulačky](screenshot.png)

## Funkce

- Sčítání, odčítání, násobení, dělení
- Mocnina, n-tá odmocnina, faktoriál, modulo
- Ošetření chybových stavů (dělení nulou, sudá odmocnina záporného čísla…)
- Nápověda přímo v aplikaci
- Program pro výpočet výběrové směrodatné odchylky (použitý k profilování knihovny)

## Technologie

- **C++17**, **Qt 6** (GUI)
- **GoogleTest** – unit testy, vývoj matematické knihovny metodou TDD
- **Doxygen** – dokumentace kódu
- **Valgrind / Callgrind** – profilování
- **Make**, instalátor ve formě AppImage

## Instalace

Hotové instalátory jsou ke stažení na stránce [Releases](https://github.com/Valentical/ivs_project_2/releases).

## Sestavení ze zdrojových kódů

Požadavky (Ubuntu): `g++`, `make`, `qt6-base-dev`, `libgtest-dev`, `doxygen`

```bash
cd src
make          # sestaví a spustí kalkulačku
make test     # spustí unit testy
make stddev   # sestaví program pro profiling
make doc      # vygeneruje dokumentaci
make help     # přehled všech cílů
```

## Struktura

| Složka | Obsah |
|---|---|
| `src/` | matematická knihovna, logika kalkulačky, GUI (`calculator-app/`) |
| `tests/` | unit testy a skript pro profiling |
| `profiling/` | program pro směrodatnou odchylku a zpráva z profilingu |
| `installers/` | instalační skripty |
| `docs/` | uživatelská příručka, plán a hodnocení projektu |
| `mockup/` | návrh dalších verzí UI |

## Autoři

Tým *KBKprofi s. r. o.*:

- Jiří Švec – logika kalkulačky, terminálové demo, instalátor
- Šimon Maňásek – matematická knihovna, testování, code review
- Matouš Pekař – Makefile, návrh a vývoj GUI, mockup
- Michal Bína – TDD testy, profiling, uživatelská příručka