#include <iostream>
#include <vector>
#include <string>
using namespace std;

#define DISK_SIZE 100  // Define the size of the disk
#define INDEX_BLOCKS 10  // Define number of blocks for indexed allocation

// Disk block (-1 means free, other values represent occupied blocks by a file)
vector<int> disk(DISK_SIZE, -1);

// Struct to store file information
struct FileEntry {
    string name;
    int size;
    int startBlock;
    vector<int> indexBlock; // For indexed allocation
    string type;  // Allocation type (contiguous/linked/indexed)
};

// File table
vector<FileEntry> fileTable;

// Function to initialize the disk
void initialize_disk() {
    for (int i = 0; i < DISK_SIZE; i++) {
        disk[i] = -1;  // Mark all blocks as free (-1 means free)
    }
}

// Function to check if enough contiguous space exists
int contiguous_allocation(string file_name, int file_size) {
    int startBlock = -1, freeCount = 0;

    // Search for consecutive free blocks
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {  // If block is free
            if (freeCount == 0) startBlock = i;  // Mark the potential start of the file
            freeCount++;
        } else {
            freeCount = 0;  // Reset free block count if a used block is encountered
        }

        if (freeCount == file_size) {
            break;  // Exit loop once enough contiguous space is found
        }
    }

    // Allocate blocks if there is enough space
    if (freeCount == file_size) {
        for (int i = startBlock; i < startBlock + file_size; i++) {
            disk[i] = fileTable.size();  // Mark block as used by the file
        }

        // Add file to file table
        fileTable.push_back({file_name, file_size, startBlock, {}, "contiguous"});
        cout << "File " << file_name << " created using contiguous allocation.\n";
        return 1;  // Success
    } else {
        cout << "Not enough space.\n";
        return 0;  // Not enough space
    }
}

// Linked allocation method
int linked_allocation(string file_name, int file_size) {
    int freeCount = 0, previousBlock = -1, startBlock = -1;

    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {  // If the block is free
            if (freeCount == 0) startBlock = i;  // Mark the first block of the file
            freeCount++;

            if (previousBlock != -1) {
                disk[previousBlock] = i;  // Link the previous block to this one
            }

            previousBlock = i;

            if (freeCount == file_size) {
                disk[previousBlock] = -2;  // Mark the last block with -2 (end of file)
                break;
            }
        }
    }

    if (freeCount == file_size) {
        // Add file to file table
        fileTable.push_back({file_name, file_size, startBlock, {}, "linked"});
        cout << "File " << file_name << " created using linked allocation.\n";
        return 1;  // Success
    } else {
        cout << "Not enough space.\n";
        return 0;  // Not enough space
    }
}

// Indexed allocation method
int indexed_allocation(string file_name, int file_size) {
    int indexBlock = -1, freeCount = 0;

    // Search for an index block
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {
            indexBlock = i;
            disk[i] = fileTable.size();  // Mark as index block
            break;
        }
    }

    if (indexBlock == -1) {
        cout << "Not enough space for index block.\n";
        return 0;  // No space for index block
    }

    vector<int> index(file_size);

    // Search for free blocks for the file
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {
            index[freeCount] = i;
            disk[i] = fileTable.size();  // Mark block as used
            freeCount++;

            if (freeCount == file_size) break;
        }
    }

    if (freeCount == file_size) {
        // Add file to file table
        fileTable.push_back({file_name, file_size, indexBlock, index, "indexed"});
        cout << "File " << file_name << " created using indexed allocation.\n";
        return 1;  // Success
    } else {
        cout << "Not enough space.\n";
        disk[indexBlock] = -1;  // Free the index block
        return 0;  // Not enough space
    }
}

// Function to show the current state of the disk
void show_disk() {
    cout << "Disk state:\n";
    for (int i = 0; i < DISK_SIZE; i++) {
        cout << disk[i] << " ";
    }
    cout << endl;
}

// Function to display the file table
void show_file_table() {
    cout << "File Table:\n";
    for (const auto& file : fileTable) {
        cout << "File " << file.name << ", Size: " << file.size
             << ", Start Block: " << file.startBlock
             << ", Type: " << file.type << endl;
    }
}

// Main function to handle user inputs
int main() {
    initialize_disk();  // Initialize the disk with free blocks (-1)

    string command, file_name, allocation_method;
    int file_size;

    while (true) {
        cout << "Enter command (create/show/show_file/exit): ";
        cin >> command;

        if (command == "create") {
            cout << "Enter file name: ";
            cin >> file_name;
            cout << "Enter file size: ";
            cin >> file_size;
            cout << "Enter allocation method (contiguous/linked/indexed): ";
            cin >> allocation_method;

            if (allocation_method == "contiguous") {
                contiguous_allocation(file_name, file_size);
            } else if (allocation_method == "linked") {
                linked_allocation(file_name, file_size);
            } else if (allocation_method == "indexed") {
                indexed_allocation(file_name, file_size);
            } else {
                cout << "Invalid allocation method.\n";
            }
        } else if (command == "show") {
            show_disk();
        } else if (command == "show_file") {
            show_file_table();
        } else if (command == "exit") {
            break;
        } else {
            cout << "Invalid command.\n";
        }
    }

    return 0;
}
