Denne fil er AI-genereret

# Forth-Interpretor

En interpretor til det stakbaserede sprog Forth, skrevet i C. Hashtabeller og stak er implementeret fra bunden.

## Det kan den

- Regning og sammenligning: `+ - * / mod = < > and or invert`
- Stakoperationer: `dup drop swap over rot clear`
- Udskrift: `.`, `emit`, `cr` og `." tekst"`
- Betingelser: `if ... else ... then`
- Løkker, også indlejrede: `do ... loop` med tælleren `i`
- Egne kommandoer: `: navn ... ;`

## Kom i gang

```
gcc main.c -o forth -lm
./forth
```

Filen `input.txt` skal ligge i samme mappe. Afslut med Ctrl+C.

## Eksempel

```
: kvadrat dup * ;
7 kvadrat .
49

5 0 do i . loop
0 1 2 3 4
```

## Opbygning

| Fil | Indhold |
|---|---|
| `main.c` | Læser input og starter fortolkningen |
| `functions.h` | Opdeling af input, indbyggede kommandoer, løkker og betingelser |
| `interpretor.h` | Samler stakke og hashtabeller |
| `hashMapArray.h` | Hashtabel til kommandoer og variabler |
| `stackArray.h` | Stakken |
| `test_generator.c` | Påbegyndt generator til tilfældige testprogrammer |

## Kendte mangler

- Variabler (`variable`, `!` og `@`) gemmer adresser som `int` og kan få programmet til at gå ned på 64-bit systemer.
- `+loop` er ikke implementeret.
