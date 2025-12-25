#pragma once

#include<iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

class clsWithdrawScreen : protected clsScreen
{
private:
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

	static string _ReadAccountNumber()
	{
		string AccountNumber = "";
		cout << "\nPlease enter AccountNumber? ";
		cin >> AccountNumber;
		return AccountNumber;
	}

public:

	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\t  Withdraw Screen");

		string AccountNumber = _ReadAccountNumber();
		
		if (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount with " << AccountNumber << " dose not exist.\n";
			AccountNumber = _ReadAccountNumber();
		}

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		_PrintClient(Client1);

		double Amount;
		cout << "\nPlease enter withdraw amount ";
		Amount = clsInputValidate::ReadNumber<double>();

		char Choice = 'n';
		cout << "\nAre you sure you want to perform this transaction? ";
		cin >> Choice;

		if (Choice == 'y' || Choice == 'Y')
		{
			if (Client1.Withdraw(Amount))
			{
				
				cout << "\nAmount Withdrew successfully.\n";
				cout << "\nNew Balance is " << Client1.AccountBalance;
			}
			else
			{

				cout << "\nCannot withdraw,insufficient Balance!\n";
				cout << "\nAmount to withdraw is: " << Amount;
				cout << "\nYour Balance is: " << Client1.AccountBalance;
			}


		}
		else
		{
			cout << "\nOperation was cancelled.\n";

		}
	}


};

