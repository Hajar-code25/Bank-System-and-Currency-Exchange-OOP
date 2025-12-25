#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUsersScreen:protected clsScreen
{
private:

	enum enManageUsersOptions{
		eListUsers=1,eAddNewUser=2,eDeleteUser=3,
		eUpdateUser=4,eFindUser=5,eMainMenu=6
	};

	static short _ReadManageUsersOptions()
	{
		cout << setw(37) << left << "" << "\tChoose what do you want to do [1 to 6]? ";
		 short Choice=clsInputValidate::ReadNumberBetween<short>(1, 6, "Enter Number between 1 to 6?");
		 return Choice;
	}

	static void _GoBackToManageUsersMenu()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Transactions Menu...\n";
		system("pause>0");
		ShowManageUsersMenu();
	}

	static void _ShowListUsersScreen()
	{
		//cout << "\nList Users Screen Will be Here...\n ";
		clsListUsersScreen::ShowUsersList();
	}

	static void _ShowAddNewUserScreen()
	{
		//cout << "\nAdd New User Screen Will be Here...\n ";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowDeleteUserScreen()
	{
		//cout << "\nDelete User Screen Will be Here...\n ";
		clsDeleteUserScreen::ShowDeleteUserScreen();
	}

	static void _ShowUpdateUserScreen()
	{
		//cout << "\nUpdate User Screen Will be Here...\n ";
		clsUpdateUserScreen::ShowUpdateUserScreen();
		
	}

	static void _ShowFindUserScreen()
	{
		//cout << "\nFind User Screen Will be Here...\n ";
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _PerformManageUsersOption( enManageUsersOptions ManageUsersOptions)
	{
		switch (ManageUsersOptions)
		{
		case enManageUsersOptions::eListUsers:
		{
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::eAddNewUser:
		{
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::eDeleteUser:
		{
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::eUpdateUser:
		{
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::eFindUser:
		{
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case enManageUsersOptions::eMainMenu:
		{

		}
		}
	}


public:
	static void ShowManageUsersMenu()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
		{
			return;
		}

		system("cls");
		_DrawScreenHeader("\t Manage Users Screen");
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t  Manage Users Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] List Users.\n";
		cout << setw(37) << left << "" << "\t[2] Add New User.\n";
		cout << setw(37) << left << "" << "\t[3] Delete User.\n";
		cout << setw(37) << left << "" << "\t[4] Update User.\n";
		cout << setw(37) << left << "" << "\t[5] Find User.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PerformManageUsersOption(enManageUsersOptions(_ReadManageUsersOptions()));
	}
};

