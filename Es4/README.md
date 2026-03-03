## **Relazione ASD Ex4**
1. **Obiettivo dell’esercizio**
L’obiettivo dell’esercizio è stato progettare e implementare una libreria per la gestione di grafi e utilizzare tale libreria per eseguire una visita in ampiezza (**Breadth-First Search, BFS**) su un grafo costruito.

2. **Strutture dati**
Il grafo è rappresentato tramite Hash table che associa a ogni nodo (chiave) la lista di adiacenza (valore).
Ogni nodo ha lista di adiacenza hashTable, contenenti puntatore al nodo di destinazione, eventuale etichetta (nel nostro caso, la distanza) ed puntatore al nodo successivo.

3. Gestione dei nodi e degli archi
- 3.1 **Inserimento nodi**
Un nodo viene aggiunto solo se non è già presente nel grafo, in caso di duplicato, l’operazione fallisce restituendo 0.
Il nodo viene usato come chiave della hash table.

- 3.2 **Inserimento archi**
Nei grafi non diretti, un arco logico è rappresentato da due archi fisici (uno per ciascuna direzione), ed il contatore degli archi (num_edges) viene incrementato una sola volta per arco logico.

- 3.3 **Etichette (distanze)**
Le distanze sono allocate dinamicamente durante il parsing del CSV.
Ogni etichetta è condivisa tra i due archi fisici di un grafo non diretto.


4. **Complessità**
L’algoritmo BFS ha complessità:
O(|V| + |E|)
poiché ogni nodo e ogni arco vengono visitati al più una volta.

5. **Testing**
Al testing è stata rivolta particolare attenzione data la complessità dell'esercizio, in particolare per risolvere dei problemi dovuti alla logica dietro alla **gestione dei duplicati** e della **memoria** dovuto ad essi.
Non meno attenzione è stata dedicata ai casi di grafi diretti e non diretti, e di labelled e non labelled, in quanto gli archi ed etichette cambiano il comportamento del codice e dei counter.

6. **Difficoltà riscontrate**
All'inizio le liste sono state implementate come AdjNode ma per rispettare le complessità il codice è stato cambiato sostituendo AdjNode con le hashTable.
Sono stati riscontrati problemi col tester online dove veniva ottenuto dei segmentation fault nonostante in locale veniva dato un risultato valido (anche con valgrind).
Per questo sono stati inseriti molti più controlli e particolare attenzione a non leggere valori possibilmente null o finire fuori array.