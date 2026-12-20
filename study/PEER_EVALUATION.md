# Domande per la peer evaluation

## Cos'è un file descriptor?

È un intero assegnato dal kernel per rappresentare una risorsa aperta, come un
file o un dispositivo.

## Perché serve una variabile statica?

Conserva i byte letti oltre la newline. Senza stato tra le chiamate quei byte
sarebbero persi.

## Perché non leggi tutto il file?

Ogni chiamata legge al massimo `BUFFER_SIZE` byte e si ferma appena lo stash
contiene una newline.

## Cosa succede a EOF?

Se lo stash contiene un'ultima riga non vuota, viene restituita una volta senza
aggiungere newline. La chiamata successiva restituisce `NULL`.

## Cosa succede se `read()` fallisce?

Il buffer e lo stash vengono liberati e viene restituito `NULL`.

## Perché la riga restituita è allocata?

Il chiamante deve poter usare la riga anche dopo l'aggiornamento dello stash
statico. L'allocazione nell'heap garantisce questa indipendenza.

## Come viene separato lo stato nel bonus?

Ogni nodo contiene `fd` e `stash`. La ricerca avviene per descriptor, quindi
chiamate alternate non mescolano i dati.

## Quante variabili statiche usa il bonus?

Una sola: `g_nodes`, che punta alla lista collegata.

## Perché non si usa `lseek()`?

È vietato dal subject. Inoltre cambierebbe la posizione del file. Il progetto
conserva i byte non restituiti nello stash.
