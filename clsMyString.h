#pragma once
#include<iostream>
#include <stack>
using namespace std;


class clsMyString
{

private :

	string value;
	stack<string> sUndo;
	stack<string> sRudo;


public :

	clsMyString() {
		value = "";
		sUndo.push(value);
	}

	void SetValue(string value) {
		this->value = value;
		sUndo.push(value);
	}

	string GetValue() {

		return this->value;

	}

	void Undo() {

	
		if (!sUndo.empty()) {
			sRudo.push(sUndo.top());
			this->value = sUndo.top();
			sUndo.pop();
		}
	}

	void Redo() {

		if (!sRudo.empty()) {
			sUndo.push(sRudo.top());
			this->value = sRudo.top();
			sRudo.pop();
		}
	}


};

