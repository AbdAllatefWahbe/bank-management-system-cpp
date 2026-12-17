#pragma once
#include "clsScreen.h"
#include"clsCurrensy.h"
#include "clsInputValidate.h"
#include <iostream>
using namespace std;
class clsFindCurrencyScreen :protected clsScreen
{
private:
	static void PrintCurrencyLine( clsCurrency Currency)
	{
		cout << "\n__________________";
		cout << "\nCountry: "<<Currency.Country();
		cout << "\nCurrency Code: "<<Currency.CurrencyCode();
		cout << "\nCurrency Name: "<<Currency.CurrencyName();
		cout << "\nRate(1$): " << Currency.Rate();
		cout << "\n__________________";
	}
	enum eFindType
	{
		eCurrensyCode=1, eCountry=2
	};
	static void _ShowResults(clsCurrency Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :-)\n";
			PrintCurrencyLine(Currency);
		}
		else
		{
			cout << "\nCurrency Was not Found :-(\n";
		}
	}
public:
	static void ShowFindCurrencyScreen()
	{
		short Choice = 0;
		string EnterToFind = "";
		clsCurrency Currency = clsCurrency::FindCurrencyByCode("");


		_DrawScreenHeader("\tFind Currency Screen");

		cout << "\nFind By Code[1] Or Country[2]";
		  Choice= clsInputValidate::ReadNumberBetween(1, 2, "\nFind By Code[1] Or Country[2]");

		if ( (eFindType) Choice==eFindType::eCurrensyCode)
		{
			
				cout << "\nPlease Enter Currency Code: ";
				cin >> EnterToFind;
				Currency = clsCurrency::FindCurrencyByCode(EnterToFind);
			
			
				_ShowResults(Currency);
		}


		else if((eFindType)Choice == eFindType::eCountry)
		{
		
				cout << "\nPlease Enter Country Name: ";	
				cin >> EnterToFind;
				Currency = clsCurrency::FindCurrencyByCountry(EnterToFind);

			   _ShowResults(Currency);
		}

	}

};

