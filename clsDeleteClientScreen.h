#pragma once
#include<iostream>
#include "clsClient.h"
#include "clsInputValidate.h"
#include"clsScreen.h"

using namespace std;
class clsDeleteClientScreen :protected clsScreen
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
	static void Delete()
	{
		clsScreen::_DrawScreenHeader("Delete Client Screen");

		string AccountNum;
		cout << "\nPlease enter Account Number You Want To Delete ";
		cin >> AccountNum;
		if (!clsClient::IsClientEXist(AccountNum))
		{
			cout << "\nAccount Number Is Not Exist pls enter Agin To Delete ";
			cin >> AccountNum;

		}
		clsClient Client1 = clsClient::Find(AccountNum);

		_PrintClient(Client1);
		
		char Answer = 'n';

		cout << "\nAre You Sure You Want to Delete This Client Y|N : ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{

			if (Client1.Delete())
			{
				cout << "\nClient Deleted Succesfuly;-) ";
				_PrintClient(Client1);
			}
			else
			{
				cout << "\nError Client Is Not Deleted :-( ";
			}
		}

	}

};

