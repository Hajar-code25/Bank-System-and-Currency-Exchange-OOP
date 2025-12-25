#pragma once
#include<iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"

using namespace std;

class clsUpdateClientScreen:protected clsScreen
{
private:

static void  _ReadClientInfo(clsBankClient& Client)
{ 
    cout << "\nEnter First Name: ";
    Client.FirstName = clsInputValidate::ReadString();
    
    cout << "\nEnter Last Name: ";
    Client.LastName = clsInputValidate::ReadString();

    cout << "\nEnter Email: ";
    Client.Email = clsInputValidate::ReadString();

    cout << "\nEnter Phone: ";
    Client.Phone = clsInputValidate::ReadString();

    cout << "\nEnter PinCode: ";
    Client.PinCode = clsInputValidate::ReadString();

    cout << "\nEnter Account Balance: ";
    Client.AccountBalance = clsInputValidate::ReadNumber<float>();
}

static void _PrintClient(clsBankClient Client)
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
	static void ShowUpdateClientScreen()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pUpdateClient))
		{
			return;
		}

		_DrawScreenHeader("\tUpdate Client Screen");
		
			
			    string AccountNumber = "";
			
			    cout << "\nPlease enter Client Account Number: ";
			    AccountNumber = clsInputValidate::ReadString();
			
			    while (!clsBankClient::IsClientExist(AccountNumber))
			    {
			        cout << "\nAccount Number is not found,choose another one: ";
			        AccountNumber = clsInputValidate::ReadString();
			    }
			    clsBankClient Client1 = clsBankClient::Find(AccountNumber);
			
			   _PrintClient(Client1);
			   cout << "\nAre you sure you want to delete this client y/n? ";

			   char Answer = 'n';
			   cin >> Answer;

			   if (Answer == 'y' || Answer == 'Y')
			   {

				   cout << "\nUpdate Client Info: ";
				   cout << "\n____________________\n";

				   _ReadClientInfo(Client1);

				   clsBankClient::enSaveResults SaveResult;
				   SaveResult = Client1.Save();

				   switch (SaveResult)
				   {
				   case clsBankClient::enSaveResults::svSucceeded:
				   {
					   cout << "\nAccount Update Successfully :-) ";
					   _PrintClient(Client1);
					   break;
				   }
				   case clsBankClient::enSaveResults::svFaildEmptyObject:
				   {
					   cout << "\nError account was not saved because it's Empty";
					   break;
				   }
				   }

			   }


	}


};

