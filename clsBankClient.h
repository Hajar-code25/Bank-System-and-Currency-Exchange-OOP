#pragma once

#include<iostream>
#include<string>
#include<fstream>
#include"clsString.h"
#include"clsPerson.h"

using namespace std;

class clsBankClient:public clsPerson
{

private:
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;

	

	static clsBankClient _ConvertLineToClientObject(string Line, string Separator = "#//#")
	{
		vector<string>vClientData;
		vClientData = clsString::Split(Line, Separator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
    }
	
	static vector<clsBankClient> _LoadClientsDataFromFile()
	{
		vector<clsBankClient>vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				vClients.push_back(Client);
			}

			MyFile.close();
		}
		return vClients;
	}
	static string _ConvertClientObjectToLine(clsBankClient Client,string Seperator="#//#")
	{
		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;
	}
	static void _SaveClientDataToFile(vector<clsBankClient>vClients)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);
		if (MyFile.is_open())
		{
			string DataLine;
			for (clsBankClient& C : vClients)
			{
				if(C._MarkedForDelete==false)
				{
					DataLine = _ConvertClientObjectToLine(C);
					MyFile << DataLine << endl;
				}

			}

			MyFile.close();
		}
	}
	void _Update()
	{
		vector<clsBankClient>_vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber() == AccountNumber())
			{
				C = *this;
				break;
			}
		}
		_SaveClientDataToFile(_vClients);
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}
	void _AddDataLineToFile(string stDataLine)
	{
		fstream MyFile;
		MyFile.open("clients.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			MyFile << stDataLine << endl;
			MyFile.close();
		}

	}
	 string _PrepareTransferLog(double Amount,clsBankClient DestinationClient,string UserName, string Separator = "#//#")
	{
		string TransferLogRecord = "";
		TransferLogRecord += clsDate::GetSystemDateTimeString() + Separator;
		TransferLogRecord += AccountNumber() + Separator;
		TransferLogRecord += DestinationClient.AccountNumber() + Separator;
		TransferLogRecord += to_string(Amount) + Separator;
		TransferLogRecord += to_string(AccountBalance) + Separator;
		TransferLogRecord += to_string(DestinationClient.AccountBalance) + Separator;
		TransferLogRecord += UserName;

		return TransferLogRecord;
	 }
	
	 void _RegisterTransferLog(double Amount, clsBankClient DestinationClient,string UserName)
	 {
		 string Line = _PrepareTransferLog(Amount,DestinationClient,UserName);

		 fstream MyFile;
		 MyFile.open("TransferLog.txt", ios::out | ios::app);

		 if (MyFile.is_open())
		 {
			 MyFile << Line << endl;

			 MyFile.close();
		 }
		
	 }
	 struct stTransferLogRecord;

	static stTransferLogRecord _ConvertTransferLogLineToRecord(string Line, string Separator = "#//#")
	{
		 vector<string>TransferLogDataLine = clsString::Split(Line,Separator);
		 stTransferLogRecord TransferLogRecord;
		 TransferLogRecord.DateTime = TransferLogDataLine[0];
		 TransferLogRecord.SourceAccountNumber = TransferLogDataLine[1];
		 TransferLogRecord.DestinationAccountNumber = TransferLogDataLine[2];
		 TransferLogRecord.Amount = stoi(TransferLogDataLine[3]);
		 TransferLogRecord.srcBalanceAfter = stoi(TransferLogDataLine[4]);
		 TransferLogRecord.destBalanceAfter = stoi(TransferLogDataLine[5]);
		 TransferLogRecord.UserName = TransferLogDataLine[6];


		 return TransferLogRecord;
	 }

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
public:

	struct stTransferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		double Amount;
		double srcBalanceAfter;
		double destBalanceAfter;
		string UserName;
	};
	bool IsEmpty()
	{
		return(_Mode == enMode::EmptyMode);
	}
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	string GetPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode))string PinCode;

	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance()
	{
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance))float AccountBalance;

	/* void Print()
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << FirstName;
		cout << "\nLastName    : " << LastName;
		cout << "\nFull Name   : " << FullName();
		cout << "\nEmail       : " << Email;
		cout << "\nPhone       : " << Phone;
		cout << "\nAcc. Number : " << _AccountNumber;
		cout << "\nPassword    : " << _PinCode;
		cout << "\nBalance     : " << _AccountBalance;
		cout << "\n___________________\n";


	}*/

	static clsBankClient Find(string AccountNumber)
	{
		vector<clsBankClient>vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if(MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;

				}
				vClients.push_back(Client);
			}
			return _GetEmptyClientObject();
		}
	}

	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		vector<clsBankClient>vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while(getline(MyFile,Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
				{
					MyFile.close();
					return Client;
				}
			}
			return _GetEmptyClientObject();

		}
	}
	
	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };
	
	enSaveResults Save()
	{

	    switch (_Mode)
	    {
	    case enMode::EmptyMode:
	    {
	        if (IsEmpty())
	        {

	            return enSaveResults::svFaildEmptyObject;

	        }

	    }

	    case enMode::UpdateMode:
	    {


	        _Update();

	        return enSaveResults::svSucceeded;

	        break;
	    }

	    case enMode::AddNewMode:
	    {
	        //This will add new record to file or database
	        if (clsBankClient::IsClientExist(_AccountNumber))
	        {
	            return enSaveResults::svFaildAccountNumberExists;
	        }
	        else
	        {
	            _AddNew();

	            //We need to set the mode to update after add new
	            _Mode = enMode::UpdateMode;
	            return enSaveResults::svSucceeded;
	        }

	        break;
	    }
	    }

	}
	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		return (!Client1.IsEmpty());
	}

	bool Delete()
	{
		vector<clsBankClient>_vClients;
		_vClients = _LoadClientsDataFromFile();
		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkedForDelete = true;
				break;
			}
		}
		_SaveClientDataToFile(_vClients);
		*this = _GetEmptyClientObject();

		return true;
	}
	static vector<clsBankClient>GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}
	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}
	bool Withdraw(double Amount)
	{
		if (Amount>_AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
		
		}

	}
	static double GetTotalBalances()
	{
		vector <clsBankClient> vClients =GetClientsList();

		double TotalBalances = 0;

		for (clsBankClient Client : vClients)
		{

			TotalBalances += Client.AccountBalance;
		}

		return TotalBalances;
	}
	

	 bool Transfer(double Amount, clsBankClient&DestinationClient,string UserName)
	 {
		if (Amount > AccountBalance)
		{
			return false;
		}
		else
		{
			Withdraw(Amount);
			DestinationClient.Deposit(Amount);
			_RegisterTransferLog(Amount, DestinationClient, UserName);

			return true;
		}
	 }

	 static vector<stTransferLogRecord>GetTransfersLogList()
	 {
		 vector<stTransferLogRecord>vTransferLogRecord;
		 
		 fstream MyFile;
		 MyFile.open("TransferLog.txt", ios::in);

		 if (MyFile.is_open())
		 {
			 string Line;

			 stTransferLogRecord TransferRecord;

			 while (getline(MyFile, Line))
			 {

				 TransferRecord = _ConvertTransferLogLineToRecord(Line);

				 vTransferLogRecord.push_back(TransferRecord);

			 }

			 MyFile.close();
		 }

		 return vTransferLogRecord;
	 }


};

