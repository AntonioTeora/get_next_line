# Test

## Script

`tests/run_tests.sh` crea i file di fixture e compila il progetto con:

- `BUFFER_SIZE=1`
- `BUFFER_SIZE=2`
- `BUFFER_SIZE=42`
- `BUFFER_SIZE=100`
- `BUFFER_SIZE=10000000`
- `BUFFER_SIZE` non definito

Il bonus viene compilato con `BUFFER_SIZE=2`.

## Casi mandatory

La suite confronta l'output reale con quello atteso per:

- file vuoto;
- una riga con newline;
- ultima riga senza newline;
- file composto solo da newline;
- righe multiple;
- caratteri alfanumerici misti;
- riga molto lunga;
- chiamate ripetute dopo EOF;
- descriptor negativo, invalido e chiuso;
- lettura da stdin;
- descriptor che punta a una directory.

## Casi bonus

Due stati sono letti in alternanza:

- `fd1`: `A1\n`, `A2\n`, `A3`
- `fd2`: `B1\n`, `B2`

Sequenza attesa: `A1`, `B1`, `A2`, `B2`, `A3`, EOF.

## Memoria

Ogni eseguibile viene avviato con Valgrind:

```sh
valgrind --leak-check=full --error-exitcode=99
```

La suite è passata dopo la correzione dell'allocazione `BUFFER_SIZE + 1`,
individuata da Valgrind.
