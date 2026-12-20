# Live coding

Gli esercizi contengono indizi progressivi e una soluzione separata. Prova prima
a completare la consegna senza consultare la sezione Soluzioni.

## Esercizio 1: riscrivere un helper

Consegna: reimplementa `gnl_strlen` senza guardare il codice.

Concetti: loop, terminatore `'\0'`, `size_t`.

Indizio 1: inizializza l'indice a zero.

Indizio 2: avanza finché il carattere esiste.

Indizio 3: restituisci il numero di caratteri prima del terminatore.

## Esercizio 2: modificare la ricerca del newline

Consegna: modifica l'estrazione per trovare `'\n'`.

Concetti: substring, allocazione, caratteri rimanenti.

Indizio 1: percorri lo stash fino a `'\n'`.

Indizio 2: includi il newline nella lunghezza della riga.

Indizio 3: il resto comincia alla lunghezza della riga.

## Esercizio 3: modificare il buffer

Consegna: adatta il loop per `BUFFER_SIZE=1`.

Concetti: letture parziali, heap, terminatore.

Indizio 1: alloca `BUFFER_SIZE + 1`.

Indizio 2: scrivi `buffer[read_size]='\0'`.

Indizio 3: ferma il loop a newline o EOF.

## Esercizio 4: gestire un descriptor invalido

Consegna: fai restituire `NULL` a `get_next_line(-1)`.

Concetti: validazione degli argomenti.

Indizio 1: controlla prima di allocare o leggere.

Indizio 2: usa il controllo `fd < 0`.

## Esercizio 5: trovare un memory leak

Consegna: individua e correggi un leak nel ramo di errore.

Concetti: ownership, buffer, stash.

Indizio 1: traccia separatamente buffer e stash.

Indizio 2: libera entrambe le allocazioni prima di `NULL`.

## Esercizio 6: correggere un invalid read

Consegna: correggi una lettura oltre lo stash.

Concetti: dimensioni, puntatori vecchi, limiti.

Indizio 1: crea il resto prima di liberare lo stash.

Indizio 2: non leggere un puntatore dopo `free()`.

## Esercizio 7: spiegare una variabile statica

Consegna: spiega perché `g_stash` sopravvive alle chiamate.

Concetti: durata di storage, stato persistente.

Indizio 1: una variabile statica non viene distrutta al ritorno della funzione.

Indizio 2: conserva i byte letti ma non restituiti.

## Esercizio 8: modifica richiesta dal valutatore

Consegna: restituisci `NULL` per un descriptor già chiuso.

Concetti: errore `read()`, pulizia dello stato.

Indizio 1: su descriptor chiuso `read()` restituisce `-1`.

Indizio 2: libera lo stash associato e restituisci `NULL`.

# Soluzioni

## Soluzione 1

```c
size_t gnl_strlen(char *str)
{
    size_t i;

    i = 0;
    while (str && str[i])
        i++;
    return (i);
}
```

## Soluzione 2

```c
len = 0;
while ((*stash)[len] && (*stash)[len] != '\n')
    len++;
if ((*stash)[len] == '\n')
    len++;
```

## Soluzione 3

```c
buffer = malloc(BUFFER_SIZE + 1);
size = read(fd, buffer, BUFFER_SIZE);
if (size > 0)
{
    buffer[size] = '\0';
    stash = gnl_join(stash, buffer);
}
```

## Soluzioni 4-8

4. Aggiungi `if (fd < 0) return (NULL);` prima di allocare.
5. In caso di errore da `read()`, libera buffer e stash.
6. Alloca una copia del resto, poi libera il vecchio stash.
7. `g_stash` mantiene il proprio stato grazie alla durata statica.
8. Il ramo di errore di `read()` libera lo stato e restituisce `NULL`.
