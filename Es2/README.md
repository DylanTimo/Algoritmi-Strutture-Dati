## **Relazione ASD Ex2**
1. **Obiettivo**
L’obiettivo dell’esercizio è stato progettare e implementare una libreria generica di hash table con concatenamento e utilizzarla per calcolare la parola più frequente in un file di testo, considerando solo parole di lunghezza almeno pari a un valore minimo dato.
La struttura dati deve accettare chiavi e valori di tipo generico, fornendo operazioni fondamentali di inserimento, ricerca, rimozione e distruzione.

2. **Struttura dati**
La hash table è implementata tramite concatenamento, ogni posizione dell’array (nodes) contiene una lista collegata di nodi (HashNode).
Ogni nodo contiene:
  - **key**: puntatore generico alla chiave
  - **value**: puntatore generico al valore
  - **next**: puntatore al nodo successivo nella lista
La struttura principale HashTable mantiene **l'array di bucket** (HashNode** nodes), **capacità della tabella** (capacity) e **numero di elementi presenti** (size).
Utilizzata una funzione di confronto delle chiavi **(compare)** e una funzione hash **(hashFunc)** entrambe passate come paramentro al momento della creazione della HashTable.
La genericità è ottenuta tramite l’uso di void* per chiavi e valori e permette alla HashTable di non conoscere il tipo reale di chiavi e valori.
Questo approccio consente di riutilizzare la struttura con qualsiasi tipo di dato rendendola dinamica.

3. **Operazioni implementate**
Le operazioni più importanti sono:
- **L'inserimento (hash_table_put)**, dove:
viene calcolato l'indice con la funzione di hash dove poi sarà inserito il nodo in concatenazione con i nodi già presenti.
E' stata compiuta una scelta progettuale nel caso in cui esistesse già un nodo con la key passata come parametro dove viene aggiornato il valore value del nodo.
Sta all'utilizzatore decidere se permettere tale comportamento, ed in caso utilizzare i metodi appositi per controllare se esiste già un nodo con quella chiave.
- **Funzione di get (hash_table_get)**, dove:
viene restituito value nel caso in cui esiste un nodo con key uguale alla chiave passata come parametro.
Nel caso in cui non esistesse il nodo viene restituito NULL.
- **Funzione (hash_table_keyset)**, dove:
viene restituito un array allocato dinamicamente che contiene tutte le chiavi dei nodi presenti nella HashTable.
*L'array è null-terminato.*

4. **Gestione della memoria e ownership**
Una scelta progettuale importante riguarda la proprietà della memoria dove nel progetto si è deciso che la hash table non è proprietaria di chiavi e valori che inserisce.
Essa memorizza solo i puntatori e la allocazione e la deallocazione di chiavi e valori è responsabilità del chiamante.
Di conseguenza **hash_table_free** libera solo nodi, array di nodi e struttura principale e chi utilizza la hash table deve liberare esplicitamente chiavi e valori.
Questa scelta rende l’API più generica e riduce le assunzioni sui tipi dei dati memorizzati.

5. **Problemi riscontrati e punti critici**
- 5.1 **Gestione della memoria**
Uno dei problemi principali è stato il *use-after-free*, chiavi e valori venivano liberati mentre i nodi erano ancora presenti nella hash table.
Questo causava accessi a memoria non valida durante i confronti (strcmp).
La soluzione corretta è stata rimuovere ogni chiave dalla hash table prima di liberare key e value oppure liberare key e value solo dopo la distruzione completa della struttura.
- 5.2 **Const e free**
L’uso di const void* ha generato warning durante la deallocazione.
La scelta progettuale corretta è non liberare key e value dentro la hash table.