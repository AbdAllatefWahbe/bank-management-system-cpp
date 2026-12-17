#pragma once
#include <iostream>
#include<iomanip>
#include "clsScreen.h"
#include "clsCurrensy.h"

class clsCurrencyListScreen :protected clsScreen
{
private:
	static void PrintCurrencyRecordLine(clsCurrency Currency)
	{

		cout << setw(8) << left << "" << "| " << setw(30) << left << Currency.Country();
		cout << "| " << setw(18) << left << Currency.CurrencyCode();
		cout << "| " << setw(40) << left << Currency.CurrencyName();
		cout << "| " << setw(12) << left << Currency.Rate();
		

	}
public:

	static void ShowCurrenciesList()
	{


		vector <clsCurrency> Vccurrencies = clsCurrency::GetCurrenciesList();
		string Tittle = "\t  Show Currencies List";
		string SubTittle = "\t  Currencies List(" + to_string(Vccurrencies.size()) + ") Currency(s).";
		clsScreen::_DrawScreenHeader(Tittle, SubTittle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(30) << "Country";
		cout << "| " << left << setw(18) << "Currency Code";
		cout << "| " << left << setw(40) << "Currency Name";
		cout << "| " << left << setw(12) << "Rate(1$)";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "___________________________________________________\n" << endl;
		if (Vccurrencies.size() == 0)
		{
			cout << "\n\t\t\t\No Currencies Avilable To Show!";
		}
		for (clsCurrency& C : Vccurrencies)
		{
			PrintCurrencyRecordLine(C);
			cout << endl;
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}

};

