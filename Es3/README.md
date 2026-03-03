## **Relazione ASD Ex3**
1. **Obiettivo dell’esercizio**
L’obiettivo dell’esercizio è stato quello di progettare e implementare una libreria che realizzasse una Priority Queue (coda con priorità) efficiente, basata su una struttura heap ternario (3-ary heap), supportata da una hash table per consentire l’accesso diretto agli elementi e la loro rimozione in tempo logaritmico.
La priority queue è stata utilizzata per simulare l’esecuzione di task letti da file, ciascuno caratterizzato da:ID, tempo di inizio, durata, priorità.

2. **Strutture dati utilizzate**
- 2.1 **Heap ternario**
La priority queue è implementata tramite un heap ternario, memorizzato in un array dinamico tasks[].
Per un nodo in posizione i:
  - padre: parent(i) = (i - 1) / 3
  - figli: child(i, k) = 3 * i + k   con k ∈ {1,2,3}
Questo tipo di heap consente una riduzione dell’altezza rispetto al heap binario, mantenendo una complessità O(log n) per le operazioni fondamentali.

- 2.2 **Hash Table di supporto**
L’introduzione di una hash table come struttura di supporto permette di ottenere un accesso diretto agli elementi in tempo **O(1)**, rendendo possibile la rimozione di un elemento arbitrario in **O(log n)**, operazione che non sarebbe efficiente con un heap tradizionale.
Alla priority queue è associata quindi una hash table che mappa ogni elemento inserito a una struttura:
typedef struct {
    int index;
} PQIndex;
In questo modo ogni elemento conosce la sua posizione nell’heap ed è possibile rimuovere un elemento arbitrario in O(log n).
L’accesso agli indici è **O(1)**.

3. **Operazioni implementate**
- **Inserimento (priority_queue_push)**, dove:
si verifica che l’elemento non sia già presente nella queue
inserimento dell’elemento in fondo all’array
inserimento della coppia (elemento → indice) nella hash table
ripristino della proprietà di heap tramite heapify_up
L’operazione ha complessità O(log n).

**Rimozione del massimo (priority_queue_pop)**, dove: 
avviene la rimozione dell’elemento con priorità massima rimuovendo immediatamente l’elemento dalla hash table spostando l’ultimo elemento dell’heap in posizione 0
aggiornamento del suo indice nella hash table applicando heapify_down
Questa sequenza è fondamentale per mantenere l’invariante tra heap e hash table.

- Funzioni di ripristino dell’heap come **heapify_up** utilizzata dopo l’inserimento dove confronta il nodo con il padre, effettua swap se la priorità è maggiore e aggiorna gli indici nella hash table dopo ogni swap

- ed **heapify_down** utilizzata dopo una rimozione dove:
seleziona il miglior figlio tra i tre disponibili
effettua swap se necessario
aggiorna correttamente la hash table

4. **Invariante heap / hash table**
Durante tutta l’implementazione si è cercato di mantenere vero il seguente invariante:
∀ i : hash_table[heap[i]] → index == i
dove ogni elemento presente nell’heap deve avere una voce corretta nella hash table e nessun elemento rimosso deve rimanere nella hash table


5. **Problemi riscontrati e punti critici**
È stata implementata una funzione di controllo **(check_pq_invariant)** per verificare questa proprietà dopo ogni operazione critica

- 5.1 **Bug dell’invariante**
Il problema più complesso e che ha richiesto più tempo è stato un bug che causava:
**INVARIANT BROKEN: heap/map mismatch**
Il bug non era nella hash table, ma nell’ordine delle operazioni durante pop e remove.
In particolare, l’elemento veniva lasciato nella hash table mentre non era più presente nell’heap causando inconsistenza durante heapify
La soluzione è stata rimuovere l’elemento dalla hash table prima di qualsiasi swap o heapify

- 5.2 **Gestione della memoria**
Particolare attenzione è stata dedicata alla allocazione e deallocazione degli elementi Task e della corretta liberazione di PQIndex èer evitare dangling pointer nella hash table.

6. **Testing**
Il lavoro più impegnativo è stato il debugging dell’invariante heap/hash table, che ha richiesto un’analisi dettagliata delle interazioni tra le strutture dati.