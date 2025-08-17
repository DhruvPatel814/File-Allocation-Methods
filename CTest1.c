#include <stdio.h>
#include <string.h>

#define DISK_SIZE 100  // Define the size of the disk
#define INDEX_BLOCKS 10  // Define number of blocks for indexed allocation

int disk[DISK_SIZE];  // Array representing the disk blocks (-1 means free)
int file_count = 0;   // File count to track how many files have been created

// Struct to store file information
struct file_entry {
    char name[10];
    int size;
    int start_block;
    int index_block[INDEX_BLOCKS];  // For indexed allocation
    char type[15];  // Allocation type (contiguous/linked/indexed)
};

struct file_entry file_table[DISK_SIZE];  // File table

// Function to initialize the disk
void initialize_disk() {
    for (int i = 0; i < DISK_SIZE; i++) {
        disk[i] = -1;  // Mark all blocks as free (-1 means free)
    }
}

// Contiguous allocation function
int contiguous_allocation(char *file_name, int file_size) {
    int start_block = -1, free_count = 0;

    // Search for consecutive free blocks
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {  // If the block is free
            if (free_count == 0) start_block = i;  // Mark the potential start of the file
            free_count++;
        } else {
            free_count = 0;  // Reset free block count if a used block is encountered
        }

        if (free_count == file_size) {
            break;  // Exit the loop once enough contiguous space is found
        }
    }

    // Allocate blocks if there is enough space
    if (free_count == file_size) {
        for (int i = start_block; i < start_block + file_size; i++) {
            disk[i] = file_count;  // Mark block as used by the file
        }

        // Add file to file table
        strcpy(file_table[file_count].name, file_name);
        file_table[file_count].size = file_size;
        file_table[file_count].start_block = start_block;
        strcpy(file_table[file_count].type, "contiguous");
        file_count++;
        printf("File %s created using contiguous allocation.\n", file_name);
        return 1;  // Success
    } else {
        printf("Not enough space.\n");
        return 0;  // Not enough space
    }
}

// Linked allocation function
int linked_allocation(char *file_name, int file_size) {
    int free_count = 0, previous_block = -1, start_block = -1;

    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {  // If the block is free
            if (free_count == 0) start_block = i;  // Mark the first block of the file
            free_count++;

            if (previous_block != -1) {
                disk[previous_block] = i;  // Link the previous block to this one
            }

            previous_block = i;

            if (free_count == file_size) {
                disk[previous_block] = -2;  // Mark the last block with -2 (end of file)
                break;
            }
        }
    }

    if (free_count == file_size) {
        // Add file to file table
        strcpy(file_table[file_count].name, file_name);
        file_table[file_count].size = file_size;
        file_table[file_count].start_block = start_block;
        strcpy(file_table[file_count].type, "linked");
        file_count++;
        printf("File %s created using linked allocation.\n", file_name);
        return 1;  // Success
    } else {
        printf("Not enough space.\n");
        return 0;  // Not enough space
    }
}

// Indexed allocation function
int indexed_allocation(char *file_name, int file_size) {
    int index_block = -1, free_count = 0;

    // Search for an index block
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {
            index_block = i;
            disk[i] = file_count;  // Mark as index block
            break;
        }
    }

    if (index_block == -1) {
        printf("Not enough space for index block.\n");
        return 0;  // No space for index block
    }

    // Search for free blocks for the file
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {
            file_table[file_count].index_block[free_count] = i;
            disk[i] = file_count;  // Mark block as used
            free_count++;

            if (free_count == file_size) break;
        }
    }

    if (free_count == file_size) {
        // Add file to file table
        strcpy(file_table[file_count].name, file_name);
        file_table[file_count].size = file_size;
        file_table[file_count].start_block = index_block;
        strcpy(file_table[file_count].type, "indexed");
        file_count++;
        printf("File %s created using indexed allocation.\n", file_name);
        return 1;  // Success
    } else {
        printf("Not enough space.\n");
        disk[index_block] = -1;  // Free the index block
        return 0;  // Not enough space
    }
}

// Function to show the current state of the disk
void show_disk() {
    printf("Disk state:\n");
    for (int i = 0; i < DISK_SIZE; i++) {
        printf("%d ", disk[i]);
    }
    printf("\n");
}

// Function to display the file table
void show_file_table() {
    printf("File Table:\n");
    for (int i = 0; i < file_count; i++) {
        printf("File %s, Size: %d, Start Block: %d, Type: %s\n",
               file_table[i].name, file_table[i].size, file_table[i].start_block, file_table[i].type);
    }
}

// Main function
int main() {
    initialize_disk();  // Initialize the disk with free blocks (-1)

    char command[10], file_name[10], allocation_method[15];
    int file_size;

    while (1) {
        printf("Enter command (create/delete/show/show_file/exit): ");
        scanf("%s", command);

        if (strcmp(command, "create") == 0) {
            printf("Enter file name: ");
            scanf("%s", file_name);
            printf("Enter file size: ");
            scanf("%d", &file_size);
            printf("Enter allocation method (contiguous/linked/indexed): ");
            scanf("%s", allocation_method);

            if (strcmp(allocation_method, "contiguous") == 0) {
                contiguous_allocation(file_name, file_size);
            } else if (strcmp(allocation_method, "linked") == 0) {
                linked_allocation(file_name, file_size);
            } else if (strcmp(allocation_method, "indexed") == 0) {
                indexed_allocation(file_name, file_size);
            }
        } else if (strcmp(command, "show") == 0) {
            show_disk();
        } else if (strcmp(command, "show_file") == 0) {
            show_file_table();
        } else if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    return 0;
}
