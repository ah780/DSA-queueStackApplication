#pragma once
#include<iostream>
#include "clsDbleLinkedList.h"
using namespace std;

template<typename T> class clsMyQueue 
{

protected:

	clsDbleLinkedList<T> MyLinkedList;

public :

	void push(T value) {
		MyLinkedList.InsertLast(value);
	}

	void pop() {
		MyLinkedList.DeleteFirst();
	}

	T Front() {
		return MyLinkedList.GetItemByIndex(0);
	}

	T back() {
		return MyLinkedList.GetItemByIndex(MyLinkedList.Size() - 1);
	}

	int Size() {
		return MyLinkedList.Size();
	}

	bool IsEmpty() {
		return MyLinkedList.IsEmpty();
	}

	T GetItem(short index) {

		return MyLinkedList.GetItemByIndex(index);
	}

	void Reverse() {
		MyLinkedList.Reverse();
	}

	void UpdateItem(short index, T value) {

		MyLinkedList.UpdateItemByIndex(value, index);

	}

	void InsertAfter(short index, T value) {
		MyLinkedList.InsertAfter(index, value);
	}

	void InsertAtFront(T value) {
		MyLinkedList.InsertFirst(value);
	}

	void InsertAtBack(T value) {

		MyLinkedList.InsertLast(value);

	}

	void Clear() {
		MyLinkedList.Clear();
	}

	void Print() {
		MyLinkedList.Print();
	}


};

