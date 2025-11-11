
#include<iostream>
#include<cstdlib>
#include<iomanip>
#include"SplitString.h";
#include<vector>
#include<string>
#include<cctype>
#include<fstream>



using namespace std;
const string ClientFileName = "Clients.txt";

enum enChooce { Show = 1, Add = 2, Delete = 3, Update = 4, Find = 5, Transaction = 6, Exit = 7 };
enum enTransction { Depost = 1, Withdraw = 2, TotalBalance = 3, MainMenue = 4 };

struct stClient {
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkOfDelete = false;
};


void MainMenuScreen();

stClient FillClient(string Line, string Delim = "#//#")
{
	vector<string>vClientData = SplitText::SplitText(Line, Delim);
	stClient ClientData;

	ClientData.AccountNumber = vClientData[0];
	ClientData.PinCode = vClientData[1];
	ClientData.Name = vClientData[2];
	ClientData.Phone = vClientData[3];
	ClientData.AccountBalance = stod(vClientData[4]);

	return ClientData;
}

vector<stClient>LoadDataFromFile(string FileName)
{
	vector <stClient> vClientData;

	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		stClient Client;

		while (getline(MyFile, Line))
		{
			if (Line != "")
			{
				Client = FillClient(Line);
				vClientData.push_back(Client);
			}
		}
		MyFile.close();
		return vClientData;
	}
}

