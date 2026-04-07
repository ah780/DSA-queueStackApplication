#pragma once
#include<iostream>
using namespace std;


template <typename T> class MyLinkedList
{

private:

   class Node {

	private:

		T date;
		Node* next;

	public:

		Node(T date) {

			this->date = date;
			this->next = NULL;
		}

		T GetDate() {
			return this->date;
		}

		void SetDate(T Date) {
			this->date = Date;
		}

		void SetNext(Node* Next) {

			this->next = Next;
		}

		Node* GetNext() {
			return this->next;
		}

	};

  
   Node* head;
   Node* tail;
   int size = 0;

public :

	MyLinkedList() {
		size = 0;
		head = tail = nullptr;
	}

	short Size()
	{
		return size;
	}

	void AddFirst(T value) {

		Node* newNode = new Node(value);

		if (head == nullptr)
		{
			head = tail = newNode;
		}

		else {

			newNode->SetNext(head);
			head = newNode;
		}
		size++;
	}

	void AddLast(T value) {

		Node* newNode = new Node(value);

		if (head == nullptr)
		{
			head = tail = newNode;
			size++;
			return;
		}

		tail->SetNext(newNode);
		tail = newNode;
		size++;
	}
	
	bool Find(T value) {

		Node *temp = head;

		while (temp != nullptr)
		{
			if (temp->GetDate() == value)
			{
				return true;
			}
			temp = temp->GetNext();
		}
		return false;
	}

	void InsertAt(T value, short index)
	{


		if (index<0 || index>size)
		{
			return;
		}
  
		if (index == 0) {
			AddFirst(value);
			return;
		}
		
		if (index == size)
		{
			AddLast(value);
			return;
		}

		Node* temp = head;

		for (short i = 0; i < index - 1; i++)
		{
			temp = temp->GetNext();
		}

		Node* newNode = new Node(value);

		newNode->SetNext(temp->GetNext());
		temp->SetNext(newNode);
		size++;
	}

	void print() {

		cout << "[ ";

		if (size == 0)
		{
			cout << "] " << endl;
			return;
		}

		Node* temp = head;

		while (temp != nullptr)
		{
			cout << temp->GetDate();
			if (temp->GetNext() != nullptr)
				cout << ", ";
			temp = temp->GetNext();
		}

		cout << "]" << endl;
	}

	short IndexOf(T value)
	{

		short index = 0;

		Node* temp = head;

		while (temp != nullptr)
		{
			if (temp->GetDate() == value)
				return index;
			temp = temp->GetNext();	
			index++;
		}
		return -1;
	}

	void DeleteFirst() {

		if (size == 0) {
			return;
		}

		if (size == 1) {
			delete head;
			head = tail = nullptr;
			size--;
			return;
		}

		Node* temp = head;
		head = head->GetNext();
		delete temp;
		size--;
	}

	void DeleteLast()
	{
		if (size == 0)
			return;
		if (size == 1)
		{
			delete head;
			head = tail = nullptr;
			size--;
			return;
		}

		Node* temp = head;

		while (temp->GetNext()->GetNext() != nullptr)
		{
			temp = temp->GetNext();
		}
		Node* lastNode = temp->GetNext();
		temp->SetNext(nullptr);
		delete lastNode;
		size--;
	}

	void DeleteByIndex(short index)
	{

		if (index < 0 || index >= size)
			return;
		if (index == 0) {
			DeleteFirst();
			return;
		}

		if (index == size - 1) {
			DeleteLast();
			return;
		}

		Node* prev = head;
		for (short i = 0; i < index - 1; i++)
		{
			prev = prev->GetNext();
		}

		Node* temp = prev->GetNext();
		prev->SetNext(temp->GetNext());
		delete temp;
		size--;
	}

	void DeleteByValue(T value)
	{
		short index = IndexOf(value);
		DeleteByIndex(index);
	}

};

