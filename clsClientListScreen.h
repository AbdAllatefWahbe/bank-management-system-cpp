#pragma once
#include <iostream>
#include<iomanip>
#include "clsScreen.h"
#include "clsClient.h"

using namespace std;
class clsClientListScreen :protected clsScreen
{
private:
	static void PrintClientRecordLine(clsClient Client)
	{

		cout << setw(8) << left << "" << "| " << setw(15) << left << Client.AccountNumber();
		cout << "| " << setw(20) << left << Client.FullName();
		cout << "| " << setw(12) << left << Client.Phone;
		cout << "| " << setw(20) << left << Client.Email;
		cout << "| " << setw(10) << left << Client.PinCode;
		cout << "| " << setw(12) << left << Client.AccountBalance;

	}
public:

	static void ShowClientsList()
	{
		
		
		vector <clsClient> Vclients = clsClient::GetClientsList();
		string Tittle = "\t  Show Clients List";
		string SubTittle = "\t  Client List(" + to_string(Vclients.size()) + ") Client(s).";
		clsScreen::_DrawScreenHeader(Tittle, SubTittle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(15) << "Accout Number";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Pin Code";
		cout << "| " << left << setw(12) << "Balance";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		if (Vclients.size() == 0)
		{
			cout << "\n\t\t\t\No Clients Avilable To Show!";
		}
		for (clsClient& C : Vclients)
		{
			PrintClientRecordLine(C);
			cout << endl;
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}
	
};

