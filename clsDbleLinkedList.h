#pragma once
#include<iostream>
using namespace std;

template<typename T> class clsDbleLinkedList
{

public :

	class Node {

		Node* next;
		Node* prev;
		T data;

	public:

		Node(T data) {

			this->data = data;
			this->next = nullptr;
			this->prev = nullptr;
		}

		T GetData() {
			return this->data;
		}

		void SetDate(T Date) {
			this->data = Date;
		}

		void SetNext(Node* Next) {

			this->next = Next;
		}

		Node* GetNext() {
			return this->next;
		}

		void SetPrev(Node* prev) {
			this->prev = prev;
		}

		Node* GetPrev() {
			return this->prev;
		}
	};

private:

	int size = 0;
	Node* head;
	Node* tail;

public:

	
	clsDbleLinkedList() {
		size = 0;
		head = tail = nullptr;
	}

	 void InsertFirst(T value) {

		Node* newNode = new Node(value);

		if (size == 0) {
			head = tail = newNode;
			size++;
			return;
		}

		newNode->SetNext(head);
		head->SetPrev(newNode);
		newNode->SetPrev(nullptr);
		head = newNode;
		size++;
	 }

	 void InsertLast(T value) {

		Node* newNode = new Node(value);

		if (size == 0) {
			head = tail = newNode;
			size++;
			return;
		}

		tail->SetNext(newNode);
		newNode->SetNext(nullptr);
		newNode->SetPrev(tail);
		tail = newNode;
		size++;
	 }

	 Node* Find(T value) {

		Node* temp = head;

		while (temp != nullptr) {

			if (temp->GetData() == value)
				return temp;
			temp = temp->GetNext();
		}
		return nullptr;
	 }

	 void InsertAfter(Node* n, T value) {
		 Node* newNode = new Node(value);
		 Node* temp = head;
		 while (temp != nullptr && temp != n) {
			 temp = temp->GetNext();
		 }
		 if (temp != nullptr) {
			 newNode->SetNext(temp->GetNext());
			 newNode->SetPrev(temp);
			 if (temp->GetNext() != nullptr)
				 temp->GetNext()->SetPrev(newNode);  
			 else
				 tail = newNode;                    
			 temp->SetNext(newNode);
			 size++;
		 }
	 }

	 void InserAt(T value, short index) {

		if (index <0 || index > size) {
			return;
		}

		if (index == 0)
		{
			InsertFirst(value);
			return;
		}

		if (index == size) {
			InsertLast(value);
			return;
		}

		Node* newNode = new Node(value);

		Node* P = head;

		for (short i = 0; i < index - 1; i++)
		{
			P = P->GetNext();
		}

		Node* current = P->GetNext();

		P->SetNext(newNode);
		newNode->SetPrev(P);
		newNode->SetNext(current);
		current->SetPrev(newNode);
		size++;
	 }

	 void Print() {

		Node* temp = head;
		cout << "[ ";
		if (size == 0) {
			cout << "]\n";
			return;
		}
		while (temp != nullptr)
		{
			cout << temp->GetData();
			if (temp->GetNext() != nullptr)
				cout << " ,";
			temp = temp->GetNext();
		}
		cout << "]\n";
		delete temp;
	 }

	 short GetIndex(T value) {

		short index = 0;

		Node* temp = head;

		while (temp != nullptr) {

			if (temp->GetData() == value) {
				return index;
			}

			temp = temp->GetNext();
			index++;
		}

		return -1;
	 }

	 void DeleteFirst() {

		if (size == 0)
			return;
		if (size == 1)
		{
			Node* temp = head;
			head = tail = nullptr;
			delete temp;
			size--;
			return;
		}

		Node* temp = head;

		head = head->GetNext();
		head->SetPrev(nullptr);
		delete temp;
		size--;
	 }

	 void DeleteLast() {

		if (size == 0)
			return;
		if (size == 1)
		{
			Node* temp = tail;
			head = tail = nullptr;
			delete temp;
			size--;
			return;
		}

		Node* temp = tail;

		tail = tail->GetPrev();
		tail->SetNext(nullptr);
		delete temp;
		size--;

	 }

	 void DeleteByIndex(short index) {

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

		Node* temp = head;

		for (short i = 0; i < index; i++) {
			temp = temp->GetNext();
		}

		Node* prevNode = temp->GetPrev();
		prevNode->SetNext(temp->GetNext());
		temp->GetNext()->SetPrev(prevNode);
		delete temp;
		size--;
	 }

	 void DeleteByValue(T value) {

		short index = GetIndex(value);
		DeleteByIndex(index);
	 }

	 void DeleteNode(Node* n) {

		 if (n == nullptr || head == nullptr)
		 {
			 return;
		 }
		 
		 if (head == n) {
			 head = head->GetNext();
		 }

		 if (n->GetNext() != nullptr) {
			 n->GetNext()->SetPrev(n->GetPrev());
		 }

		 if (n->GetPrev() != nullptr) {
			 n->GetPrev()->SetNext(n->GetNext());
		 }
		 delete n;
		 size--;
	 }

	 bool IsEmpty() {
		 return size == 0;
	 }

	 void Clear() {
		
		 while (size > 0) {
			 DeleteFirst();
		 }
		
	 }

	 void Reverse() {


		 if (size == 0 || size ==1) {
			 return;
		 }

		 Node* curr = head;

		
		 while (curr!= nullptr) {

			 Node* temp = curr->GetNext();
			 curr->SetNext(curr->GetPrev());
			 curr->SetPrev(temp);
			 curr = temp;
		 }
		 
		 Node* temp = head;
		 head = tail;
		 tail = temp;

	 }

	 Node* GetNodeByIndex(short index) {

		 if (index < 0 || index >= size)
		 {
			 return nullptr;
		 }

		 Node* temp = head;
		 for (short i = 0; i < index; i++) {
			 temp = temp->GetNext();
		 }

		 return temp;
	 }

	 T GetItemByIndex(short index) {
		 Node* n = GetNodeByIndex(index);
		if (n == nullptr)
			return NULL;
		return n->GetData();
	 }

	 bool UpdateItemByIndex(T value, short index) {

		 Node* item = GetNodeByIndex(index);

		 if (item != nullptr) {
			 item->SetDate(value);
			 return true;
		 }
		 else {
			 return false;
		 }
	 }

	 void InsertAfter(short index , T value) {

		 if (index <0 || index >= size)
			 return;

		 Node* item = GetNodeByIndex(index);

		 Node* newNode = new Node(value);

		 newNode->SetPrev(item);

		 if (item->GetNext() == nullptr) {
			 tail = newNode;
			 newNode->SetNext(nullptr);
		 }

		 else {
			 newNode->SetNext(item->GetNext());
			 item->GetNext()->SetPrev(newNode);
		 }

		 item->SetNext(newNode);
		 size++;
	 }

	 int Size() {
		 return size;
	 }

};

