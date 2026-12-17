#pragma once
#include <iostream>
#include <iomanip>
#include "clsClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsDepositscreen.h"
#include "clsWithdrowScreen.h"
#include "clsTotalbalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferListLogScreen.h"
using namespace std;
class clsTransactionsScreen:private clsScreen
{
private:
    enum enTransactionsMenueOptions {
        eDeposit = 1, eWithdraw = 2,
        eShowTotalBalance = 3,eTransferScreen=4, eShowTransferRegisterScreen=5,eShowMainMenue = 6
    };

    static short _ReadTransactionsMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice;
        Choice = clsInputValidate::ReadNumberBetween(1, 6);
        return Choice;
    }

    static void _ShowDepositScreen()
    {
        clsDepositscreen::ShowDepositScreen();
    }
    static void _ShowWithdrawScreen()
    {
        
        clsWithdrowScreen::ShowWithdrowScreen();
    }
    static void _ShowTotalBalanceScreen()
    {
        system("cls");
        clsTotalbalancesScreen::TotalBalances();
    }
    static void _ShowTransferScreen()
    {
        system("cls");
        clsTransferScreen::ShowTransferScreen();
    }
    static void _ShowTransferRegisterScreen()
    {
        system("cls");
        clsTransferListLogScreen::ShowTransferRegisterList();
    }
    static void _GoBackToTransActionScreen()
    {
       
        cout << "\nPress any Key To Show Main Meneu Screen ";
        system("pause>0");
        ShowTransactionScreen();
    }
    static void _PerfromMainMenueOption(enTransactionsMenueOptions TransactionMenueOption)
    {
        switch (TransactionMenueOption)
        {
        case enTransactionsMenueOptions::eDeposit:

            _ShowDepositScreen();
            _GoBackToTransActionScreen();
            break;
        case enTransactionsMenueOptions::eWithdraw:
            _ShowWithdrawScreen();
            _GoBackToTransActionScreen();
            break;
        case enTransactionsMenueOptions::eShowTotalBalance:
            _ShowTotalBalanceScreen();
            _GoBackToTransActionScreen();
            break;
        case enTransactionsMenueOptions::eTransferScreen:
            _ShowTransferScreen();
            _GoBackToTransActionScreen();
            break;
        case enTransactionsMenueOptions::eShowTransferRegisterScreen:
            _ShowTransferRegisterScreen();
            _GoBackToTransActionScreen();
            break;
        case enTransactionsMenueOptions::eShowMainMenue:
            //by Defult Will Take U To Main Menue
            break;
       
        }
    }

    public:
        static void ShowTransactionScreen()
        {
            system("cls");
            _DrawScreenHeader("\t   Transaction Screen");
            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t\t  Transactions Menue\n";
            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t[1] Deposit.\n";
            cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
            cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
            cout << setw(37) << left << "" << "\t[4] Transfer Screen.\n";
            cout << setw(37) << left << "" << "\t[5] Show Transfer Log.\n";
            cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
            cout << setw(37) << left << "" << "===========================================\n";

            _PerfromMainMenueOption((enTransactionsMenueOptions)_ReadTransactionsMenueOption());
        }
};

