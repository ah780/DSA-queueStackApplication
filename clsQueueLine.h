#pragma once
#include<iostream>
#include <queue>
#include <stack>
#include "clsDate.h"

using namespace std;

class clsQueueLine
{

private :

	struct stQueueInfo {

		string prefix ="";
		int totalTickets=0;
		int servedClients=0;
		int watingClients=0;
	};

	struct stCardInfo {

		string prefix="";
		string date;
		int watingClients=0;
		int ServedTime=0;
	};

	queue<stCardInfo> qLine;
	stQueueInfo QueueInfo;
	
	int TimeToServe;

	void PrintClientTicket(stCardInfo card) {

		cout << "\t\t\t\t__________________\n\n";
		cout << "\t\t\t\t\t " << card.prefix <<"\n\n";
		cout << "\t\t\t\t" << card.date << "\n";
		cout << "\t\t\t\tWating Client = " << card.watingClients <<"\n";
		cout << "\t\t\t\tServed time In \n";
		cout << "\t\t\t\t\t" << card.ServedTime<<" Min " << "\n";
		cout << "\t\t\t\t__________________\n\n";

	}

	void UpdateLine() {

		queue<stCardInfo> tempQ;

		while (!qLine.empty()) {

			qLine.front().ServedTime = qLine.front().ServedTime - TimeToServe;
			qLine.front().watingClients--;
			tempQ.push(qLine.front());
			qLine.pop();
		}

		while (!tempQ.empty()) {
			qLine.push(tempQ.front());
			tempQ.pop();
		}
	}


public :

	clsQueueLine(string prefix, int timeOfServe)
	{
		QueueInfo.prefix = prefix;
		this->TimeToServe = timeOfServe;
	}

	void IssueTickets() {
		
		stCardInfo client;
		client.prefix = QueueInfo.prefix + to_string(qLine.size()+1);
		client.watingClients = qLine.size();
		client.date = clsDate::GetSystemDateTimeString();
		client.ServedTime = qLine.size() * TimeToServe;
		QueueInfo.totalTickets++;
		QueueInfo.watingClients++;
		qLine.push(client);
	}

	void PrintInfo() {

		cout << "\t\t\t\t_______________________\n\n";
		cout << "\t\t\t\t\tQueue Info\n\n";
		cout << "\t\t\t\t_______________________\n\n";
		cout << "\t\t\t\tPrefix = " << QueueInfo.prefix << endl;
		cout << "\t\t\t\tTotal Tickets = " <<QueueInfo.totalTickets<< endl;
		cout << "\t\t\t\tServed Client = " << QueueInfo.servedClients << endl;
		cout << "\t\t\t\tWating Client = " << QueueInfo.watingClients << endl;
		cout << "\t\t\t\t_______________________\n\n";
	}

	void PritnTicketsLineRTL() {

		queue<stCardInfo> tempQ;

		while (!qLine.empty()) {

			cout << qLine.front().prefix << " <-- ";
			tempQ.push(qLine.front());
			qLine.pop();
		}
		cout << endl;
		
		while (!tempQ.empty()) {
			qLine.push(tempQ.front());
			tempQ.pop();
		}
	}

	void PrintAllTickets() {

		queue<stCardInfo> tempQ;

		while (!qLine.empty()) {

			PrintClientTicket(qLine.front());
			cout << "\t\t\t\t__________________\n\n";
			tempQ.push(qLine.front());
			qLine.pop();
		}

		while (!tempQ.empty()) {
			qLine.push(tempQ.front());
			tempQ.pop();
		}

	}


	void ServedNextClient() {

		if (qLine.empty())
			return;

		QueueInfo.servedClients++;
		QueueInfo.watingClients--;
		qLine.pop();
		UpdateLine();
	}

};

