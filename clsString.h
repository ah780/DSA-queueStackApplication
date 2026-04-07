#pragma once

#include<iostream>
#include<string>
#include<vector>
using namespace std;


class clsString
{

private:
	
	string _value;

public :

	clsString() {

	}

	clsString(string value) {
		_value = value;
	}

	string getValue() {
		return _value;
	}
	void setValue(string value) {
		_value = value;
	}

	_declspec(property(get = getValue, put = setValue)) string value;


	static int length(string str) {
		return str.length();
	}

	int length() {
		return _value.length();
	}

	static void printFirstLaterForEachWord(string str) {

		bool isFirst = true;

		for (int i = 0; i < str.length(); i++) {

			if (str.at(i) != ' ' && isFirst) {
				cout << str.at(i) << endl;
			}
			isFirst = (str.at(i) == ' ' ? true : false);
		}
	}

	void  printFirstLaterForEachWord() {
		printFirstLaterForEachWord(_value);
	}

	static string upperCaseForFirstLaterForEachWord(string str) {

		bool isFirst = true;

		for (int i = 0; i < str.length(); i++) {

			if (str.at(i) != ' ' && isFirst) {
				str[i] = toupper(str[i]);
			}
			isFirst = (str.at(i) == ' ' ? true : false);
		}
		return str;
	}

	void upperCaseForFirstLaterForEachWord() {

		_value = upperCaseForFirstLaterForEachWord(_value);
	}

	static string LwerCaseForFirstLaterForEachWord(string str) {

		bool isFirst = true;

		for (int i = 0; i < str.length(); i++) {

			if (str.at(i) != ' ' && isFirst) {
				str[i] = tolower(str[i]);
			}
			isFirst = (str.at(i) == ' ' ? true : false);
		}
		return str;
	}

	void LwerCaseForFirstLaterForEachWord() {
		_value = LwerCaseForFirstLaterForEachWord(_value);
	}

	static string upperCaseAllLaters(string str) {

		for (int i = 0; i < str.length(); i++) {

			if (str[i] != ' ') {
				str[i] = toupper(str[i]);
			}
		}
		return str;
	}

	void upperCaseAllLaters() {
		_value = upperCaseAllLaters(_value);
	}

	static string toLowerCaseAllLeters(string str) {

		for (int i = 0; i < str.length(); i++) {

			if (str[i] != ' ') {
				str[i] = tolower(str[i]);
			}

		}
		return str;
	}

	string toLowerCaseAllLeters() {
		_value = toLowerCaseAllLeters(_value);
	}

	static char invertCharCase(char ch) {
		return (isupper(ch) ? tolower(ch) : toupper(ch));
	}

	static string invertAllCharacter(string str) {

		for (int i = 0; i < str.length(); i++) {
			str[i] = invertCharCase(str[i]);
		}
		return str;
	}

	void invertAllCharacter() {
		_value = invertAllCharacter(_value);
	}

	static short countSmallLaters(string str) {

		short small = 0;

		for (char ch : str) {
			if (islower(ch))
				small++;
		}

		return small;
	}

	short countSmallLaters() {
		return  countSmallLaters(_value);
	}

	static short countCapitalLaters(string str) {

		short capital = 0;
		for (char ch : str) {

			if (isupper(ch))
				capital++;
		}
		return capital;
	}

	short countCapitalLaters() {
		return countCapitalLaters(_value);
	}

	enum enWhattToCount {

		smallLaters = 0, capitalLaters = 1, countAll = 2

	};

	static short whatToCount(string str, enWhattToCount whatToCount = enWhattToCount::countAll) {


		if (whatToCount == enWhattToCount::countAll)
			return str.length();


		short counter = 0;

		for (int i = 0; i < str.length(); i++) {

			if (whatToCount == enWhattToCount::capitalLaters && isupper(str[i]))
				counter++;
			if (whatToCount == enWhattToCount::smallLaters && islower(str[i]))
				counter++;

		}

		return counter;
	}

	static short countCharInString(string str, char ch, bool matchCase = true) {

		short counter = 0;

		for (char c : str) {

			if (matchCase) {
				if (c == ch)
					counter++;
			}
			else {
				if (tolower(c) == tolower(ch)) {
					counter++;
				}
			}
		}
		return counter;
	}

