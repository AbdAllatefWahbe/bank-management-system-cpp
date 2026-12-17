#pragma once
#include<iostream>
#include "clsClient.h"
#include "clsInputValidate.h"
#include"clsScreen.h"

using namespace std;
class clsAddNewClientScreen: protected clsScreen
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
		cout << "\nPhone       : " << Client. Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client. AccountBalance;
		cout << "\n___________________\n";

	}

public:
	static void AddNewClient()

	{
		clsScreen::_DrawScreenHeader("Add New Client Screen");
	
		string AccountNumber = "";
		cout << "\nEnter Account Number To Addit In Our System: \n";
		AccountNumber = clsInputValidate::ReadString();
		
		while (clsClient::IsClientEXist(AccountNumber))
		{
			cout << "\nEnter Account Number To Addit In Our System: \n";
			cin >> AccountNumber;
		}

		clsClient NewClient = clsClient::GetAddNewClientObject(AccountNumber);
		ReadClientINFO(NewClient);

		clsClient::enSaveResult SaveResult;

		SaveResult = NewClient.Save();

		switch (SaveResult)

		{
		case  clsClient::enSaveResult::SaveSucceded:
		{
			cout << "\nAccount Addeded Successfully :-)\n";
			_PrintClient(NewClient);
			break;
		}
		case clsClient::enSaveResult::SaveFaildCosObjectEmpty:
		{
			cout << "\nError account was not saved because it's Empty";
			break;

		}
		case clsClient::enSaveResult::svFaildAccountNumberExists:
		{
			cout << "\nError account was not saved because account number is used!\n";
			break;

		}

		}
		
	}

};

