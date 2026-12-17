#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsCurrencyListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculaterScreen.h"
using namespace std;
class clsCurrencyExchangeScreen:protected clsScreen
{
private:
    enum enManageUsersMenueOptions {
        eListCurrencies = 1 ,eFindCurrency = 2, eUpdateRate = 3
        ,eCurrencyCalculater = 4, eMainMenue = 5
    };

    static short ReadManageCurrencyExhangeOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadNumberBetween(1, 5, "Enter Number between 1 to 6? ");
        return Choice;
    }

    static void _GoBackToCurrencyExchangeMenue()
    {
        cout << "\n\nPress any key to go back to Currencies Exchange Menue...";
        system("pause>0");
        ShowCurrencyExchangeMenue();
    }

    static void _ShowListCurrencies()
    {
        clsCurrencyListScreen::ShowCurrenciesList();
    }

    static void _ShowFindCurrency()
    {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();

    }

    static void _ShowUpdateCurrencyRate()
    {
        clsUpdateCurrencyRateScreen::ShowUpdateCurrencyScreen();
    }

    static void _ShowCurremcyCalculater()
    {
        clsCurrencyCalculaterScreen::ShowCalculaterCurrencyScreen();

    }


    


    static void _PerformManageCurrencyMenueOption(enManageUsersMenueOptions ManageUsersMenueOption)
    {

        switch (ManageUsersMenueOption)
        {
        case enManageUsersMenueOptions::eListCurrencies:
        {
            system("cls");
            _ShowListCurrencies();
            _GoBackToCurrencyExchangeMenue();
            break;
        }

        case enManageUsersMenueOptions::eCurrencyCalculater:
        {
            system("cls");
            _ShowCurremcyCalculater();
            _GoBackToCurrencyExchangeMenue();
            break;
        }


        case enManageUsersMenueOptions::eUpdateRate:
        {
            system("cls");
            _ShowUpdateCurrencyRate();
            _GoBackToCurrencyExchangeMenue();
            break;
        }

        case enManageUsersMenueOptions::eFindCurrency:
        {
            system("cls");

            _ShowFindCurrency();
            _GoBackToCurrencyExchangeMenue();
            break;
        }

        case enManageUsersMenueOptions::eMainMenue:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }

    }



public:


    static void ShowCurrencyExchangeMenue()
    {

        system("cls");
        _DrawScreenHeader("\t Currency Exchange Main Menue");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Currency Exchange Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculater.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformManageCurrencyMenueOption((enManageUsersMenueOptions)ReadManageCurrencyExhangeOption());
    }
};

