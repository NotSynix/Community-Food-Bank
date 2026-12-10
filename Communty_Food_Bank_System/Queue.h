/*

//////////////////////////////////////////////////بِسْمِ اللهِ الرَّحْمنِ الرَّحِيم//////////////////////////////////////////////////
///////////////////////////////////////{وَأَنْ لَيْسَ لِلإِنسَانِ إِلَّا مَا سَعَى ۝ وَأَنَّ سَعْيَهُ سَوْفَ يُرَى}///////////////////////////////////////

*/

#ifndef COMMUNITY_FOOD_BANK_QUEUE_H
#define COMMUNITY_FOOD_BANK_QUEUE_H
#include <iostream>
#include <string>
using namespace std;


int qData[100],n =100,front=-1,rear=-1;

//enqueue func

void enqueue() {
	int value;

	if (rear == n - 1) {cout << "queue overflow\n";}
	else {
		cout << "insert an element\n";
		cin >> value;

		if (front == -1) front = 0;

		rear++;
		qData[rear] = value;

		cout << "element inserted successfully\n";
	}
}

//dequeue func

void dequeue() {
	if (front==-1||front > rear){ cout << "queue underflow\n"; }
	else{
	cout<<"element removed from queue is : "<<qData[front]<<endl;
	front++;
	if (front > rear) {
		front = rear = -1;
	}
	}
}

//isempty func

bool isempty() {
	if (front == -1 || front > rear) return true;
	else return false;
}

//isfull func

bool isfull() {
	if (rear == n-1 ) return true;
	else return false;
}

//peek func

int queuePeek() {
	if (front == -1 || front > rear) {
	cout <<"queue is empty\n";
	return -1;
	}
	else return qData[front];
}

//getRear func

int getrear(){
	if (rear ==  - 1) {
	cout<<"queue is empty\n";
	return -1;
	}
	else return qData[rear];
}

//size func

int queueSize() {
	if (isempty()) return 0;
	return (rear - front + 1);
}

//display func

void display() {
	if(isempty()){
	    cout<<"queue is empty\n";
	    return;
	}
	else {
		cout <<"Queue elements : ";
		for (int i = front; i <= rear; i++) {
		    cout<<qData[i]<<" ";
		}
		cout<<endl;
	}
}

// enqueue a value given by the program (no keyboard input)
bool qEnqueue(int value) {
	if (rear == n - 1) return false;       // queue is full
	if (front == -1) front = 0;
	rear++;
	qData[rear] = value;
	return true;
}

// dequeue and return the front value (-1 if the queue is empty)
int qDequeue() {
	if (front == -1 || front > rear) return -1;
	int value = qData[front];
	front++;
	if (front > rear) front = rear = -1;   // empty again: start from the beginning
	return value;
}


#endif //COMMUNITY_FOOD_BANK_QUEUE_H
