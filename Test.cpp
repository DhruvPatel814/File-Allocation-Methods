#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>  // For rand()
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

// Function to get a random free block
int get_random_free_block() {
    while (true) {
        int randBlock = rand() % DISK_SIZE;
        if (disk[randBlock] == -1) {
            return randBlock;  // Return the block if it's free
        }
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

// Linked allocation method (Random block allocation)
int linked_allocation(string file_name, int file_size) {
    int previousBlock = -1, startBlock = -1;

    for (int i = 0; i < file_size; i++) {
        int currentBlock = get_random_free_block();  // Get a random free block

        if (i == 0) startBlock = currentBlock;  // Set the start block

        if (previousBlock != -1) {
            disk[previousBlock] = currentBlock;  // Link the previous block to this one
        }

        previousBlock = currentBlock;
    }

    // Mark the last block with -2 (end of file)
    disk[previousBlock] = -2;

    fileTable.push_back({file_name, file_size, startBlock, {}, "linked"});
    cout << "File " << file_name << " created using linked allocation.\n";
    return 1;  // Success
}

// Indexed allocation method
int indexed_allocation(string file_name, int file_size) {
    int indexBlock = get_random_free_block();  // Get a random free block for the index block

    vector<int> index(file_size);

    // Allocate random blocks for the file and update the index block
    for (int i = 0; i < file_size; i++) {
        int currentBlock = get_random_free_block();
        index[i] = currentBlock;  // Store the address in the index block
        disk[currentBlock] = fileTable.size();  // Mark block as used
    }

    disk[indexBlock] = fileTable.size();  // Mark index block as used

    fileTable.push_back({file_name, file_size, indexBlock, index, "indexed"});
    cout << "File " << file_name << " created using indexed allocation.\n";
    return 1;  // Success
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
