#include<iostream>
#include <stack>
#include <queue>
#include "MyLinkedList.h"
#include "clsDbleLinkedList.h"
#include "clsMyStack.h"
#include "clsMyDaynamicArr.h"
#include "clsMyQueueArr.h"
#include "clsMyStackArr.h"
#include "clsQueueLine.h"

using namespace std;



int main() {

	clsQueueLine q("A0", 5);

	clsQueueLine v("v0", 5);

	q.IssueTickets();
	q.IssueTickets();
	q.IssueTickets();

	v.IssueTickets();
	v.IssueTickets();
	v.IssueTickets();

	

	q.PrintAllTickets();

	v.PrintAllTickets();

	return 0;
}