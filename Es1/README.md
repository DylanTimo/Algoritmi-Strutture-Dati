# **Relazione ASD Ex1**
## **Tabelle dei tempi**
|Field|k value|Time (m:s)|
|:----|:------|:---------|
|1    |0      |0:7       |
|1    |10     |0:9       |
|1    |20     |0:8       |
|1    |30     |0:10      |
|1    |50     |0:13      |
|1    |100    |0:19      |
|1    |500    |1:05      |
|1    |1000   |2:05      |
|1    |5000   |5:00>     |
|2    |0      |0:13      |
|2    |10     |0:15      |
|2    |50     |0:19      |
|3    |0      |0:12      |
|3    |10     |0:14      |
|3    |50     |0:17      |
|4    |0      |0:15      |
|4    |10     |0:17      |
|4    |50     |0:24      |

*I dati sono stati ottenuti facendo girare il programma su macchina virtuale*
- I risultati corrispondo perfettamente alle aspettative teoriche
- Prendendo i test effettuati con **Field 1**, il valore ottimale sembra essere **30** con un tempo di esecuzione pari a **10 secondi**;
questo sembra essere il giusto punto di incontro per ottenere i vantaggi di entrambi gli algoritmi. 
Per una base di dati piccola **selection sort** sembra essere migliore grazie al suo minore overhead nonostante abbia complessità O(n²).
Invece per una base di dati di medie/grandi dimensioni **quick sort** rappresenta la migliore soluzione data la sua complessità media O(n log n).
- L'approccio ibrido godendo di entrambi i vantaggi riduce i tempi di esecuzione.
- Si sono notate delle differenze tra i tempi di esecuzione con **Field** diversi dato il minore costo di confronto, la minore dimensione e semplicità del tipo, senza dimenticarsi dei possibili accessi sparsi delle stringhe.
