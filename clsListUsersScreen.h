#pragma once
#include<iostream>
#include<iomanip>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsUtil.h"
class clsListUsersScreen :protected clsScreen
{
private:
    static void _PrintUserRecordLine(clsUser User)
    {
        cout << setw(8) << left << "" << "| " << setw(15) << left
            << User.UserName;
        cout << "| " << left << setw(20) << User.FullName();
        cout << "| " << left << setw(13) << User.Phone;
        cout << "| " << left << setw(20) << User.Email;
        cout << "| " << left << setw(10) << User.Password;
        cout << "| " << left << setw(10) << User.Permissions;

    }
public:
    static void ShowUsersList()
    {
        vector<clsUser>vUsers = clsUser::GetUsersList();
        string Title = "\t  User list Screen";
        string SubTitle = "\t   (" + to_string(vUsers.size()) + ") User(s).";
        _DrawScreenHeader(Title, SubTitle);

        // cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(15) << "UserName";
        cout << "| " << left << setw(20) << "Full Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(12) << "Permission";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        if (vUsers.size() == 0)
            cout << "\t\t\t\tNo Users Available In the System!";
        else

            for (clsUser User : vUsers)
            {

                _PrintUserRecordLine(User);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

    }

};

