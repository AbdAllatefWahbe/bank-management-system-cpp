#pragma once
#include "clsUser.h"
#include "clsScreen.h"
#include <iomanip>
#include <vector>
#include "clsUtil.h"
using namespace std;
class clsListUsersScreen :protected clsScreen
{
private :
	static void PrintUserRecordLine(clsUser User)
	{

		cout << setw(8) << left << "" << "| " << setw(15) << left << User.UserName;
		cout << "| " << setw(20) << left << User.FullName();
		cout << "| " << setw(12) << left << User.Phone;
		cout << "| " << setw(20) << left << User.Email;
		cout << "| " << setw(10) << left <<  User.Password;
		cout << "| " << setw(12) << left << User.Permissions;

	}
public:

	static void ShowUsersList()
	{


		vector <clsUser> Vclients = clsUser::GetUsersList();
		string Tittle = "\t  Show Users List";
		string SubTittle = "\t  User List(" + to_string(Vclients.size()) + ") Users(s).";
		clsScreen::_DrawScreenHeader(Tittle, SubTittle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(15) << "Username";
		cout << "| " << left << setw(20) << "Full Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Password";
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