void GetMenuSereen()
{
	cout << "Press any key to go back to Main Menue... ";
	system("pause>0");
	MainMenuScreen();

}
void Screen(string YourString)
{
	cout << "\n-------------------------------------------\n";
	cout << "\t" << YourString;
	cout << "\n--------------------------------------------\n";

}
void Header(short Num)
{
	cout << "\n\t\t\t\t\t\t Clint List (" << Num << ") Client(s).";

	cout << "\n_______________________________________________________";
	cout << "_______________________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(46) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Account Balance";
	cout << "\n_______________________________________________________";
	cout << "_______________________________________________________\n" << endl;
}
void PrintClientData(stClient vClientData)
{


	cout << "| " << left << setw(15) << vClientData.AccountNumber;
	cout << "| " << left << setw(10) << vClientData.PinCode;
	cout << "| " << left << setw(46) << vClientData.Name;
	cout << "| " << left << setw(12) << vClientData.Phone;
	cout << "| " << left << setw(12) << vClientData.AccountBalance << "\n";



}
void ShowAllClients()
{
	vector <stClient> vClientData = LoadDataFromFile(ClientFileName);

	Header(vClientData.size());

	if (vClientData.size() == 0)
	{
		cout << "\nNot Found Clients\n";
	}
	else
	{
		for (stClient& C : vClientData)

		{
			PrintClientData(C);
		}

		cout << "\n_______________________________________________________";
		cout << "_______________________________________________________\n" << endl;
	}
}
string ReadAcountNumer()
{
	string AcountNumber;
	cout << "Enter Acount Number: ";
	getline(cin >> ws, AcountNumber);
	return AcountNumber;
}
bool CheackAcountNumber(string FileName, string AcountNumber)
{
	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		stClient Client;
		while (getline(MyFile, Line))
		{
			Client = FillClient(Line);
			if (Client.AccountNumber == AcountNumber)
			{
				MyFile.close();
				return true;
			}

		}
		MyFile.close();

	}
	return false;
}
string ConvertOneLine(stClient ClientData, string Delim = "#//#")
{
	string Line = "";

	Line = ClientData.AccountNumber + Delim;
	Line += ClientData.PinCode + Delim;
	Line += ClientData.Name + Delim;
	Line += ClientData.Phone + Delim;
	Line += to_string(ClientData.AccountBalance);

	return Line;
}
void AddNewClientInFile(string FileName, string Line)
{


	fstream MyFile;

	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{


		MyFile << Line << endl;


		MyFile.close();
	}
}
stClient StructOFNewClient(string AcountNumber)
{
	stClient NewClient;


	while (CheackAcountNumber(ClientFileName, AcountNumber))
	{
		cout << "\nClient with [" << AcountNumber << "] already exist, Enter anthor Acount Number? ";
		getline(cin >> ws, AcountNumber);
	}

	NewClient.AccountNumber = AcountNumber;

	cout << "Enter Pin Code: ";
	getline(cin >> ws, NewClient.PinCode);

	cout << "Enter Name: ";
	getline(cin, NewClient.Name);

	cout << "Enter Phone: ";
	getline(cin, NewClient.Phone);

	cout << "Enter AcountBalance: ";
	cin >> NewClient.AccountBalance;


	return NewClient;
}
void AddClient()
{
	string AcountNumber = ReadAcountNumer();
	stClient NewClient;
	NewClient = StructOFNewClient(AcountNumber);
	AddNewClientInFile(ClientFileName, ConvertOneLine(NewClient));

}
void AddMoreClients()
{
	char More = 'Y';
	do
	{
		cout << "Adding New Clients:\n\n";
		AddClient();
		cout << "Client Added Successfuly, do you want to add more Clients? Y/N? ";
		cin >> More;
	} while (toupper(More) == 'Y');
}
void AddNewClients()
{
	Screen("Add New Clients Screen");
	AddMoreClients();
}
bool FindClient(string AcountNumber, vector <stClient>vClientData, stClient& Client)
{

	for (stClient& C : vClientData)
	{
		if (C.AccountNumber == AcountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}
void PrintClientCard(stClient ClientData)
{
	cout << "\nThe following are the Clients ditales:\n";
	cout << "----------------------------------------------\n";
	cout << "Acount Number: " << ClientData.AccountNumber << "\n";
	cout << "Pin Code: " << ClientData.PinCode << "\n";
	cout << "Name: " << ClientData.Name << "\n";
	cout << "Phone: " << ClientData.Phone << "\n";
	cout << "Acount Balance: " << ClientData.AccountBalance << "\n";
	cout << "----------------------------------------------\n";
	cout << endl;
}
void LoadFromVectorToFile(string FileName, vector <stClient> vClientData)
{

	fstream MyFile;

	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		string Line;

		for (stClient& C : vClientData)
		{
			if (C.MarkOfDelete == false)
			{
				Line = ConvertOneLine(C);
				MyFile << Line << endl;
			}
		}

		MyFile.close();
	}
}
bool MarkClientbyAcountNumber(string AcountNumber, vector <stClient>& vClientData)
{

	for (stClient& C : vClientData)
	{
		if (C.AccountNumber == AcountNumber)
		{
			C.MarkOfDelete = true;
			return true;
		}
	}
	return false;
}
void HowTowWorkDeleteClient(string AcountNumber, vector <stClient>vClientData)
{


	char Sure = 'Y';
	stClient Client;

	if (FindClient(AcountNumber, vClientData, Client))
	{
		PrintClientCard(Client);
		cout << "Are you sure you want delete this Client? Y/N? ";
		cin >> Sure;

		if (toupper(Sure) == 'Y')
		{
			MarkClientbyAcountNumber(AcountNumber, vClientData);
			LoadFromVectorToFile(ClientFileName, vClientData);
			cout << "Client Deleted Successfully\n";
		}


	}
	else
	{
		cout << "\n\nClient is not found\n\n";
	}
}
void DeleteClient()
{
	Screen("Delete Client Screen");
	vector <stClient>vClientData = LoadDataFromFile(ClientFileName);
	string AcountNumber = ReadAcountNumer();
	HowTowWorkDeleteClient(AcountNumber, vClientData);
}
stClient NewData(string AcountNumber)
{
	stClient ClientData;

	ClientData.AccountNumber = AcountNumber;

	cout << "Enter Pin Code: ";
	getline(cin >> ws, ClientData.PinCode);

	cout << "Enter Name: ";
	getline(cin, ClientData.Name);

	cout << "Enter Phone: ";
	getline(cin, ClientData.Phone);

	cout << "Enter AcountBalance: ";
	cin >> ClientData.AccountBalance;

	return ClientData;

}
void UpdateData(string AcountNumber, vector <stClient>& vClientData)
{
	for (stClient& C : vClientData)
	{
		if (C.AccountNumber == AcountNumber)
		{
			C = NewData(AcountNumber);
			break;
		}
	}


}
void HowToWorkUpdateClient(string AcountNumber, vector<stClient>& vClientData)
{


	char Sure = 'Y';
	stClient Client;

	if (FindClient(AcountNumber, vClientData, Client))
	{
		PrintClientCard(Client);
		cout << "Are you sure you want Update this Client? Y/N? ";
		cin >> Sure;

		if (toupper(Sure) == 'Y')
		{
			UpdateData(AcountNumber, vClientData);
			LoadFromVectorToFile(ClientFileName, vClientData);
			cout << "Client Updatede Successfully\n";
		}


	}
	else
	{
		cout << "\n\nClient is not found\n\n";
	}
}
void UpdateClient()
{
	Screen("Update Client Info Screen");
	vector <stClient>vClientData = LoadDataFromFile(ClientFileName);
	string AcountNumber = ReadAcountNumer();
	HowToWorkUpdateClient(AcountNumber, vClientData);


}
void HowToSearchClient(string AcountNumber, vector <stClient>vClientData)
{
	stClient Client;

	if (FindClient(AcountNumber, vClientData, Client))
	{
		PrintClientCard(Client);
	}
	else
	{
		cout << "\n\nClient is not found\n\n";
	}
}
void SearchClient()
{

	Screen("Find Client Screen");
	vector <stClient>vClientData = LoadDataFromFile(ClientFileName);
	string AcountNumber = ReadAcountNumer();
	HowToSearchClient(AcountNumber, vClientData);
}
void TransctionMenuScreen();
void GetTransctionSereen()
{
	cout << "Press any key to go back to Main Transction Menue... ";
	system("pause>0");
	TransctionMenuScreen();
}
bool DepostBalanceToClientByAcountNumber(vector<stClient> vClientData, double AddDepost, stClient Client)
{


	char Sure = 'Y';
	cout << "\n\nAre you sure you want preform this transanction? Y/N? ";
	cin >> Sure;

	if (toupper(Sure) == 'Y')
	{


		Client.AccountBalance += AddDepost;
		for (stClient& C : vClientData)
		{
			if (C.AccountNumber == Client.AccountNumber)
			{
				C.AccountBalance = Client.AccountBalance;
				LoadFromVectorToFile(ClientFileName, vClientData);
				cout << "\n\nDone Successfuly. New balance is: " << Client.AccountBalance << endl;
				return true;

			}
		}



	}

	return false;
}
void AddDepost()
{
	Screen("Depost Screen");
	string AcountNumber = ReadAcountNumer();
	vector<stClient>vClientData = LoadDataFromFile(ClientFileName);


	stClient Client;
	double AddDepost = 0.0;

	while (!FindClient(AcountNumber, vClientData, Client))
	{
		cout << "\n\nClient with [" << AcountNumber << "] does not exist\n\n";

		AcountNumber = ReadAcountNumer();

	}

	PrintClientCard(Client);

	cout << "Please Enter Depost amount? ";
	cin >> AddDepost;

	DepostBalanceToClientByAcountNumber(vClientData, AddDepost, Client);

}
void WithDraw()
{
	Screen("WithDraw Screen");
	string AcountNumber = ReadAcountNumer();
	vector<stClient>vClientData = LoadDataFromFile(ClientFileName);


	stClient Client;
	double amount = 0.0;

	while (!FindClient(AcountNumber, vClientData, Client))
	{
		cout << "\n\nClient with [" << AcountNumber << "] does not exist\n\n";

		AcountNumber = ReadAcountNumer();

	}

	PrintClientCard(Client);

	cout << "Please Enter WithDraw amount? ";
	cin >> amount;

	while (amount > Client.AccountBalance)
	{
		cout << "Amount Exceed the balance, you can withdraw up: " << Client.AccountBalance << endl;
		cout << "Please enter anthor amount? ";
		cin >> amount;
	}

	DepostBalanceToClientByAcountNumber(vClientData, amount * -1, Client);
}
void HeaderOfBalancesList(short Num)
{
	cout << "\n\t\t\t\t\t\t Balances List (" << Num << ") Client(s).";

	cout << "\n_______________________________________________________";
	cout << "_______________________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(46) << "Client Name";
	cout << "| " << left << setw(12) << "Account Balance";
	cout << "\n_______________________________________________________";
	cout << "_______________________________________________________\n" << endl;
}
void PrintClientDataBalance(stClient vClientData)
{


	cout << "| " << left << setw(15) << vClientData.AccountNumber;
	cout << "| " << left << setw(46) << vClientData.Name;
	cout << "| " << left << setw(12) << vClientData.AccountBalance << "\n";



}
double GetTotalBalances(vector <stClient>vClientData)
{
	double SumTotalBalances = 0.0;
	if (vClientData.size() == 0)
	{
		cout << "\nNot Found Clients\n";
	}
	else
	{
		for (stClient& C : vClientData)
		{
			SumTotalBalances += C.AccountBalance;
			PrintClientDataBalance(C);
		}
		cout << endl;
		cout << "\n_______________________________________________________";
		cout << "_______________________________________________________\n" << endl;
	}

	return SumTotalBalances;
}
void TotalBalances()
{
	vector <stClient>vClientData = LoadDataFromFile(ClientFileName);
	HeaderOfBalancesList(vClientData.size());
	cout << "\t\t\t\t\tTotal Balances= " << GetTotalBalances(vClientData) << endl << endl;

}
void PreformTransctionMenueOption(enTransction Transction)
{
	switch (Transction)
	{
	case Depost:
		system("cls");
		AddDepost();
		GetTransctionSereen();
		break;
	case Withdraw:
		system("cls");
		WithDraw();
		GetTransctionSereen();
		break;
	case TotalBalance:
		system("cls");
		TotalBalances();
		GetTransctionSereen();
		break;
	case MainMenue:
		MainMenuScreen();
		break;

	}
}
enTransction TransctionChoice()
{
	short Num;
	do
	{
		cout << "Choose what do you want to do? [1 to 4]? ";
		cin >> Num;
	} while (Num < 1 || Num>4);

	return (enTransction)Num;
}
void TransctionMenuScreen()
{

	system("cls");
	cout << "===========================================\n";
	cout << "\t\tTransction Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Depost.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balance.\n";
	cout << "\t[4] Manin Menue.\n";
	cout << "===========================================\n";

	PreformTransctionMenueOption(TransctionChoice());

}
void ProgramEnd()
{
	Screen("Program End :-)");


}
void PreformMainMenuOption(enChooce yourChoice)
{
	switch (yourChoice)
	{
	case enChooce::Show:
		system("cls");
		ShowAllClients();
		GetMenuSereen();
		break;
	case enChooce::Add:
		system("cls");
		AddNewClients();
		GetMenuSereen();
		break;
	case enChooce::Delete:
		system("cls");
		DeleteClient();
		GetMenuSereen();
		break;
	case enChooce::Update:
		system("cls");
		UpdateClient();
		GetMenuSereen();
		break;
	case enChooce::Find:
		system("cls");
		SearchClient();
		GetMenuSereen();
		break;
	case enChooce::Transaction:
		system("cls");
		TransctionMenuScreen();
		break;
	case enChooce::Exit:
		system("cls");
		ProgramEnd();
		break;
	}
}

enChooce YourChoice()
{
	short Num;
	do
	{
		cout << "Choose what do you want to do? [1 to 7]? ";
		cin >> Num;
	} while (Num < 1 || Num>7);

	return (enChooce)Num;
}

void MainMenuScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Exit.\n";
	cout << "===========================================\n";

	PreformMainMenuOption(YourChoice());
}

int main() {

	MainMenuScreen();


	system("pause>0");
	return 0;
}