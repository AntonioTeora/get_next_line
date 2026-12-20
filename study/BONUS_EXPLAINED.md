# Spiegazione del bonus

## Requisito

Il bonus conserva stati separati per più file descriptor e usa una sola variabile
statica.

## Variabile statica

`g_nodes` è l'unica variabile statica. Punta al primo nodo della lista collegata.

Ogni nodo contiene:

- `fd`: identificatore del descriptor;
- `stash`: byte già letti ma non ancora restituiti;
- `next`: puntatore al nodo successivo.

## Ricerca del nodo

`gnl_get_node(fd)` cerca il descriptor in `g_nodes`. Se lo trova restituisce il
nodo esistente. Altrimenti alloca un nodo, inizializza lo stash a `NULL` e lo
collega in testa alla lista.

## Chiamate alternate

Una sequenza `fd3`, `fd4`, `fd3` usa nodi separati. Lo stash di `fd3` resta
disponibile per la chiamata successiva e non viene mescolato con quello di `fd4`.

## Pulizia

`gnl_remove_node(fd)` libera lo stash e il nodo, quindi collega i nodi rimasti.
È chiamata dopo errore o quando l'estrazione non lascia caratteri rimanenti.

## Limiti

La soluzione usa una lista dinamica, non una tabella fissa con `OPEN_MAX`.
Gestisce i descriptor aperti attualmente senza assumere un limite numerico fisso.
