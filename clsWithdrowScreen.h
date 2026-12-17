#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsClient.h"

using namespace std;
class clsWithdrowScreen:private clsScreen
{
private:
    static void _PrintClient(clsClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }
    static string _ReadStringAcountNumber()
    {
        string AccountNumber = "";
        cout << "\nPlease enter Account Number: ";
        cin >> AccountNumber;
        return AccountNumber;
    }
public:
    static void ShowWithdrowScreen()
    {
        _DrawScreenHeader("Wirhdrow Screen");
        string AccountNumber;
        AccountNumber = _ReadStringAcountNumber();
        while (!clsClient::IsClientEXist(AccountNumber))
        {
            cout << "\nAccount Number { " << AccountNumber << " } Is Not Exsit";
            AccountNumber = _ReadStringAcountNumber();
        }

        clsClient Client1 = clsClient::Find(AccountNumber);
        _PrintClient(Client1);
        double Amount = 0;
        cout << "\nPlease Enter The Amount To Depos!";
        cin >> Amount;
        char Choice;
        cout << "\nAre You Sure You Want To Depos [y] or [n] ?";
        cin >> Choice;
        if (tolower(Choice) == 'y')
        {
                if (Client1.Withdrow(Amount))
                {
                    cout << "\nDepose Is Succeded :-)";
                    cout << "\nAcount Balance Is :" << Client1.AccountBalance;
                }
                else
                {
                    cout << "\nerror Cant't Withdrow Amout Exeeds Account Balance  :-( ";
                    cout << "\nYour Account Balance Is : " << Client1.AccountBalance;
                    cout << "\nAmount is : "<<Amount;
                }
            
        }
    }
};

