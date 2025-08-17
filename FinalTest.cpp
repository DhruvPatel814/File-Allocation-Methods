#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // For formatting output
#include <cstdlib> // For rand()
using namespace std;

#define DISK_SIZE 100  // Define the size of the disk

// Disk block (-1 means free, other values represent occupied blocks by a file)
vector<int> disk(DISK_SIZE, -1);

// Struct to store file information
struct FileEntry {
    string name;
    int size;
    int startBlock;
    vector<int> indexBlock;  // For indexed allocation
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

// Function to calculate remaining memory
int remaining_memory() {
    int free_count = 0;
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) free_count++;
    }
    return free_count;
}

// Contiguous allocation method
int contiguous_allocation(string file_name, int file_size) {
    int startBlock = -1, freeCount = 0;

    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1) {  // If block is free
            if (freeCount == 0) startBlock = i;
            freeCount++;
        } else {
            freeCount = 0;
        }

        if (freeCount == file_size) break;
    }

    if (freeCount == file_size) {
        for (int i = startBlock; i < startBlock + file_size; i++) {
            disk[i] = fileTable.size();  // Mark block as used
        }

        fileTable.push_back({file_name, file_size, startBlock, {}, "contiguous"});
        cout << "File " << file_name << " created using contiguous allocation.\n";
        return 1;  // Success
    } else {
        cout << "Not enough space.\n";
        return 0;
    }
}

// Random number generator for disk allocation
int get_random_free_block() {
    while (true) {
        int randBlock = rand() % DISK_SIZE;
        if (disk[randBlock] == -1) {
            return randBlock;  // Return the block if it's free
        }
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

// Function to display the state of the disk in a formatted table
void show_disk() {
    cout << "Remaining memory :- " << remaining_memory() << endl;
    cout << "+-------------+---------------+-------------+------------------+" << endl;
    cout << "|  File Name  | Start Address | End Address | Size of the file |" << endl;
    cout << "+-------------+---------------+-------------+------------------+" << endl;

    for (const auto& file : fileTable) {
        int endBlock;
        if (file.type == "contiguous") {
            endBlock = file.startBlock + file.size - 1;
        } else if (file.type == "linked") {
            endBlock = file.startBlock;
            int next = disk[endBlock];
            while (next != -2) {
                endBlock = next;
                next = disk[endBlock];
            }
        } else if (file.type == "indexed") {
            endBlock = file.indexBlock.back();
        }

        cout << "| " << setw(11) << file.name
                << " | " << setw(13) << file.startBlock
                << " | " << setw(11) << endBlock
                << " | " << setw(16) << file.size << " |" << endl;
    }

    cout << "+-------------+---------------+-------------+------------------+" << endl;
}

// Function to display file details like partition location
void show_file_table() {
    for (const auto& file : fileTable) {
        cout << "File Name = " << file.name << endl;
        cout << "+------------------+------------------+------------------+" << endl;
        cout << "| Current Location |Next part Location| Partition Number |" << endl;
        cout << "+------------------+------------------+------------------+" << endl;

        if (file.type == "contiguous") {
            // Contiguous allocation: Blocks are in sequence
            for (int i = 0; i < file.size; i++) {
                cout << "| " << setw(16) << file.startBlock + i
                        << " | " << setw(16) << ((i == file.size - 1) ? "-1" : to_string(file.startBlock + i + 1))
                        << " | " << setw(16) << i << " |" << endl;
            }
        } else if (file.type == "linked") {
            // Linked allocation: Each block points to the next block
            int currentBlock = file.startBlock;
            int partition = 0;
            while (currentBlock != -2) {
                cout << "| " << setw(16) << currentBlock
                        << " | " << setw(16) << ((disk[currentBlock] == -2) ? "-1" : to_string(disk[currentBlock]))
                        << " | " << setw(16) << partition++ << " |" << endl;
                currentBlock = disk[currentBlock];
            }
        } else if (file.type == "indexed") {
            // Indexed allocation: Use an index block to store block pointers
            cout << "| " << setw(16) << file.startBlock  // Index block
                    << " | " << setw(16) << "Index Block"
                    << " | " << setw(16) << "Index" << " |" << endl;
            // Show blocks pointed to by the index block
            for (int i = 0; i < file.size; i++) {
                cout << "| " << setw(16) << file.indexBlock[i]   // Current block
                     << " | " << setw(16) << ((i == file.size - 1) ? "-1" : to_string(file.indexBlock[i + 1]))  // Next block
                        << " | " << setw(16) << i << " |" << endl;
            }
        }

        cout << "+------------------+------------------+------------------+" << endl;
    }
}

// Main function for user input and processing
int main() {
    initialize_disk();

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
