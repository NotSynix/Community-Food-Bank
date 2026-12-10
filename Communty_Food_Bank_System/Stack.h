/*

//////////////////////////////////////////////////بِسْمِ اللهِ الرَّحْمنِ الرَّحِيم//////////////////////////////////////////////////
///////////////////////////////////////{وَأَنْ لَيْسَ لِلإِنسَانِ إِلَّا مَا سَعَى ۝ وَأَنَّ سَعْيَهُ سَوْفَ يُرَى}///////////////////////////////////////

*/

#ifndef COMMUNITY_FOOD_BANK_STACK_H
#define COMMUNITY_FOOD_BANK_STACK_H
#include <iostream>
#include <string>
using namespace std;


const int MAX_SIZE = 100;
struct Distribution {
    int householdID;
    string householdName;
    string foodName;
    int quantity;
    int given;
};
Distribution stackArr[MAX_SIZE];
int top = -1;
bool isEmpty() {
    return top == -1;
}
bool isFull() {
    return top == MAX_SIZE - 1;
}
int stackSize() {
    return top + 1;
}
void push(Distribution d) {
    if (isFull()) {
        cout << "Stack is Full!\n";
        return;
    }
    top++;
    stackArr[top] = d;
    cout << "Distribution added successfully!\n";
}
void pop() {
    if (isEmpty()) {
        cout << "Stack is Empty!\n";
        return;
    }
    cout << "Removed distribution:\n";
    cout << "Household ID: " << stackArr[top].householdID << endl;
    cout << "Household Name: " << stackArr[top].householdName << endl;
    cout << "Food: " << stackArr[top].foodName << endl;
    cout << "Quantity: " << stackArr[top].given << endl;
    top--;
}
void stackPeek() {
    if (isEmpty()) {
        cout << "Stack is Empty!\n";
        return;
    }
    cout << "Last Distribution:\n";
    cout << "Household ID: " << stackArr[top].householdID << endl;
    cout << "Household Name: " << stackArr[top].householdName << endl;
    cout << "Food: " << stackArr[top].foodName << endl;
    cout << "Quantity: " << stackArr[top].given << endl;
}

#endif //COMMUNITY_FOOD_BANK_STACK_H
