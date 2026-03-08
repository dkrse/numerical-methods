# Numerické metódy: Katastrofická eliminácia pri konečných diferenciách

**Autor:** krse

## Scenár

Máme kompletný reťazec od fyziky po výpočet:

1. **Hypotéza**: Častica sa pohybuje po známej trajektórii
2. **Fyzikálny model**: Poloha je `x(t) = sin(t)`
3. **Matematický model**: Rýchlosť je `v(t) = dx/dt = cos(t)`
4. **Numerická metóda**: Aproximácia derivácie pomocou konečných diferencií

Presná odpoveď je `v(1.0) = cos(1) = 0.540302305868140...`

Numericky ju aproximujeme:

```
v ≈ [sin(t + h) - sin(t)] / h
```

Prirodzený predpoklad je: **menšie h → väčšia presnosť**. To je nesprávne.

## Problém

### Čo sa stane

S klesajúcim `h` sa presnosť najprv zlepšuje — ale potom sa **obráti** a
výsledok degraduje na úplný nezmysel:

| Veľkosť kroku `h` | Numerický výsledok | Relatívna chyba | Stav |
|--------------------|-------------------|-----------------|------|
| `1e-5`             | `0.540298...`     | `7.8e-6`        | Dobrý |
| `1e-8`             | `0.540302302...`  | `5.5e-9`        | Najlepší |
| `1e-12`            | `0.540345...`     | `8.0e-5`        | Horší ako 1e-5! |
| `1e-15`            | `0.555111...`     | `2.7e-2`        | Odpad |
| `1e-16`            | `0.000000...`     | `1.0e+0`        | Totálne zlyhanie |

V jednoduchej presnosti (`float`) je rozpad ešte dramatickejší — pri
`h = 1e-7` výsledok vyskočí na `1.192` (120% chyba) a potom skolabuje na `0.0`.

### Prečo sa to deje: Katastrofická eliminácia

Hlavnou príčinou je **odčítanie takmer rovnakých čísel**.

Čísla s pohyblivou rádovou čiarkou podľa IEEE 754 majú konečnú presnosť:

- `float` (32-bit): ~7 desatinných číslic presnosti
- `double` (64-bit): ~15–16 desatinných číslic presnosti

Keď je `h` veľmi malé, `sin(t + h)` a `sin(t)` sa zhodujú takmer vo všetkých
platných čísliciach. Napríklad pri `h = 1e-15`:

```
sin(1.000000000000001) = 0.84147098480789[????]
sin(1.000000000000000) = 0.84147098480789[????]
                                          ^^^^
                              po odčítaní zostáva iba šum
```

Odčítanie eliminuje všetky zmysluplné číslice a zanechá iba **zaokrúhľovací
šum**. Delenie tohto šumu malým `h` ho potom **enormne zosilní**.

Toto nie je chyba v kóde. Je to fundamentálna vlastnosť aritmetiky s konečnou
presnosťou. Fyzika je správna, matematika je správna, kód je správny — ale
čísla sú nesprávne.

### Dve súperiace chyby

Existujú dva zdroje chýb, ktoré proti sebe bojujú:

1. **Chyba orezania (truncation error)** — matematická aproximačná chyba
   z použitia konečného `h` namiesto skutočného limitu. Klesá s `h → 0`.

2. **Chyba zaokrúhľovania (rounding error)** — chyba aritmetiky s pohyblivou
   rádovou čiarkou pri odčítaní takmer rovnakých čísel. Rastie s `h → 0`.

Celková chyba je ich súčet. Existuje **optimálny bod**, kde je `h` dostatočne
malé pre dobrú aproximáciu, ale dostatočne veľké na to, aby sa vyhlo
katastrofickej eliminácii.

Pre doprednú diferenciu s presnosťou `double`:

```
h_optimálne ≈ sqrt(strojové_epsilon) ≈ sqrt(2.2e-16) ≈ 1.5e-8
```

Toto presne zodpovedá tomu, čo ukazuje výstup — najlepšia presnosť pri
`h ≈ 1e-8`.

## Opravy

### Oprava 1: Centrálna diferencia

Namiesto doprednej diferencie `[f(t+h) - f(t)] / h` použite:

```
v ≈ [f(t+h) - f(t-h)] / (2h)
```

Toto má presnosť **O(h²)** namiesto **O(h)**, čo znamená oveľa rýchlejšiu
konvergenciu. Pri `h = 1e-5`:

