#pragma once
#include<iostream>
#include "clsClient.h"
#include "clsInputValidate.h"
#include"clsScreen.h"

using namespace std;
class clsFindClientScreen :protected clsScreen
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
public:
    static void ShowFindClientScreen()
    {

        _DrawScreenHeader("Find Client Screen");

        string AccountNumber;
        cout << "\nPlease Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsClient::IsClientEXist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsClient Client1 = clsClient::Find(AccountNumber);

        if (!Client1.IsEmpty())
        {
            cout << "\nClient was Found :-)\n";
        }
        else
        {
            cout << "\nClient Was not Found :-(\n";
        }

        _PrintClient(Client1);

    }

};

