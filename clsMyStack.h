#pragma once
#include<iostream>
#include "clsMyQueue.h"


template<typename T> class clsMyStack : public  clsMyQueue<T>
{

public :

	void push(T value) {
		
		clsMyQueue<T>::MyLinkedList.InsertFirst(value);

	}

	T Top() {
		return clsMyQueue<T>::Front();
	}

	T Botom() {
		return clsMyQueue<T>::back();
	}

};

