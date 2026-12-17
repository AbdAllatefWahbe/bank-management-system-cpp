#pragma once
#include "clsScreen.h"
#include"clsCurrensy.h"
#include "clsInputValidate.h"
#include <iostream>
using namespace std;
class clsUpdateCurrencyRateScreen :protected clsScreen
{
private:
	static void PrintCurrencyLine(clsCurrency Currency)
	{
		cout << "\n__________________";
		cout << "\nCountry: " << Currency.Country();
		cout << "\nCurrency Code: " << Currency.CurrencyCode();
		cout << "\nCurrency Name: " << Currency.CurrencyName();
		cout << "\nRate(1$): " << Currency.Rate();
		cout << "\n__________________";
	}
	static bool _ShowResults(clsCurrency Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :-)\n";
			PrintCurrencyLine(Currency);
			return true;
		}
		else
		{
			cout << "\nCurrency Was not Found :-(\n";
			return false;
		}
	}
public:
	static void ShowUpdateCurrencyScreen()
	{
		
		double Amount = 0;
		char AskForUpdate = ' ';
		string EnterToFind = "";
		clsCurrency Currency = clsCurrency::FindCurrencyByCode("");


		_DrawScreenHeader(" Update Currency Rate Screen");


		cout << "\nPlease Enter Currency Code: ";
		cin >> EnterToFind;
		Currency = clsCurrency::FindCurrencyByCode(EnterToFind);

		if (!_ShowResults(Currency))
		return;


		cout << "\nAre You Sure You Want To Update y or n : ";
		cin >> AskForUpdate;

		if (tolower( AskForUpdate)=='y')
		{
			cout << "\nUpdate Currency Rate";
			cout << "\n___________________";
			cout << "\n  Enter New Rate: ";

			Amount = clsInputValidate::ReadNumber<float>();
			Currency.UpdateRate(Amount);

			cout << "\nCurrency Rate Updated Successfuly";
			PrintCurrencyLine(Currency);
		}

		




		}


	
};

