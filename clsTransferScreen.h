#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransferScreen:protected clsScreen
{
private:
	static void _PrintClientCard(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n____________________\n";
		cout << "\nFull Name: " << Client.FullName();
		cout << "\nAcc. Number: " << Client.AccountNumber();
		cout << "\nBalance: " << Client.AccountBalance;
		cout << "\n____________________\n\n";

	}
	static string _ReadAccountNumber()
	{
		string AccountNumber = "";

		
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount Number is not found,choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		return AccountNumber;
		

	}

	static double _ReadAmount(clsBankClient SourceClient)
	{
		double Amount;
		cout << "\nEnter Transfer Amount? ";
		Amount = clsInputValidate::ReadNumber<double>();

		if (Amount > SourceClient.AccountBalance)
		{
			cout << "\nAmount Exceeds the available Balance, Enter another Amount ? ";
			Amount = clsInputValidate::ReadNumber<double>();
		}

		return Amount;
	}
public:

	static void ShowTransferScreen()
	{

		_DrawScreenHeader("\tTransfer Screen");
		cout << "\nPlease enter Account Number To Transfer From: ";
		clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber());

		_PrintClientCard(SourceClient);

		

		cout << "\nPlease enter Account Number To Transfer To: ";
		clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber());

		_PrintClientCard(DestinationClient);

		double Amount = _ReadAmount(SourceClient);

		cout << "\nAre you sure you want to perform this operation? y/n? ";
		char Answer = 'n';
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.UserName))
			{
				cout << "\nTransfer done successfully\n";
				
			}
			else
			{
				cout << "\nTransfer Failed \n";
			}

			_PrintClientCard(SourceClient);
			_PrintClientCard(DestinationClient);
		}
		
		
	}

};

