#pragma once
#include <iostream>
#include<iomanip>
#include "clsScreen.h"
#include "clsClient.h"
using namespace std;

class clsTransferScreen :protected clsScreen
{
private:
	static void PrintClientCard(clsClient Client)
	{
		cout << "\nClient Card";
		cout <<  "\n_______________";
		cout << "\nAccout Number: "<< Client.AccountNumber();;
		cout <<"\nClient Name: " << Client.FullName();
		cout << "\nBalance: " << Client.AccountBalance;
		cout << "\n_______________";
	}
	static clsClient _ReadClientAccountNumber()
	{
		bool ISEmpty = false;
		clsClient Client = clsClient::Find("");
		string AccountNumber="";
		do
		{  
			cout << "\nPlease Enter Acount Number To Transfer From";
			cin >> AccountNumber;

			Client= clsClient::Find(AccountNumber);
			
			ISEmpty = Client.IsEmpty();
			if (ISEmpty)
			{
				cout << "\nNo Client With This AccountNumber To Show!";
				cout << endl;
			}
			

		} while (ISEmpty);

		return Client;
	}
public:

	static void ShowTransferScreen()
	{
		double Amount = 0;
		string AccountNumberTo = "";
		string AccountNumberFrom = "";
		clsClient clientFrom = clsClient::Find("");
		clsClient clientTo = clsClient::Find("");
		bool ISEmpty = false;


		string Tittle = "\t  Show Transfer Screen";
		clsScreen::_DrawScreenHeader(Tittle);

	
		
		clientFrom = _ReadClientAccountNumber();
		PrintClientCard(clientFrom);


		clientTo = _ReadClientAccountNumber();
		PrintClientCard(clientTo);

		if (clientFrom.AccountNumber() == clientTo.AccountNumber())
		{
			cout << "\nYou Can't Transfer To The Same Account !";
			return;
		}


		cout << "\nPlease Enter The Amount To Transfer: ";
		cin >> Amount;

		while (!clientFrom.Transfer(Amount,clientTo))
		{
			cout << "\nAmount Exceeds The Balance Please Enter Amount Agin: ";
			cin >> Amount;
		}
		
			cout << "\nTransfer Done Succesfuly :-)";
			PrintClientCard(clientFrom);
			PrintClientCard(clientTo);

		


	}

};

