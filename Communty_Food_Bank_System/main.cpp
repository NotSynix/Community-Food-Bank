/*

//////////////////////////////////////////////////بِسْمِ اللهِ الرَّحْمنِ الرَّحِيم//////////////////////////////////////////////////
///////////////////////////////////////{وَأَنْ لَيْسَ لِلإِنسَانِ إِلَّا مَا سَعَى ۝ وَأَنَّ سَعْيَهُ سَوْفَ يُرَى}///////////////////////////////////////

*/
#include <iostream>
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "BST.h"
#define endl "\n"
using namespace std;

BSTNode* root = nullptr;      // BST of the IDs of the batches that were taken

int nextHouseholdID = 1;   // household IDs also increment by one

// ---- waiting list (uses the Queue): households wait here when no batch is available ----
string waitName[100];      // the queue stores the ticket number, these arrays store the details
int waitFamily[100];
int waitCount = 0;         // next free ticket number

// give batch b to a household: LinkedList + BST + Stack are updated
void giveBatch(node* b, const string& name, int family) {
    b->taken = true;
    b->takerName = name;
    b->familySize = family;

    // Subtract family members from the donated batch's quantity
    int remainingQuantity = b->quantity - family;
    if (remainingQuantity < 0) {
        remainingQuantity = 0; // prevents negative quantity if family > batch quantity
    }

    b->quantity = remainingQuantity; //stores quantity new value of remainingQtity inside quantity

    bool ok = false;
    root = insert(root, b->batchID, ok);        // BST: remember this batch was taken
    if (!ok){ cout << "Batch "<< b->batchID << "is already recorded as taken.\n"; }
    
    Distribution d;                              // Stack: remember the last distribution
    d.householdID = nextHouseholdID++;
    d.householdName = name;
    d.foodName = b->foodName;
    d.quantity = b->quantity;
    d.given = b->familySize;
    push(d);
    cout << "\nHello " << name << "! You received batch ID: " << b->batchID << endl;
    printBatch(b);
}

// serve the waiting households (first in, first out) while batches are available
void serveWaitingList() {
    while (!isempty() && firstAvailableBatch() != nullptr) {
        int ticket = qDequeue();
        cout << "\n[Waiting list] Next in line: " << waitName[ticket] << endl;
        giveBatch(firstAvailableBatch(), waitName[ticket], waitFamily[ticket]);
    }
    if (isempty()) waitCount = 0;                // list is empty again: tickets start from 0
}

void donateBatch() {
    cout << "\n=== Donate a batch ===\n";
    string donor = getString("Enter your name: ");
    insertBatchSorted();                         // the ID is created automatically inside, but not shown to the donor
    cout << "Thank you " << donor << "! Your batch was added to the food bank.\n";
    serveWaitingList();                    // someone may be waiting for a batch
}

void takeBatch() {
    cout << "\n=== Take a batch ===\n";
    string name = getString("Enter your name: ");
    int family;
    while (true) {
        family = getInteger("Enter number of family members: ");
        if (family > 0) break;
        cout << "Family size must be positive.\n";
    }

    node* b = firstAvailableBatch();            // the batch closest to expiry
    if (b != nullptr && isempty()) {               // batch available and nobody waiting before you
        giveBatch(b, name, family);
        return;
    }

    // no batch available (or people are already waiting): join the waiting list
    if (isfull()) {
        cout << "The waiting list is full. Please come back later.\n";
        return;
    }
    waitName[waitCount] = name; //didn't quite catch that one
    waitFamily[waitCount] = family;
    qEnqueue(waitCount);
    waitCount++;
    cout << "No batch available right now. " << name << ", you were added to the waiting list (position "
         << queueSize() << ").\n";
 }

void showWaitingList() {
    cout << "\n=== Waiting list ===\n";
    if (isempty()) {
        cout << "Nobody is waiting.\n";
        return;
    }
    int pos = 1;
    for (int i = front; i <= rear; i++) {
        cout << pos++ << ". " << waitName[qData[i]] << " (family members: " << waitFamily[qData[i]] << ")\n";
    }
}

