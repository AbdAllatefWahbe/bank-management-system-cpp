#pragma once
#include "clsUser.h"
#include "clsScreen.h"
#include <iomanip>
#include <vector>
using namespace std;
class clsLoginRegister:private clsScreen
{
private:
	static void PrintUserRecordLine(clsUser User)
	{

		cout << setw(8) << left << "" << "| " << setw(30) <<User.DateAndTime;
		cout << "| "<<setw(15) << left << User.UserName;
		cout << "| " << setw(10) << left << User.Password;
		cout << "| " << setw(12) << left << User.Permissions;

	}
public:

	static void ShowUsersRegisterList()
	{


		vector <clsUser> Vclients = clsUser::GetUsersRegisterList();
		string Tittle = "\t  Show Users login Register List";
		string SubTittle = "\t  Register List(" + to_string(Vclients.size()) + ") Users(s).";
		clsScreen::_DrawScreenHeader(Tittle, SubTittle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(30) << "Date/Time";
		cout << "| " << left << setw(15) << "username";
		cout << "| " << left << setw(10) << "password";
		cout << "| " << left << setw(12) << "Permissions";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		if (Vclients.size() == 0)
		{
			cout << "\n\t\t\t\No Users Avilable To Show!";
		}
		for (clsUser& C : Vclients)
		{
			PrintUserRecordLine(C);
			cout << endl;
		}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}
};



