#pragma once
#include <iostream>
#include<iomanip>
#include "clsScreen.h"
#include "clsClient.h"
class clsTransferListLogScreen : protected clsScreen
{
private:
	static void PrintTransferRecordLine(clsClient::StTransferLog Client)
	{

		cout << setw(8) << left << "" << "| " << setw(30) << left << Client.Date_Time;
		cout << "| " << setw(10) << left << Client.ClientFrom;
		cout << "| " << setw(10) << left << Client.ClientTo;
		cout << "| " << setw(10) << left << Client.Amount;
		cout << "| " << setw(10) << left << Client.CFromAccountBalance;
		cout << "| " << setw(10) << left << Client.CToAccountBalance;
		cout << "| " << setw(10) << left << Client.User;

	}
public:

	static void ShowTransferRegisterList()
	{


		vector <clsClient::StTransferLog> Vclients = clsClient::TransferRegisterLog();
		string Tittle = "\t  Show Transfer List Log";
		string SubTittle = "\t  Transfer List(" + to_string(Vclients.size()) + ") Lines.";
		clsScreen::_DrawScreenHeader(Tittle, SubTittle);
		cout << setw(8) << left << "" << "\n\t______________________________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(30) << "Date/Time";
		cout << "| " << left << setw(10) << "s.Acct";
		cout << "| " << left << setw(10) << "d.Acct";
		cout << "| " << left << setw(10) << "Amount";
		cout << "| " << left << setw(10) << "s.Balance";
		cout << "| " << left << setw(10) << "d.Balance";
		cout << "| " << left << setw(10) << "User";
		cout << setw(8) << left << "" << "\n\t______________________________________________________________________";
		cout << "_________________________________________\n" << endl;
		if (Vclients.size() == 0)
		{
			cout << "\n\t\t\t\No Transfer Register Avilable To Show!";
		}
		for (clsClient::StTransferLog& C : Vclients)
		{
			PrintTransferRecordLine(C);
			cout << endl;
		}
		cout << setw(8) << left << "" << "\n\t______________________________________________________________________";
		cout << "_________________________________________\n" << endl;

	}
};

