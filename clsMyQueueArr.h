#pragma once
#include<iostream>
#include "clsMyDaynamicArr.h"
using namespace std;


template<typename T> class clsMyQueueArr
{

protected:

	clsMyDaynamicArr<T> Darr;


public :

	void Push(T value)
	{
		Darr.InsertAtEnd(value);
	}

	void pop() {

		Darr.DeleteFirstItem();
	}


	void Print() {
		Darr.PrintList();
	}

	int size() {
		return Darr.Size();
	}

	bool IsEmpty() {
		return Darr.IsEmpty();
	}

	T Front() {
		return Darr.GetItem(0);
	}

	T back() {
		return Darr.GetItem(Darr.Size() - 1);
	}

	T GetItem(short index) {

		return Darr.GetItem(index);
	}

	void Reverse() {
		Darr.Reverse();
	}

	void UpdateItem(short index, T value) {

		Darr.SetItem(index, value);

	}

	void InsertAfter(short index, T value) {
		Darr.InsertAfter(index, value);
	}

	void InsertAtFront(T value) {
		Darr.InsertAtBeginning(value);
	}

	void InsertAtBack(T value) {

		Darr.InsertAtEnd(value);

	}

	void Clear() {
		Darr.Clear();
	}



};

