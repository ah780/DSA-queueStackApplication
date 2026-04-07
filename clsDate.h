#pragma once  
#pragma warning  (disable : 4996)

#include<iostream>
#include<string>
#include<ctime>
#include<iomanip>
#include "clsString.h"

using namespace std;

class clsDate
{

private:

	short _day;
	short _mounth;
	short _year;


public:

	clsDate() {

		time_t t = time(0);
		tm* now = localtime(&t);
		_day = now->tm_mday;
		_mounth = now->tm_mon + 1;
		_year = now->tm_year + 1900;
	}

	clsDate(string date) {

		vector<string> v;
		v = clsString::splitString(date, "/");

		_day = stoi(v[0]);
		_mounth = stoi(v[1]);
		_year = stoi(v[2]);
	}

	clsDate(short day, short mounth, short year) {
		_day = day;
		_mounth = mounth;
		_year = year;
	}

	clsDate(int dayFromBeginOfTheYear, short year) {

		clsDate date = convertNumToDate(dayFromBeginOfTheYear, year);

		_year = date._year;
		_mounth = date._mounth;
		_day = date._day;
	}

	short getDay() {
		return _day;
	}

	void setDay(short day) {
		_day = day;
	}

	__declspec(property(get = getDay, put = setDay)) short day;

	short getMounth() {
		return _mounth;
	}

	void setMounth(short mounth) {
		_mounth = mounth;
	}

	__declspec(property(get = getMounth, put = setMounth)) short mounth;

	short getYear() {
		return _year;
	}

	void setYear(short year) {
		_year = year;
	}

	__declspec(property(get = getYear, put = setYear)) short year;



	void print() {
		cout << DateToString() << endl;
	}

	static clsDate getSystemDate() {

		clsDate date;

		time_t t = time(0);
		tm* now = localtime(&t);
		date._day = now->tm_mday;
		date._mounth = now->tm_mon + 1;
		date._year = now->tm_year + 1900;

		return date;
	}

