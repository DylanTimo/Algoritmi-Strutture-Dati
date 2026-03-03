#include <stdio.h>
#include <stdlib.h>
#include "prio_queue.h"

struct Task{
    int ID;
    int Start;
    int Length;
    int Priority;
};

// HYBRID comparison: 
// - Primary: compare by Priority (for heap ordering)
// - Secondary: compare by ID (for uniqueness in hash table)
int task_compare(const void *a, const void *b) {
    const struct Task *t1 = a;
    const struct Task *t2 = b;
    
    if(t1->Priority > t2->Priority) return 1;
    if(t1->Priority < t2->Priority) return -1;
    
    // Same priority: compare by ID to ensure uniqueness
    if (t1->ID < t2->ID) return -1;
    if (t1->ID > t2->ID) return 1;
    return 0;  // Same task
}

static unsigned long simple_hash(const void *a) {
    const struct Task *t = a;
    return (unsigned long)t->ID;
}

int read_tasks(const char *filename, struct Task **tasks_out) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return -1;

    char line[256];
    int count = 0;

    // Count rows (NO header)
    while (fgets(line, sizeof(line), fp))
        count++;

    if (count == 0) {
        fclose(fp);
        return 0;
    }

    rewind(fp);

    struct Task *tasks = malloc(sizeof(struct Task) * (unsigned long)count);
    if (!tasks) {
        fclose(fp);
        return -1;
    }

    for (int i = 0; i < count; i++) {
        if (!fgets(line, sizeof(line), fp)) {
            free(tasks);
            fclose(fp);
            return -1;
        }
        if (sscanf(line, "%d,%d,%d,%d",
                   &tasks[i].ID,
                   &tasks[i].Start,
                   &tasks[i].Length,
                   &tasks[i].Priority) != 4) {
            free(tasks);
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    *tasks_out = tasks;
    return count;
}

void run_sim(PriorityQueue *pq, struct Task *tasks, int num_tasks, FILE *out) {
    int t = 0;   // Clock time
    int next_task = 0;
    int completed = 0;

    while (completed < num_tasks) {
        // Push all tasks that have arrived by time t
        while (next_task < num_tasks && tasks[next_task].Start <= t) {
            struct Task *tcopy = malloc(sizeof(struct Task));
            if (!tcopy)
                return;
            *tcopy = tasks[next_task];
            int r = priority_queue_push(pq, tcopy);
            if (r <= 0) {
                free(tcopy);
            }
            next_task++;
        }

        // If no tasks are available, jump to next task start time
        if (priority_queue_size(pq) == 0) {
            if (next_task < num_tasks) {
                t = tasks[next_task].Start;
            } else {
                break;
            }
            continue;
        }

        struct Task *task = priority_queue_top(pq);
        priority_queue_pop(pq);

        int start_time = t;
        int end_time = t + task->Length;

        fprintf(out, "%d,%d,%d\n",
                task->ID,
                start_time,
                end_time);
        
        free(task);
        t = end_time;
        completed++;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    struct Task *tasks = NULL;
    int num_tasks = read_tasks(argv[1], &tasks);
    if (num_tasks < 0) {
        fprintf(stderr, "Errore lettura file\n");
        return 1;
    }

    if (num_tasks == 0) {
        FILE *out_empty = fopen(argv[2], "w");
        if (out_empty)
            fclose(out_empty);
        free(tasks);
        return 0;
    }

    FILE *out = fopen(argv[2], "w");
    if (!out) {
        free(tasks);
        return 1;
    }

    PriorityQueue *pq = priority_queue_create(task_compare, simple_hash);
    if (!pq) {
        fclose(out);
        free(tasks);
        return 1;
    }

    run_sim(pq, tasks, num_tasks, out);

    priority_queue_free(pq);
    fclose(out);
    free(tasks);

    return 0;
}