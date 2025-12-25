#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsCurrency.h"

class clsUpdateCurrencyRateScreen:protected clsScreen
{
private:
	static float _ReadNewRate()
	{
		float NewRate = 0;

		cout << "\nEnter New Rate: ";
		NewRate = clsInputValidate::ReadNumber<float>();

		return NewRate;
	}
	static void _PrintCurrencyCard(clsCurrency Currency)
	{
		cout << "\nCurrency Card:";
		cout << "\n________________________";
		cout << "\nCountry: " << Currency.Country();
		cout << "\nCode: " << Currency.CurrencyCode();
		cout << "\nName: " << Currency.CurrencyName();
		cout << "\nRate/($) = : " << Currency.Rate();
		cout << "\n________________________";

	}

	

public:
	static void ShowUpdateCurrencyRateScreen()
	{
		_DrawScreenHeader("\tUpdate Currency Screen");

		cout << "\nPlease Enter Currency Code: ";
		string CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "\nCurrency is not found,choose another one: ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		_PrintCurrencyCard(Currency);

		cout << "\n\nAre you sure you want to update te rate of this country y/n? ";

		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			

			cout << "\n\nUpdate Currency Rate: ";
			cout << "\n____________________\n";
			
			Currency.UpdateRate(_ReadNewRate());

			cout << "\nCurrency Rate Update Successfully :-)\n";
			_PrintCurrencyCard(Currency);
		}


	}
};

