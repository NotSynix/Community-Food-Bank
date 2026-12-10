/*

//////////////////////////////////////////////////بِسْمِ اللهِ الرَّحْمنِ الرَّحِيم//////////////////////////////////////////////////
///////////////////////////////////////{وَأَنْ لَيْسَ لِلإِنسَانِ إِلَّا مَا سَعَى ۝ وَأَنَّ سَعْيَهُ سَوْفَ يُرَى}///////////////////////////////////////

*/

#ifndef COMMUNITY_FOOD_BANK_LINKEDLIST_H
#define COMMUNITY_FOOD_BANK_LINKEDLIST_H
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

// expiration date of a batch
struct linkedlistdata
{
    int day;
    int month;
    int year;
};

// one batch in the linked list
struct node
{
    linkedlistdata expirydate;
    int batchID;
    string foodName;
    int quantity;
    bool taken;          // false = still available
    string takerName;    // who took the batch
    int familySize;      // number of family members of the taker
    struct node *next;
};

struct node *head = nullptr;      // first node
struct node *current = nullptr;
int nextBatchID = 1;           // the ID auto-increments by one for every new batch

// print only the IDs of all batches (original function)
void printfoodstocklist()
{
    struct node *p = head;
    if (head == nullptr)
    {
        cout << "\nThe food stock list is empty.\n";
        return;
    }
    cout << "\n[";
    while (p != nullptr)
    {
        cout << " " << p->batchID << " ";
        p = p->next;
    }
    cout << "]\n";
}

// compare two dates: -1 earlier, 1 later, 0 equal
int comparedates(linkedlistdata date1, linkedlistdata date2)
{
    if (date1.year < date2.year) return -1;
    if (date1.year > date2.year) return 1;
    if (date1.month < date2.month) return -1;
    if (date1.month > date2.month) return 1;
    if (date1.day < date2.day) return -1;
    if (date1.day > date2.day) return 1;
    return 0;
}

// read an integer safely
int getInteger(string message)
{
    string input;
    int number;
    char extra;
    while (true)
    {
        cout << message;
        getline(cin >> ws, input);
        stringstream ss(input);
        if (ss >> number && !(ss >> extra)) return number;
        cout << "Invalid input! Please enter an integer.\n";
    }
}

// read a whole line of text (names can contain spaces)
string getString(string message)
{
    string input;
    while (true)
    {
        cout << message;
        getline(cin >> ws, input);
        if (!input.empty()) return input;
        cout << "Input cannot be empty.\n";
    }
}

// donate a batch: the ID is generated automatically, the list stays sorted by expiry date
int insertBatchSorted()
{
    node *newnode = new node;
    newnode->batchID = nextBatchID++;
    newnode->foodName = getString("Enter food name: ");

    int quantity;
    while (true)
    {
        quantity = getInteger("Enter quantity: ");
        if (quantity > 0) break;
        cout << "Quantity must be positive.\n";
    }
    newnode->quantity = quantity;

    int month;
    while (true)
    {
        month = getInteger("Enter expiration month (1-12): ");
        if (month >= 1 && month <= 12) break;
        cout << "Invalid month!\n";
    }
    newnode->expirydate.month = month;

    int maxdays;
    if (month == 2) maxdays = 29;
    else if (month == 4 || month == 6 || month == 9 || month == 11) maxdays = 30;
    else maxdays = 31;

    int day;
    while (true)
    {
        day = getInteger("Enter expiration day: ");
        if (day >= 1 && day <= maxdays) break;
        cout << "Invalid day! Enter a day between 1 and " << maxdays << ".\n";
    }
    newnode->expirydate.day = day;

    int year;
    while (true)
    {
        year = getInteger("Enter expiration year (2026 or later): ");
        if (year >= 2026) break;
        cout << "Invalid year!\n";
    }
    newnode->expirydate.year = year;

    newnode->taken = false;
    newnode->takerName = "";
    newnode->familySize = 0;
    newnode->next = nullptr;

    int id = newnode->batchID;

    if (head == nullptr || comparedates(newnode->expirydate, head->expirydate) < 0)
    {
        newnode->next = head;
        head = newnode;
        return id;
    }
    node *p = head;
    while (p->next != nullptr && comparedates(newnode->expirydate, p->next->expirydate) >= 0)
        p = p->next;
    newnode->next = p->next;
    p->next = newnode;
    return id;
}

// find a batch by ID (nullptr if not found)
node* findBatch(int id)
{
    node *p = head;
    while (p != nullptr)
    {
        if (p->batchID == id) return p;
        p = p->next;
    }
    return nullptr;
}

// first batch that is not taken yet = the one closest to expiry (nullptr if none)
node* firstAvailableBatch()
{
    node *p = head;
    while (p != nullptr)
    {
        if (!p->taken) return p;
        p = p->next;
    }
    return nullptr;
}

void printBatch(node *p)
{
    cout << "\n--- Batch " << p->batchID << " ---\n";
    cout << "Food: " << p->foodName << endl;
    cout << "Expiry: " << p->expirydate.day << "/" << p->expirydate.month << "/" << p->expirydate.year << endl;

    if  (p->taken)
    {
        int given = p->familySize;      //stores familySize inside given
        int remaining = p->quantity;      //stores remining of quantity inside remaining
        int beforeDistribution = remaining + given;      //stores both remaining + given inside

        cout << "Status: TAKEN\n";
        cout << "Taken by: " << p->takerName << endl;
        cout << "Family members: " << p->familySize << endl;
        cout << "Distributed quantity: " << given << endl;      // prints given batch
        cout << "Remaining quantity: " << remaining << endl;       //prints remaining batch
        cout << "Quantity before distribution: " << beforeDistribution << endl;  //prints the quantity of batch before it was given
    }
    else
    {
        cout << "Status: Available\n";
        cout << "Quantity: " << p->quantity << endl;
    }
}

/*
// show all details of one batch
void printBatch(node *p)
{
    cout << "\n--- Batch " << p->batchID << " ---\n";
    cout << "Food: " << p->foodName << endl;
    cout << "Quantity: " << p->quantity << endl;
    cout << "Expiry: " << p->expirydate.day << "/" << p->expirydate.month << "/" << p->expirydate.year << endl;
    if (p->taken)
    {
        cout << "Status: TAKEN\n";
        cout << "Taken by: " << p->takerName << endl;
        cout << "Family members: " << p->familySize << endl;
    }
    else cout << "Status: Available\n";
}
*/

// show every batch
void printAllBatches()
{
    if (head == nullptr)
    {
        cout << "\nThe food stock list is empty.\n";
        return;
    }
    for (node *p = head; p != nullptr; p = p->next) printBatch(p);
}

// delete a batch from the list (false if not found)
bool deleteBatch(int id)
{
    node *p = head, *prev = nullptr;
    while (p != nullptr && p->batchID != id)
    {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) return false;
    if (prev == nullptr) head = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

#endif //COMMUNITY_FOOD_BANK_LINKEDLIST_H