	static bool cheakLeapYear(short year) {

		return  (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

	}

	bool cheakLeapYear() {
		return cheakLeapYear(_year);
	}

	static short numberOfDaysInYear(short year) {
		return cheakLeapYear(year) ? 366 : 365;
	}

	short numberOfDaysInYear() {
		return numberOfDaysInYear(_year);
	}

	static short numberOfHoueresInYear(short year) {

		return numberOfDaysInYear(year) * 24;
	}

	short numberOfHoueresInYear() {
		return numberOfHoueresInYear(_year);
	}

	int numberOfMinInYear(short year) {
		return numberOfHoueresInYear(year) * 60;
	}

	int numberOfMinInYear() {
		return numberOfMinInYear(_year);
	}

	int numberOfSecoundInYear(short year) {
		return numberOfMinInYear(year) * 60;
	}

	int numberOfSecoundInYear() {
		return numberOfSecoundInYear(_year);
	}

	static short numOfDaysInMounth(short year, short mounth) {

		if (mounth < 1 || mounth>12) {
			return 0;
		}

		int Days31[12] = { 1,3,5,7,8,10,12 };

		return (mounth == 2) ? (cheakLeapYear(year) ? 29 : 28) : (Days31[mounth / 2] == mounth) ? 31 : 30;
	}

	short numOfDaysInMounth() {

		return numOfDaysInMounth(_year, _mounth);
	}

	static short numOfhoueresInMounth(short year, short mounth) {
		return numOfDaysInMounth(year, mounth) * 24;
	}

	short numOfhoueresInMounth() {
		return numOfhoueresInMounth(_year, _mounth);
	}

	static int numOfMinInMounth(short year, short mounth) {
		return numOfhoueresInMounth(year, mounth) * 60;
	}

	int numOfMinInMounth() {
		return numOfhoueresInMounth(_year, _mounth);
	}

	static int numOfSecInMounht(short year, short mounth) {
		return numOfMinInMounth(year, mounth) * 60;
	}

	int numOfSecInMounht() {
		return numOfSecInMounht(_year, _mounth);
	}

	static short getTheDayNumber(short year, short mounth, short day) {

		int a = floor((14 - mounth) / 12);
		int y = year - a;
		int m = mounth + (12 * a) - 2;
		int d = (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;

		return d;
	}

	short getTheDayNumber() {
		return getTheDayNumber(_year, _mounth, _day);
	}

	static string getTheDayName(short year, short mounth, short day) {

		short dayNumber = getTheDayNumber(year, mounth, day);

		string days[7] = { "sunday" , "mounday" , "tusday" , "wednsday" , "thursday" ,"friday" , "satrday" };

		return days[dayNumber];
	}

	string getTheDayName() {
		return getTheDayName(_year, _mounth, _day);
	}

	static string DateToString(clsDate d) {

		string date = "";
		date += to_string(d._day) + " / ";
		date += to_string(d._mounth) + " / ";
		date += to_string(d._year);
		return date;
	}

	string DateToString() {
		return DateToString(*this);
	}

	clsDate convertNumToDate(short days, short year) {

		clsDate date;

		short mounthDays = 0;
		date._year = year;
		date._mounth = 1;

		while (true) {

			mounthDays = numOfDaysInMounth(year, date._mounth);

			if (days >= mounthDays) {
				days -= mounthDays;
				date._mounth++;
			}

			else
			{
				date._day = days;
				break;
			}

		}
		return date;
	}

	static bool validateDate(clsDate date) {

		if (date.mounth > 12 || date.mounth < 1)
			return false;
		short daysInMounth = numOfDaysInMounth(date.year, date.mounth);
		if (date.day > daysInMounth)
			return false;
		return true;
	}

	bool validateDate() {

		return validateDate(*this);
	}

	static string getTheMounthName(short munthNum) {

		string mounth[12] = { "Jan" , "Feb" ,"March" , "Abril" , "May" , "June", "July","Augest","septembar",
			"Octber","November","December"
		};

		return mounth[munthNum - 1];
	}

	string getTheMounthName() {

		return getTheMounthName(_mounth);

	}

	static void printMounthCalender(short year, short mounth) {

		printf("\n------------------------%s-----------------------\n\n", getTheMounthName(mounth).c_str());
		cout << setw(7) << "Sun";
		cout << setw(7) << "Mon";
		cout << setw(7) << "Tue";
		cout << setw(7) << "Wed";
		cout << setw(7) << "Thu";
		cout << setw(7) << "Fri";
		cout << setw(7) << "Sat";
		cout << endl;

		short DayindexStart = getTheDayNumber(year, mounth, 1);
		short NumOfDay = numOfDaysInMounth(year, mounth);
		short count = 0;

		for (short i = 0; i < DayindexStart; i++) {
			cout << setw(7) << " ";
			count++;
		}

		for (short i = 1; i <= NumOfDay; i++) {
			if (count == 7) {
				cout << endl;
				count = 0;
			}
			cout << setw(7) << i;
			count++;
		}
		printf("\n--------------------------------------------------------\n");
	}

	void printMounthCalender() {
		printMounthCalender(_year, _mounth);
	}

	static void printYearCalender(short year) {

		cout << "\n\n";
		cout << "\t-----------------------------------" << endl;
		cout << "\t          ClENDER - " << year << endl;
		cout << "\t-----------------------------------\n\n" << endl;

		for (short i = 1; i <= 12; i++) {
			printMounthCalender(year, i);
			cout << "\n\n################################################\n\n";
		}

	}

	void printYearCalender() {
		printYearCalender(_year);
	}

	static short toalDaysFromTheBeginOfTheYear(clsDate date) {

		int daysFromBeginToInputMounth = 0;

		for (short i = 1; i < date._mounth; i++) {
			daysFromBeginToInputMounth += numOfDaysInMounth(date._year, i);
		}
		daysFromBeginToInputMounth += date._day;

		return daysFromBeginToInputMounth;
	}

	short toalDaysFromTheBeginOfTheYear() {

		toalDaysFromTheBeginOfTheYear(*this);
	}

	static clsDate addDateDayToDate(clsDate date, int dayToAdd) {

		short reminingDays = dayToAdd + date._day;

		while (true) {

			short DaysOnMouth = numOfDaysInMounth(date.year, date.mounth);

			if (reminingDays > DaysOnMouth) {
				reminingDays -= DaysOnMouth;
				date.mounth++;
				if (date.mounth > 12) {
					date.year++;
					date.mounth = 1;
				}
			}

			else {

				date.day = reminingDays;

				break;
			}

		}
		return date;
	}

	void addDateDayToDate(int dayToAdd) {

		*this = addDateDayToDate(*this, dayToAdd);
	}

	static bool cheakDate1LessThanDate2(clsDate date1, clsDate date2) {

		return (date1.year < date2.year) ? true : ((date1.year == date2.year) ? (date1.mounth < date2.mounth ? true : (date1.mounth == date2.mounth ? (date1.day < date2.day) : false)) : false);

	};

	bool cheakDate1LessThanDate2( clsDate date2) {

		return cheakDate1LessThanDate2(*this, date2);

	}

	static bool cheakEqualDate(clsDate date1, clsDate date2) {

		return (date1.year == date2.year) && (date1.mounth == date2.mounth) && (date1.day == date2.day);
	}

	bool cheakEqualDate(clsDate date2) {
		return cheakEqualDate(*this, date2);
	}

	static bool cheakLastMounthInYear(short mounth) {
		return (mounth == 12);
	}

	bool cheakLastMounthInYear() {
		return cheakLastMounthInYear(_mounth);
	}

	static bool cheakLastDayInMounth(clsDate date) {
		return (date.day == numOfDaysInMounth(date.year, date.mounth));
	}

	bool cheakLastDayInMounth() {
		return cheakLastDayInMounth(*this);
	}

	static clsDate increseDateByOneDate(clsDate date) {


		if (cheakLastDayInMounth(date) && cheakLastMounthInYear(date.mounth)) {
			date.year++;
			date.mounth = 1;
			date.day = 1;
		}
		else if (cheakLastDayInMounth(date)) {
			date.mounth++;
			date.day = 1;
		}
		else {
			date.day++;
		}
		return date;
	}

	void increseDateByOneDate() {
		*this = increseDateByOneDate(*this);	
	}

	static clsDate increseDateByXDay(clsDate date, int x) {

		for (int i = 0; i < x; i++) {
			date = increseDateByOneDate(date);
		}
		return date;
	}

	void increseDateByXDay(int x) {

		*this = increseDateByXDay(*this, x);
		
	}

	static clsDate increseDateByOneWeak(clsDate date) {
		return increseDateByXDay(date, 7);
	}

	void increseDateByOneWeak() {
		*this = increseDateByOneWeak(*this);
	}

	static clsDate icreseDateByXWeak(clsDate date, int x) {

		for (int i = 0; i < x; i++)
			date = increseDateByOneWeak(date);
		return date;
	}

	void icreseDateByXWeak( int x) {
		*this = icreseDateByXWeak(*this, x);
	}

	static clsDate increseDateByOneMounth(clsDate date) {

		if (cheakLastMounthInYear(date.mounth)) {
			date.year++;
			date.mounth = 1;
		}
		else {
			date.mounth++;
		}

		short numberOfDas = numOfDaysInMounth(date.year, date.mounth);

		if (date.day > numberOfDas) {
			date.day = numberOfDas;
		}
		return date;
	}

	void increseDateByOneMounth() {
		*this = increseDateByOneMounth(*this);
	}

	static clsDate increseDateByXMounth(clsDate date, int x) {

		for (int i = 0; i < x; i++)
			date = increseDateByOneMounth(date);
		return date;
	}

	void increseDateByXMounth(int x) {

		*this = increseDateByXMounth(*this, x);
	}

	static clsDate increseDateByOneYear(clsDate date) {

		date.year++;
		return date;
	}

	void increseDateByOneYear() {

		*this = increseDateByOneYear(*this);
	}

	static clsDate increseDateByXYears(clsDate date, int x) {
		for (int i = 0; i < x; i++)
			increseDateByOneYear(date);
		return date;
	}

	void increseDateByXYears( int x) {
		*this = increseDateByXYears(*this, x);
	}

	static clsDate decreseDateByOneDay(clsDate date) {

		if (date.day == 1 && date.mounth == 1) {
			date.mounth = 12;
			date.year--;
			date.day = numOfDaysInMounth(date.year, date.mounth);
		}

		else if (date.day == 1) {
			date.mounth--;
			date.day = numOfDaysInMounth(date.year, date.mounth);
		}

		else {
			date.day--;
		}
		return date;
	}

	void decreseDateByOneDay() {

		*this = decreseDateByOneDay(*this);
		
	}

	static clsDate decreseDateByXDays(clsDate date, int x) {

		for (int i = 0; i < x; i++)
			date = decreseDateByOneDay(date);
		return date;
	}

	void decreseDateByXDays(int x) {
		*this = decreseDateByXDays(*this, x);
	}

	static clsDate decreseDateByOneWeak(clsDate date) {
		date = decreseDateByXDays(date, 7);
		return date;
	}

	void decreseDateByOneWeak() {
		*this = decreseDateByOneWeak(*this);
	}

	static clsDate decreseDateByXWeak(clsDate date, int x) {
		for (int i = 0; i < x; i++)
			date = decreseDateByOneWeak(date);
		return date;
	}

	void decreseDateByXWeak(int x) {
		*this = decreseDateByXWeak(*this,x);
	}

	static void swapDates(clsDate& date1, clsDate& date2) {

		clsDate temp;

		temp.year = date1.year;
		temp.mounth = date1.mounth;
		temp.day = date1.day;

		date1.year = date2.year;
		date1.mounth = date2.mounth;
		date1.day = date2.day;

		date2.year = temp.year;
		date2.mounth = temp.mounth;
		date2.day = temp.day;
	}

	static int calcDaferenceBetwenDate(clsDate date1, clsDate date2, bool includeEndDay = false) {


		int days = 0;
		short swapFlag = 1;

		if (!cheakDate1LessThanDate2(date1, date2)) {
			swapDates(date1, date2);
			swapFlag = -1;
		}


		while (cheakDate1LessThanDate2(date1, date2)) {
			days++;
			date1 = increseDateByOneDate(date1);
		}



		return includeEndDay ? days++ * swapFlag : days * swapFlag;
	}

	int calcDaferenceBetwenDate(clsDate date2, bool includeEndDay = false) {

		return calcDaferenceBetwenDate(*this, date2, includeEndDay);

	}

	static int calcAgeInDay(clsDate date1) {

		clsDate date2 = getSystemDate();

		return calcDaferenceBetwenDate(date1, date2);
	}

	static bool isEtEndOfWeak(clsDate date) {

		short dayNum = getTheDayNumber(date.year, date.mounth, date.day);
		return dayNum == 6;
	}

	bool isEtEndOfWeak() {
		return isEtEndOfWeak(*this);
	}

	static bool isWeakEnd(clsDate date) {

		short index = getTheDayNumber(date.year, date.mounth, date.day);

		return  index == 5 || index == 6;

	}

	bool isWeakEnd() {
		return isWeakEnd(*this);
	}

	static bool isItBusneesDay(clsDate date) {

		return !isWeakEnd(date);
	}

	bool isItBusneesDay() {
		return isItBusneesDay(*this);
	}

	static short daysUntilEndOfWeak(clsDate date) {

		return 6 - getTheDayNumber(date.year, date.mounth, date.day);
	}

	short daysUntilEndOfWeak() {

		return daysUntilEndOfWeak(*this);
	}

	static short daysUntilEndOfMounth(clsDate date) {

		clsDate EndOfMounthDate;
		EndOfMounthDate.day = numOfDaysInMounth(date.year, date.mounth);
		EndOfMounthDate.mounth = date.mounth;
		EndOfMounthDate.year = date.year;

		return calcDaferenceBetwenDate(date, EndOfMounthDate, true);
	}

	short daysUntilEndOfMounth() {
		return daysUntilEndOfMounth(*this);
	}

	static short daysUntilEndOfYear(clsDate date) {

		clsDate EndOfYearDate;
		EndOfYearDate.day = 31;
		EndOfYearDate.mounth = 12;
		EndOfYearDate.year = date.year;
		return calcDaferenceBetwenDate(date, EndOfYearDate, true);
	}

    short daysUntilEndOfYear() {
		return daysUntilEndOfYear(*this);
	}

	static short vacitionDays(clsDate dateFrom, clsDate dateTo) {

		short count = 0;
		while (cheakDate1LessThanDate2(dateFrom, dateTo)) {

			if (isItBusneesDay(dateFrom))
				count++;
			dateFrom = increseDateByOneDate(dateFrom);
		}
		return count;
	}

	static clsDate calcVactionEndDate(clsDate dateFrom, short daysNum) {

		clsDate vactionEndDate;
		vactionEndDate.day = dateFrom.day;
		vactionEndDate.mounth = dateFrom.mounth;
		vactionEndDate.year = dateFrom.year;

		while (daysNum > 0) {

			if (isItBusneesDay(vactionEndDate)) {
				daysNum--;
			}
			vactionEndDate = increseDateByOneDate(vactionEndDate);
		}
		return vactionEndDate;
	}

	static bool isDate1EquelDate2(clsDate date1, clsDate date2) {
		return (date1.year == date2.year) && (date1.mounth == date2.mounth) && (date1.day == date2.day);
	}

	bool isDate1EquelDate2(clsDate date2) {
		return isDate1EquelDate2(*this, date2);
	}

	static bool isDate1AfterDate2(clsDate date1, clsDate date2) {

		return (!cheakDate1LessThanDate2(date1, date2) && !isDate1EquelDate2(date1, date2));

	}

	bool isDate1AfterDate2(clsDate date2) {

		return isDate1AfterDate2(*this, date2);

	}

	enum enCompareDate { equal = 0, after = 1, before = -1 };

	static enCompareDate compareDate(clsDate date1, clsDate date2) {

		if (cheakDate1LessThanDate2(date1, date2))
			return enCompareDate::before;
		else if (cheakEqualDate(date1, date2))
			return enCompareDate::equal;
		else
			return enCompareDate::after;
	}

	static string GetSystemDateTimeString()
	{
		//system datetime string
		time_t t = time(0);
		tm* now = localtime(&t);

		short Day, Month, Year, Hour, Minute, Second;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;

		return (to_string(Day) + "/" + to_string(Month) + "/"
			+ to_string(Year) + " - "
			+ to_string(Hour) + ":" + to_string(Minute)
			+ ":" + to_string(Second));

	}
};
