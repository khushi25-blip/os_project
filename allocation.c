#include <stdio.h>

#define MAX_ITEMS 100

static void print_allocation(const int blocks[], const int processes[],
                             const int allocation[], int process_count)
{
    printf("\nProcess\tSize\tAllocated block\tInternal fragmentation\n");
    for (int i = 0; i < process_count; ++i) {
        if (allocation[i] == -1) {
            printf("P%d\t%d\tNot allocated\t-\n", i + 1, processes[i]);
        } else {
            int block = allocation[i];
            printf("P%d\t%d\tB%d\t\t%d\n", i + 1, processes[i],
                   block + 1, blocks[block] - processes[i]);
        }
    }
}

static void first_fit(const int blocks[], int block_count,
                     const int processes[], int process_count)
{
    int available[MAX_ITEMS];
    int allocation[MAX_ITEMS];

    for (int i = 0; i < block_count; ++i) {
        available[i] = 1;
    }

    for (int i = 0; i < process_count; ++i) {
        allocation[i] = -1;
        for (int j = 0; j < block_count; ++j) {
            if (available[j] && blocks[j] >= processes[i]) {
                allocation[i] = j;
                available[j] = 0;
                break;
            }
        }
    }

    print_allocation(blocks, processes, allocation, process_count);
}

static void best_fit(const int blocks[], int block_count,
                     const int processes[], int process_count)
{
    int available[MAX_ITEMS];
    int allocation[MAX_ITEMS];

    for (int i = 0; i < block_count; ++i) {
        available[i] = 1;
    }

    for (int i = 0; i < process_count; ++i) {
        allocation[i] = -1;
        for (int j = 0; j < block_count; ++j) {
            if (available[j] && blocks[j] >= processes[i] &&
                (allocation[i] == -1 || blocks[j] < blocks[allocation[i]])) {
                allocation[i] = j;
            }
        }
        if (allocation[i] != -1) {
            available[allocation[i]] = 0;
        }
    }

    print_allocation(blocks, processes, allocation, process_count);
}

static void worst_fit(const int blocks[], int block_count,
                      const int processes[], int process_count)
{
    int available[MAX_ITEMS];
    int allocation[MAX_ITEMS];

    for (int i = 0; i < block_count; ++i) {
        available[i] = 1;
    }

    for (int i = 0; i < process_count; ++i) {
        allocation[i] = -1;
        for (int j = 0; j < block_count; ++j) {
            if (available[j] && blocks[j] >= processes[i] &&
                (allocation[i] == -1 || blocks[j] > blocks[allocation[i]])) {
                allocation[i] = j;
            }
        }
        if (allocation[i] != -1) {
            available[allocation[i]] = 0;
        }
    }

    print_allocation(blocks, processes, allocation, process_count);
}

static int read_sizes(const char *prompt, int sizes[], int count)
{
    printf("%s\n", prompt);
    for (int i = 0; i < count; ++i) {
        printf("  %d: ", i + 1);
        if (scanf("%d", &sizes[i]) != 1 || sizes[i] <= 0) {
            fprintf(stderr, "Please enter a positive integer size.\n");
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    int blocks[MAX_ITEMS];
    int processes[MAX_ITEMS];
    int block_count;
    int process_count;

    printf("Number of memory blocks (1-%d): ", MAX_ITEMS);
    if (scanf("%d", &block_count) != 1 ||
        block_count < 1 || block_count > MAX_ITEMS) {
        fprintf(stderr, "Invalid number of memory blocks.\n");
        return 1;
    }

    if (!read_sizes("Enter the sizes of the memory blocks:", blocks,
                    block_count)) {
        return 1;
    }

    printf("Number of processes (1-%d): ", MAX_ITEMS);
    if (scanf("%d", &process_count) != 1 ||
        process_count < 1 || process_count > MAX_ITEMS) {
        fprintf(stderr, "Invalid number of processes.\n");
        return 1;
    }

    if (!read_sizes("Enter the sizes of the processes:", processes,
                    process_count)) {
        return 1;
    }

    puts("\n--- First fit ---");
    first_fit(blocks, block_count, processes, process_count);

    puts("\n--- Best fit ---");
    best_fit(blocks, block_count, processes, process_count);

    puts("\n--- Worst fit ---");
    worst_fit(blocks, block_count, processes, process_count);

    return 0;
}
