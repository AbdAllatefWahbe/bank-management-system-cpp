#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include"clsScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsClientListScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include"clsLoginRegister.h"
#include "clsCurrencyExchangeScreen.h"
#include "Global.h"
using namespace std;
class clsMainScreen:protected clsScreen
{
    private:
        enum enMainMenueOptions {
            eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
            eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
            eManageUsers = 7, eLoginRegister=8,eCurrencyExchangeMenue=9, eLogout = 10
        };

        static short _ReadMainMenueOption()
        {
            cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 10]? ";
            short Choice = clsInputValidate::ReadNumberBetween(1, 10);
            return Choice;
        }
        static  void _GoBackToMainMenue()
        {
            cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

            system("pause>0");
            ShowMainMenue();
        }

        static void _ShowAllClientsScreen()
        {
            if (CheckAccessRights(clsUser::enPermissions::pListClients))
            {
                clsClientListScreen::ShowClientsList();
            }
           


        }

        static void _ShowAddNewClientsScreen()
        {
            if (CheckAccessRights(clsUser::enPermissions::pAddNewClient) )
            {
                clsAddNewClientScreen::AddNewClient();
            }

        }

        static void _ShowDeleteClientScreen()
        {
            if (CheckAccessRights(clsUser::enPermissions::pDeleteClient))
            {
                clsDeleteClientScreen::Delete();
            }
        }

        static void _ShowUpdateClientScreen()
        {
            if (CheckAccessRights(clsUser::enPermissions::pUpdateClients))
            {
                clsUpdateClientScreen::UpdateClient();

            }

        }

        static void _ShowFindClientScreen()
        {
            if (CheckAccessRights(clsUser::enPermissions::pFindClient))
            {
                clsFindClientScreen::ShowFindClientScreen();

            }
        }

        static void _ShowTransactionsMenue()
        {
            if (CheckAccessRights(clsUser::enPermissions::pTranactions))
            {
                clsTransactionsScreen::ShowTransactionScreen();

            }

        }

        static void _ShowManageUsersMenue()
        {
            if (CheckAccessRights(clsUser::enPermissions::pManageUsers))
            {
                clsManageUsersScreen::ShowManageUsersMenue();

            }
        }
       

        static void _showLoginRegisterMeneue()
        {
            if (CheckAccessRights(clsUser::enPermissions::pLoginfRegister))
            {
               clsLoginRegister::ShowUsersRegisterList();

            }
        }

        static void _ShowCurrencyExchangeMenue()
        {


            clsCurrencyExchangeScreen::ShowCurrencyExchangeMenue();


        }
        static void _Logout()
        {
            CurrentUser = clsUser::Find("", "");
        }

        static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
        {
            switch (MainMenueOption)
            {
            case enMainMenueOptions::eListClients:
                system("cls");
                _ShowAllClientsScreen();
                _GoBackToMainMenue();
                break;
            case enMainMenueOptions::eAddNewClient:
                system("cls");
                _ShowAddNewClientsScreen();
                _GoBackToMainMenue();

                break;
            case enMainMenueOptions::eDeleteClient:
                system("cls");
                _ShowDeleteClientScreen();
                _GoBackToMainMenue();

                break;
            case enMainMenueOptions::eUpdateClient: 
                system("cls");
                _ShowUpdateClientScreen();
                _GoBackToMainMenue();
                break;
            case enMainMenueOptions::eFindClient:
                system("cls");
                _ShowFindClientScreen();
                _GoBackToMainMenue();

                break;
            case enMainMenueOptions::eShowTransactionsMenue:
                system("cls"); 
                _ShowTransactionsMenue();
                _GoBackToMainMenue();

                break;
            case enMainMenueOptions::eManageUsers:
                system("cls");
                _ShowManageUsersMenue();
                _GoBackToMainMenue();
                break;
            case enMainMenueOptions::eCurrencyExchangeMenue:
                system("cls");
                _ShowCurrencyExchangeMenue();
                _GoBackToMainMenue();
                break;
            case enMainMenueOptions::eLoginRegister:
                system("cls");
                _showLoginRegisterMeneue();
                _GoBackToMainMenue();
                break;
            case enMainMenueOptions::eLogout:
                system("cls");
                _Logout();
                break;
           
            }
        }

public:


    static void ShowMainMenue()
    {

        system("cls");
        _DrawScreenHeader("\t    Main Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Login Register.\n";
        cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
        cout << setw(37) << left << "" << "\t[10] Logout.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
    }

};