| Metóda   | Relatívna chyba |
|----------|----------------|
| Dopredná | `7.8e-6`       |
| Centrálna| `2.1e-11`      |

O päť rádov lepšie pri rovnakej veľkosti kroku. Pretože konverguje rýchlejšie,
dosahuje vysokú presnosť pri väčších hodnotách `h` — bezpečne pred tým, než
sa zaokrúhľovacie chyby stanú problémom.

Optimálna veľkosť kroku pre centrálnu diferenciu:

```
h_optimálne ≈ cbrt(strojové_epsilon) ≈ cbrt(2.2e-16) ≈ 6.1e-6
```

Výsledná relatívna chyba je ~`9.3e-12`.

### Oprava 2: Výber optimálnej veľkosti kroku

Nikdy slepо nezmenšujte `h`. Zvoľte ho na základe rádu chyby metódy a
strojového epsilon `ε`:

| Metóda              | Rád chyby | Optimálne `h`  | Dosiahnuteľná chyba |
|---------------------|-----------|---------------|---------------------|
| Dopredná diferencia | O(h)      | `sqrt(ε)` ≈ `1.5e-8`  | ~`1.3e-8`   |
| Centrálna diferencia| O(h²)     | `cbrt(ε)` ≈ `6.1e-6`  | ~`9.3e-12`  |

Všeobecné pravidlo: pre metódu O(hⁿ) je optimálna veľkosť kroku
`h ≈ ε^(1/(n+1))`.

### Oprava 3: Richardsonova extrapolácia

Vypočítajte centrálnu diferenciu pri dvoch veľkostiach kroku, `h` a `h/2`,
a skombinujte ich na elimináciu vedúceho členu chyby:

```
v ≈ [4 · D(h/2) - D(h)] / 3
```

kde `D(h)` je odhad centrálnej diferencie pri veľkosti kroku `h`.

Toto produkuje metódu **O(h⁴)**. Pri `h = 1e-3`:

| Metóda       | Relatívna chyba |
|--------------|----------------|
| Dopredná     | `7.8e-4`       |
| Centrálna    | `1.7e-7`       |
| Richardson   | `6.6e-14`      |

To je **blízko strojovej presnosti** — pri veľkosti kroku iba `1e-3`.

## Zostavenie a spustenie

Požiadavky: `gcc` a `ghc`

```sh
make            # zostaví C aj Haskell
make -C c       # zostaví iba C
make -C haskell # zostaví iba Haskell
make clean      # odstráni artefakty zostavenia
```

Spustenie ukážok:

```sh
./c/build/rounding_demo         # problém (C)
./c/build/rounding_fix          # opravy (C)
./haskell/build/RoundingDemo    # problém (Haskell)
./haskell/build/RoundingFix     # opravy (Haskell)
```

## Štruktúra projektu

```
numerical-methods/
├── Makefile                 # hlavný, deleguje na podadresáre
├── README.md
├── docs/
│   └── numerical-methods_sk.md  # dokumentácia v slovenčine
├── c/
│   ├── Makefile
│   └── src/
│       ├── rounding_demo.c  # demonštruje problém
│       └── rounding_fix.c   # demonštruje opravy
└── haskell/
    ├── Makefile
    └── src/
        ├── RoundingDemo.hs  # demonštruje problém
        └── RoundingFix.hs   # demonštruje opravy
```

## Kľúčové poznatky

1. **Menšie `h` nie je vždy lepšie.** Existuje optimálna veľkosť kroku
   určená rovnováhou medzi chybou orezania a chybou zaokrúhľovania.

2. **Odčítanie takmer rovnakých čísel s pohyblivou rádovou čiarkou je
   nebezpečné.** Eliminuje platné číslice a zosilňuje šum.

3. **Metódy vyššieho rádu pomáhajú.** Centrálne diferencie (O(h²)) a
   Richardsonova extrapolácia (O(h⁴)) dosahujú vysokú presnosť pri väčších
   veľkostiach kroku, bezpečne nad prahom eliminácie.

4. **Správna hypotéza sa môže javiť ako nesprávna**, ak je numerická metóda
   naivná. Pochopenie aritmetiky s pohyblivou rádovou čiarkou je nevyhnutné
   predtým, než budeme dôverovať — alebo zamietať — výpočtové výsledky.

5. **Na jazyku nezáleží.** C a Haskell produkujú identické výsledky, pretože
   oba používajú aritmetiku s pohyblivou rádovou čiarkou podľa IEEE 754.
