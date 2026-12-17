#pragma once
#include "clsScreen.h"
#include"clsCurrensy.h"
#include "clsInputValidate.h"
#include <iostream>
using namespace std;
class clsCurrencyCalculaterScreen: protected clsScreen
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
	static clsCurrency _ReadCurrency(string Massage)
	{
		string EnterToFind="";
		
		clsCurrency Currency = clsCurrency::FindCurrencyByCode("");

		while (!clsCurrency::IsCurrencyExists(EnterToFind))
		{
			cout << Massage;
			cin >> EnterToFind;
			 Currency = clsCurrency::FindCurrencyByCode(EnterToFind);
			
		}
		return Currency;
	}
	
	static void _ShowResults(clsCurrency Currency, string Massage)
	{
		if (!Currency.IsEmpty())
		{
			cout << Massage;
			PrintCurrencyLine(Currency);
		}
		else
		{
			cout << "\nCurrency Was not Found :-(\n";
		}
	}

	static void _PrintCurrencyconversion(clsCurrency &Currency1, clsCurrency &Currency2,float Amount)
	{
		float Result=0;
		
		_ShowResults(Currency1, "\nConvert From:");

		Result= Currency1.ConvertToUSDolar(Amount);
		cout << endl << Amount << " " << Currency1.CurrencyCode() << " = " << Result << " " << "USD";

		if (Currency2.CurrencyCode() == "USD")
		{
			return;
		}
		cout << "\nConvert From USD To";
		_ShowResults(Currency2, "\n To:");
		float FinalResult = Currency1.ConvertToAnotherCurrency(Amount, Currency2);
		
		cout << endl << Amount << " " << Currency1.CurrencyCode() << " = " << FinalResult << " " << Currency2.CurrencyCode();
	}
	
public:
	static void ShowCalculaterCurrencyScreen()
	{
		float Amount = 0;
		float Result = 0.0;
		char Choic = 'y';
		
		while (toupper(Choic) == 'Y')
		{
			system("cls");

			_DrawScreenHeader("\Calculate Currency Screen");


			
			clsCurrency Currency1 = _ReadCurrency("\nPlease Enter Country1 Code: ");
			clsCurrency Currency2 = _ReadCurrency("\nPlease Enter Country2 Code: ");

			
			cout << "\nPlease Enter Amount To Exchange: ";
			Amount = clsInputValidate::ReadNumber<float>();


			_PrintCurrencyconversion(Currency1,Currency2,Amount);


			

			cout << "\nDo You Want To Perform Another Calculater [y] or [n]";
			cin >> Choic;
		}
	}
};

