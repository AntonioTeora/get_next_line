# Guida a Get Next Line

## Scopo

`get_next_line(int fd)` restituisce una riga alla volta da un file descriptor.
La riga include `\n` quando viene letta una newline. L'ultima riga puo non
terminare con `\n`.

## File descriptor

Un file descriptor è un intero che identifica una risorsa aperta per la lettura
o la scrittura. `0` è stdin, `1` è stdout e `2` è stderr. `open()` restituisce
il descriptor di un file. `read(fd, buffer, size)` legge al massimo `size` byte.
`close(fd)` rilascia il descriptor. EOF indica che non ci sono più byte da leggere.

Un file descriptor è diverso da `FILE *`: il primo usa l'interfaccia POSIX
basata su interi, mentre `FILE *` rappresenta lo stato di un file nel livello
standard C. In questo progetto si usa l'interfaccia dei descriptor.

## BUFFER_SIZE

`BUFFER_SIZE` è il numero massimo di byte richiesti a ogni chiamata a `read()`.
Gli header mandatory e bonus usano `42` quando il macro non è definito durante
la compilazione. Con `-D BUFFER_SIZE=n` viene sostituito il valore predefinito.

Il progetto è stato testato con `1`, `2`, `42`, `100`, `10000000` e senza il
macro esplicito.

## Variabili statiche

Nel mandatory, `g_stash` conserva i byte già letti ma non ancora restituiti.
La durata statica permette di mantenere il valore tra le chiamate.

Nel bonus, `g_nodes` è l'unica variabile statica. Punta a una lista collegata
in cui ogni nodo associa un file descriptor al proprio stash.

Le variabili statiche non sono globali: sono dichiarate dentro il file sorgente
e quindi private a quel file. Senza inizializzatore esplicito sono inizializzate
a `NULL`.

## Memoria

Ogni riga restituita è allocata nell'heap. Il chiamante deve eseguire `free()`.
Lo stash e i nodi bonus vengono liberati internamente in caso di errore, EOF o
assenza di caratteri rimasti. Il buffer viene liberato dopo ogni operazione di
lettura.

## Algoritmo

1. Rifiutare file descriptor negativi e `BUFFER_SIZE` non positivi.
2. Leggere fino a trovare `\n` oppure fino a ricevere `0` o `-1` da `read()`.
3. Concatenare ogni blocco letto allo stash.
4. Cercare il newline nello stash.
5. Allocare la riga fino al newline compreso.
6. Conservare i byte successivi nello stash rimanente.
7. In EOF, restituire una volta lo stash finale e poi restituire `NULL`.

L'implementazione non usa `lseek()`, variabili globali o libft.
