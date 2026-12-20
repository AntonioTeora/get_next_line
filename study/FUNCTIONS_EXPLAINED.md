# Analisi delle funzioni

## Funzione pubblica mandatory

### `get_next_line`

- Obiettivo: restituire la riga successiva per `fd`.
- Parametri: `fd`, il file descriptor da leggere.
- Valore restituito: riga allocata nell'heap oppure `NULL` in caso di EOF o errore.
- Variabili: `g_stash` conserva i byte non ancora restituiti.
- Funzionamento: valida gli argomenti, legge, estrae la riga e aggiorna lo stash.

`g_stash` è stato statico privato del file sorgente, non una variabile globale.

## Funzioni helper mandatory

- `gnl_strlen`: calcola la lunghezza di una stringa terminata da `'\0'`.
- `gnl_join`: alloca la concatenazione, copia i due input e libera `s1`.
- `gnl_substr`: alloca e copia una porzione di stringa.
- `gnl_read_chunk`: esegue una singola `read()` e aggiunge i byte allo stash.
- `gnl_read`: ripete le letture fino a newline o EOF.
- `gnl_prepare_remaining`: crea i caratteri rimanenti dopo la riga.
- `gnl_extract`: crea la riga da restituire e aggiorna lo stash.

Se `malloc()` fallisce, il codice libera la memoria posseduta e restituisce `NULL`.
Se `read()` fallisce, libera lo stash e restituisce `NULL`.

## Funzione pubblica bonus

### `get_next_line_bonus`

`gnl_get_node(fd)` trova o crea lo stato associato al descriptor. La lettura e
l'estrazione lavorano sullo stash del nodo. Quando lo stash è vuoto, il nodo viene
rimosso.

## Funzioni helper bonus

- `gnl_get_node`: trova o alloca il nodo di un descriptor.
- `gnl_remove_node`: scollega e libera un nodo e il suo stash.
- `gnl_read_bonus`: legge i byte associati a un descriptor.
- `gnl_read_chunk_bonus`: esegue una lettura e concatena il blocco.
- `gnl_prepare_remaining_bonus`: prepara il resto della riga per il nodo.
- `gnl_extract_bonus`: estrae una riga dallo stash di un nodo.
- Le funzioni utility riproducono le operazioni length, join e substring.

L'unica variabile statica bonus è `g_nodes`, che punta alla testa della lista.
