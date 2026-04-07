#pragma once
#include<iostream>
#include "clsMyQueueArr.h"
using namespace std;


template<typename T> class clsMyStackArr :public  clsMyQueueArr<T> 
{

public:

	void push(T value) {

		clsMyQueueArr<T>::Darr.InsertAtBeginning(value);

	}

	T Top() {
		return clsMyQueueArr<T>::Front();
	}

	T Botom() {
		return clsMyQueueArr<T>::back();
	}

};

