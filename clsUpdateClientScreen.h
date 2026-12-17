#pragma once
#include<iostream>
#include "clsClient.h"
#include "clsInputValidate.h"
#include"clsScreen.h"

using namespace std;
class clsUpdateClientScreen:protected clsScreen
{

private:

	static void ReadClientINFO(clsClient& Client)
	{
		cout << "\nPlease enter New FirstName: ";
		Client.FirstName = clsInputValidate::ReadString();
		cout << "\nPlease enter New LastName: ";
		Client.LastName = clsInputValidate::ReadString();
		cout << "\nPlease enter New Email: ";
		Client.Email = clsInputValidate::ReadString();
		cout << "\nPlease enter New Phone: ";
		Client.Phone = clsInputValidate::ReadString();
		cout << "\nPlease enter New PinCode: ";
		Client.PinCode = clsInputValidate::ReadString();
		cout << "\nPlease enter New AccountBalance: ";
		Client.AccountBalance = stod(clsInputValidate::ReadString());
	}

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
	static void UpdateClient()

	{
		string AccountNumber = "";

		cout << "\nPlease Enter client Account Number: ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsClient::IsClientEXist(AccountNumber))
		{
			cout << "\nAccount number is not found, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsClient Client1 = clsClient::Find(AccountNumber);
		Client1.Print();

		cout << "\n\nUpdate Client Info:";
		cout << "\n____________________\n";


		
		char Answer = 'n';

		cout << "\nAre You Sure You Want to Delete This Client Y|N : ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
		{
			ReadClientINFO(Client1);

			clsClient::enSaveResult SaveResult;

			SaveResult = Client1.Save();

			switch (SaveResult)
			{
			case  clsClient::enSaveResult::SaveSucceded:
			{
				cout << "\nAccount Updated Successfully :-)\n";
				ReadClientINFO(Client1);
				break;
			}
			case clsClient::enSaveResult::SaveFaildCosObjectEmpty:
			{
				cout << "\nError account was not saved because it's Empty";
				break;

			}

			}
		}
	}


};

