# Gestione della memoria

## Allocazioni mandatory

Il buffer usa `malloc(BUFFER_SIZE + 1)` perché la terminazione `'\0'` deve avere
spazio anche quando `read()` restituisce esattamente `BUFFER_SIZE` byte.
`gnl_join` alloca lo stash concatenato. `gnl_substr` alloca la riga e il resto.

Il chiamante possiede ogni riga restituita e deve chiamare `free()`.

## Memory leak

Un leak avviene quando memoria allocata non può più essere liberata. Lo stash viene
liberato dopo errore di lettura. In caso di EOF senza rimanenze lo stash diventa
`NULL`. Nel bonus viene rimosso il nodo del descriptor esaurito.

## Double free

`gnl_join` libera il vecchio stash dopo averne copiato il contenuto. Quella memoria
non deve essere liberata un'altra volta dal chiamante. L'estrazione libera il vecchio
stash solo dopo aver creato riga e resto. Ogni allocazione ha un unico proprietario.

## Invalid read e invalid write

Un invalid read può verificarsi leggendo dopo `free()` oppure oltre i limiti.
Un invalid write può scrivere oltre l'allocazione. Il buffer è dimensionato
`BUFFER_SIZE + 1` e il terminatore viene scritto solo in `buffer[read_size]`,
con `read_size <= BUFFER_SIZE`.

## Use after free

Dopo `free(s1)`, `gnl_join` non usa più il vecchio puntatore. L'estrazione conserva
una nuova copia del resto prima di liberare lo stash vecchio.

## Puntatori NULL

Il codice verifica i risultati di `malloc()` prima dell'uso. `gnl_join` tratta
entrambi gli input come potenzialmente `NULL`. La riga pubblica restituisce `NULL`
per EOF o errore.

## Stringhe vuote

Uno stash vuoto non contiene una riga da restituire. In EOF il programma restituisce
`NULL` se non restano byte. Una riga formata dal solo `'\n'` è valida e ha lunghezza
pari a uno.