void searchBatch() {
    cout << "\n=== Search a batch ===\n";
    int id = getInteger("Enter batch ID: ");
    node* b = findBatch(id);
    if (b == nullptr) {
        cout << "Batch not found.\n";
        return;
    }
    printBatch(b);
    bool isTaken = searchBST(root, id);          // BST search

    while (true) {
        cout << "\n1. Update name\n2. Update family members\n3. Delete batch\n0. Back\n";
        int c = getInteger("Choice: ");
        if (c == 1) {
            if (!isTaken) { cout << "This batch was not taken yet.\n"; continue; }
            string oldName = b->takerName;
            b->takerName = getString("Enter new name: ");
            // update the LAST distribution too (only if it belongs to this batch)
            if (!isEmpty() && stackArr[top].householdName == oldName &&       //didn't catch that one too
                stackArr[top].foodName == b->foodName && stackArr[top].quantity == b->quantity)
                stackArr[top].householdName = b->takerName;
            cout << "Name updated.\n";
            printBatch(b);
        }
        else if (c == 2) {
            if (!isTaken) { cout << "This batch was not taken yet.\n"; continue; }
            int f = getInteger("Enter new number of family members: ");
            if (f < 1) { cout << "Family size must be positive.\n"; continue; }
            b->familySize = f;
            cout << "Family members updated.\n";
            printBatch(b);
        }
        else if (c == 3) {
            bool ok = false;
            if (isTaken) deleteNode(root, id, ok);   // remove from BST
            deleteBatch(id);                          // remove from linked list
            cout << "Batch " << id << " deleted.\n";
            return;
        }
        else if (c == 0) return;
        else cout << "Invalid choice.\n";
    }
}

void displayNumberOfTakenBatches() {
    int nodecounts = countNodes(root); // puts total of nodes numbers inside 'nodecounts'
    if (nodecounts == 0) {
        cout<<"0\n";
    } else {
        cout<<nodecounts<<"\n"; //types total of nodes number
    }
}
void FoodBankSystem() {
    cout << "Welcome to the Community Food Bank Management System!" << endl;
    while (true) {
        cout << "\n========== MENU ==========\n";
        cout << "1. Donate a batch\n";
        cout << "2. Delivered batch\n";
        cout << "3. Search batch by ID (update / delete)\n";
        cout << "4. View all batches\n";
        cout << "5. Show total number of taken batches\n";
        cout << "6. View IDs of taken batches (BST traversals options included)\n";
        cout << "7. Show last distribution\n";
        cout << "8. Show batch IDs in expiry order\n";
        cout << "9. Show waiting list\n";
        cout << "0. Exit\n";
        int choice = getInteger("Choice: ");
        if (choice == 1) { donateBatch(); }
        else if (choice == 2) takeBatch();
        else if (choice == 3) searchBatch();
        else if (choice == 4) printAllBatches();
        else if (choice == 5) displayNumberOfTakenBatches();
        else if (choice == 6) {
               if (root == nullptr) {
                   cout << "No batch was taken yet.\n";
               } else {
                   while (true) {
                       cout << "\n========== BATCH SORTING MENU ==========\n";
                       cout << "1. Sorted batch IDs (recommended)\n";
                       cout << "2. Tree branch order (top-down)\n";
                       cout << "3. Return to first menu\n";
                       int subchoice2 = getInteger("Choice: ");
                       if (subchoice2 == 1) {cout << "Inorder (sorted Patches): "; inorder(root);  cout << endl; }   //prints in an inorder way
                       else if (subchoice2 == 2) { cout << "Preorder (Top-Bottom): "; preorder(root); cout << endl; } //prints in a preorder way
                       else if (subchoice2 == 3) { break ;}
                       else { cout<<"Invalid choice.\n"; }
                                       }
                          }
                    }
        else if (choice == 7) stackPeek();
        else if (choice == 8) printfoodstocklist();
        else if (choice == 9) showWaitingList();
        else if (choice == 0) { cout << "For The Greater Good Of Humanity!\n"; return; }
        else { cout << "Invalid choice.\n"; }
    }
}

int main() {
    FoodBankSystem();
    return 0;
}