	short countCharInString(char ch, bool matchCase = true) {
		return  countCharInString(_value,ch, matchCase);
	}

	static bool isVowel(char ch) {

		char c = tolower(ch);

		return ((c == 'i') || (c == 'e') || (c == 'o') || (c == 'u') || (c == 'a'));
	}

	static short countVowels(string str) {

		short counter = 0;
		for (char c : str) {
			if (isVowel(c))
				counter++;
		}
		return counter;
	}

	short countVowels() {
		return countVowels(_value);
	}

	static void printVowels(string str) {

		cout << "vowels are : ";
		for (char c : str) {
			if (isVowel(c))
				cout << c << "  ";
		}
		cout << endl;
	}

	void printVowels() {
		printVowels(_value);
	}

	static void printEachWordInString(string str) {


		string delm = " ";
		short pos = 0;
		string word = "";

		while ((pos = str.find(delm)) != str.npos) {

			word = str.substr(0, pos);

			if (word != "") {
				cout << word << endl;
			}

			str.erase(0, pos + delm.length());
		}

		if (str != "")
			cout << str << endl;
	}

	void printEachWordInString() {
		printEachWordInString();
	}

	static vector<string> splitString(string str, string delm) {


		vector<string> v;
		short index = 0;
		string word = "";

		while ((index = str.find(delm)) != str.npos) {


			word = str.substr(0, index);		
			v.push_back(word);
			str.erase(0, index + delm.length());

		}

		if (str != "") {
			v.push_back(str);
		}

		return v;
	}

	vector<string> splitString(string delm) {

		return splitString(_value, delm);
	}

	static string join(vector<string> v, string delm) {

		string str = "";

		for (string& s : v) {
			str += s + delm;
		}
		return str.substr(0, str.length() - delm.length());
	}

	static string join(string arr[], short length, string delm) {


		string str = "";

		for (short i = 0; i < length; i++) {
			str += arr[i] + delm;
		}
		return str.substr(0, str.length() + delm.length());
	}

	static string reverseWord(string str) {

		string reverse = "";

		vector<string> v = splitString(str, " ");

		vector<string>::iterator iter = v.end();

		while (iter != v.begin()) {
			iter--;
			reverse += *iter + " ";
		}

		return reverse.substr(0, reverse.length() - 1);
	}

	void reverseWord() {

		_value = reverseWord(_value);
	}

	static string replace(string str, string originString, string newString) {

		short pos = str.find(originString);


		while (pos != str.npos) {
			str.replace(pos, newString.length(), newString);
			pos = str.find(originString);
		}
		return str;
	}

	string replace( string originString, string newString) {
		_value = replace(_value, originString, newString);
	}

	static string replaceUsingSplit(string str, string originString, string newString, bool matchCase = true) {

		vector<string> v = splitString(str, " ");

		for (string& s : v) {

			if (matchCase) {

				if (originString == s) {
					s = newString;
				}

			}
			else {

				if (toLowerCaseAllLeters(originString) == toLowerCaseAllLeters(s)) {
					s = newString;
				}


			}

		}
		return join(v, " ");
	}

	string replaceUsingSplit(string originString, string newString, bool matchCase = true) {

		_value = replaceUsingSplit(originString, newString, matchCase);

	}

	static string removePunctuations(string str) {

		string s = "";

		for (short i = 0; i < str.length(); i++) {

			if (!ispunct(str[i])) {
				s += str[i];
			}

		}
		return s;
	}

	string removePunctuations() {
		_value = removePunctuations(_value);
	}

	static string trimLeft(string str) {

		short index = 0;

		while (str.at(index) == ' ') {
			index++;
		}
		return str.substr(index, str.length() - index);
	}

	void trimLeft() {
		_value = trimLeft(_value);
	}

	static string trimRight(string str) {

		short index = str.length()-1;

		while (index>=0 && str.at(index) == ' ') {
			index--;
		}
		return str.substr(0, index+1);
	}

	void trimRight() {
		_value = trimRight(_value);
	}

	static string trim(string str) {
		string s = str;
		str = trimLeft(str);
		str = trimRight(str);
		return str;
	}

	 void trim() {
		 _value = trim(_value);
	 }


};

