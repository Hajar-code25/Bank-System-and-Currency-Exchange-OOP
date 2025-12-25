#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsDeleteUserScreen:protected clsScreen
{
private:
	static void _PrintUser(clsUser User)
	{
		cout << "\nUser card: ";
		cout << "\n________________";
		cout << "\nUser Name: " << User.UserName;
		cout << "\nFull Name: " << User.FullName();
		cout << "\nEmail: " << User.Email;
		cout << "\nPhone: " << User.Phone;
		cout << "\nPassword: " << User.Password;
		cout << "\nPermission: " << User.Permissions;
		cout << "\n________________\n";

	}

public:

	static void ShowDeleteUserScreen()
	{
		_DrawScreenHeader("\tDelete User Screen");
		string UserName = "";

		cout << "\nPlease enter UserName: ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUser Name is not found,choose another one:  ";
			UserName = clsInputValidate::ReadString();

		}

		clsUser User1 = clsUser::Find(UserName);
		_PrintUser(User1);

		cout << "\nAre you sure yo want to delete this User? y/n? ";
		char Answer = 'n';
		cin >> Answer;

		
			if (Answer == 'y' || Answer == 'Y')
			{

				if (User1.Delete())
				{
					cout << "\nUser Deleted Successfully :-)\n";
					_PrintUser(User1);
				}
				else
				{
					cout << "\nError User Was not Deleted\n";
				}
			}

		

	}
};

