
#include<iostream>
#include<iomanip>
#include<vector>
#include<string>
#include<fstream>
#include<conio.h>

using namespace std;

const string FileName1 = "ClientsRecords.txt";
const string FileName2 = "UsersRecords.txt";

enum EnMainMenuPermission
{
	All = -1, eShowClientList = 1, eAddNewClient = 2, eDeleteClient = 4, eUpdateClientInfo = 8,
	eFindClient = 16, eTransaction = 32, eManageUsers = 64
};
enum enMainMenuChooses
{
	ShowClientList = 1, AddNewClient = 2, DeleteClient = 3,
	UpdateClientInfo = 4, FindClient = 5, Transaction = 6, ManageUsers = 7, Logout = 8
};
enum enTransactionMenuChooses
{
	Deposit = 1, Withdraw = 2, TotalBalances = 3, MainMenu = 4
};
enum enManageUsersMenuChooses
{
	ListUsers = 1, AddNewUser = 2, DeleteUser = 3, eUpdateUser = 4, FindUser = 5,
	MainMenue = 6
};
struct StClientInfo
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkClient = false;
};
struct StUserInfo
{
	string Username;
	string Password;
	int Permissions;
	bool MarkUser = false;
};
bool IsUserFound(vector <StUserInfo> vUsersInfo, StUserInfo UserInfo, StUserInfo& UserAdmin)
{
	for (StUserInfo User : vUsersInfo)
	{
		if (User.Username == UserInfo.Username)
		{
			if (User.Password == UserInfo.Password)
			{
				UserAdmin = User;
				return true;
			}
		}
	}
	return 0;
}
StUserInfo CurrentUser;
void PrintMainMenuScreen();
void PrintTransactionMenuScreen();
void CheckInfoToLogin();
void PrintManageUsersMenuScreen();
bool CheckAccessTpGivePermission(EnMainMenuPermission Permission);
void ShowAccessDeniedMessage()
{
	cout << "\n------------------------------------\n";
	cout << "Access Denied, \nYou don't Have Permission To Do this, \nPlease Contact Your Admin.";
	cout << "\n------------------------------------\n";
}
int ReadNumber(string Massage)
{
	int Number;
	cout << Massage;
	cin >> Number;
	return Number;
}

vector<string> SplitString(string Line, string Delim)
{
	int Position = 0;
	string Word = "";
	vector<string> vString;
	while ((Position = Line.find(Delim)) != std::string::npos)
	{
		Word = Line.substr(0, Position);
		if (Word != "")
		{
			vString.push_back(Word);
		}
		Line.erase(0, Position + Delim.length());
	}
	if (Line != "")
	{
		vString.push_back(Line);
	}
	return vString;
}
StClientInfo ConvertLineToRecord(string Line, string Separator = "#//#")
{
	StClientInfo Record;
	vector <string> vStrings;
	vStrings = SplitString(Line, Separator);

	Record.AccountNumber = vStrings[0];
	Record.PinCode = vStrings[1];
	Record.Name = vStrings[2];
	Record.Phone = vStrings[3];
	Record.AccountBalance = stod(vStrings[4]);

	return Record;
}
vector <StClientInfo> SaveClientDataFromFile(string FileName)
{
	fstream MyFile;
	vector <StClientInfo> vClients;
	StClientInfo ClientData;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			ClientData = ConvertLineToRecord(Line);
			vClients.push_back(ClientData);
		}
		MyFile.close();
	}
	return vClients;
}
void PrintClient(StClientInfo Records)
{
	cout << "| " << setw(20) << left << Records.AccountNumber << "| " << setw(10) << left << Records.PinCode
		<< "| " << setw(30) << left << Records.Name << "| " << setw(15) << left << Records.Phone
		<< "| " << setw(15) << left << Records.AccountBalance << endl;
}
void PrintInfoOfClientsList(vector <StClientInfo> vClients)
{
	cout << "\t\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)\n";
	cout << "------------------------------------------------------------------------------------------------------------------------\n";
	cout << "| " << setw(20) << left << "Account Number"
		<< "| " << setw(10) << left << "Pin code" << "| " << setw(30) << left << "Name"
		<< "| " << setw(15) << left << "Phone" << "| " << setw(15) << left << "Account balance";
	cout << "\n------------------------------------------------------------------------------------------------------------------------\n";
	for (StClientInfo C : vClients)
	{
		PrintClient(C);
	}
}
void PrintClientsList()
{
	if (!CheckAccessTpGivePermission(EnMainMenuPermission::eShowClientList))
	{
		ShowAccessDeniedMessage();
		return;
	}
	vector <StClientInfo> vClients;
	vClients = SaveClientDataFromFile(FileName1);

	PrintInfoOfClientsList(vClients);

	if (vClients.size() == 0)
	{
		cout << "\t\t\t\tNo Client available in the System!";
	}

}

bool IsAccountNumberFound(string AccountNumber, vector <StClientInfo> vClients)
{

	StClientInfo Client;
	vClients = SaveClientDataFromFile(FileName1);

	for (StClientInfo& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			return true;
		}
	}

	return false;
}
string ReadAccountNumber()
{
	string AccountNumber;
	cout << "Please Enter Account Number? ";
	cin >> AccountNumber;


	return AccountNumber;
}

string FoundAccountNumberNonRepetitive(string& AccountNumber, vector <StClientInfo> vClients)
{

	while (IsAccountNumberFound(AccountNumber, vClients))
	{
		cout << "Client With [" << AccountNumber << "] already exist.\n\nEnter another account number? ";
		cin >> AccountNumber;
	}
	return AccountNumber;
}
StClientInfo ReadNewClientData(string AccountNumber)
{
	StClientInfo Client;
	Client.AccountNumber = AccountNumber;
	cout << "\nEnter Pin Code? ";
	getline(cin >> ws, Client.PinCode);
	cout << "\nEnter Name? ";
	getline(cin, Client.Name);
	cout << "\nEnter Phone? ";
	getline(cin, Client.Phone);
	cout << "\nEnter Account Balance? ";
	cin >> Client.AccountBalance;
	return Client;
}

string ConvertRecordToLine(StClientInfo Client, string Separator = "#//#")
{
	string Line = "";

	Line += Client.AccountNumber + Separator;
	Line += Client.PinCode + Separator;
	Line += Client.Name + Separator;
	Line += Client.Phone + Separator;
	Line += to_string(Client.AccountBalance);

	return Line;
}
vector<StClientInfo> LoadClientsDateToFile(vector <StClientInfo> vClients, string FileName)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);
	if (MyFile.is_open())
	{
		string Line;
		for (StClientInfo C : vClients)
		{
			if (C.MarkClient == false)
			{
				Line = ConvertRecordToLine(C);
				MyFile << Line << endl;
			}
		}
	}
	return vClients;
}

void PrintAddNewClientScreen()
{
	if (!CheckAccessTpGivePermission(EnMainMenuPermission::eAddNewClient))
	{
		ShowAccessDeniedMessage();
		return;
	}
	char AddMore = 'n';
	do
	{
		system("cls");
		StClientInfo Client;
		vector <StClientInfo> vClients;
		vClients = SaveClientDataFromFile(FileName1);
		string AccountNumber;
		cout << "------------------------------------------------------\n";
		cout << "\t\t Add New Clients Screen\n";
		cout << "------------------------------------------------------\n";
		cout << "Adding New Client: \n\n";
		AccountNumber = ReadAccountNumber();
		AccountNumber = FoundAccountNumberNonRepetitive(AccountNumber, vClients);

		Client = ReadNewClientData(AccountNumber);
		vClients.push_back(Client);

		vClients = LoadClientsDateToFile(vClients, FileName1);

		cout << "\nClient Added Successfully, do you want to add more client? y/n? ";
		cin >> AddMore;
	} while (tolower(AddMore) == 'y');

}

void GoBackToMainMenu()
{
	cout << "\n\nPress any key to return to main Menu...";
	system("pause>0");
	PrintMainMenuScreen();
}
bool MarkClientForClient(string AccountNumber, StClientInfo& Client, vector <StClientInfo>& Clients)
{
	for (StClientInfo& C : Clients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			C.MarkClient = true;
			return true;
		}
	}
	return false;
}
void PrintClientCard(StClientInfo Client)
{
	cout << "The following are the Client details:\n";
	cout << "---------------------------------------\n";
	cout << "Account Number: " << Client.AccountNumber << endl;
	cout << "Pin Code: " << Client.PinCode << endl;
	cout << "Account Name: " << Client.Name << endl;
	cout << "Account Phone: " << Client.Phone << endl;
	cout << "Account Balance: " << Client.AccountBalance << endl;
	cout << "---------------------------------------\n";

}

void GoToBackToTransactionMenu()
{
	cout << "\n\nPress any key to return to Transaction Menu...";
	system("pause>0");
	PrintTransactionMenuScreen();
}
string AccountNumberExists(string AccountNumber, vector <StClientInfo> vClients)
{
	while (!IsAccountNumberFound(AccountNumber, vClients))
	{
		cout << "Client With [" << AccountNumber << "] Not exist.\n\nEnter another account number? ";
		cin >> AccountNumber;
	}
	return AccountNumber;
}
char ToDoubleCheck(string Massage)
{
	char Answer;
	cout << Massage;
	cin >> Answer;
	return Answer;
}
void PrintDeleteClientScreen()
{
	if (!CheckAccessTpGivePermission(EnMainMenuPermission::eDeleteClient))
	{
		ShowAccessDeniedMessage();
		return;
	}
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";
	cout << "\t\tDelete Client Screen\n";
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";

	string AccountNumber = ReadAccountNumber();
	vector <StClientInfo> vClients;
	StClientInfo Client;
	vClients = SaveClientDataFromFile(FileName1);

	if (!IsAccountNumberFound(AccountNumber, vClients))
	{
		cout << "Client with Account Number (" << AccountNumber << ") is Not Found!";

		GoBackToMainMenu();
	}

	MarkClientForClient(AccountNumber, Client, vClients);

	PrintClientCard(Client);

	if (tolower(ToDoubleCheck("\n\nAre you sure you want delete this client? y/n? ")) == 'y')
	{
		LoadClientsDateToFile(vClients, FileName1);
		cout << "\n\nClient Deleted Successfully.\n";
	}
}
void UpdateClientData(string AccountNumber, vector <StClientInfo>& vClients)
{
	for (StClientInfo& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			cout << "\nEnter PinCode: ";
			getline(cin >> ws, C.PinCode);
			cout << "\nEnter Name: ";
			getline(cin, C.Name);
			cout << "\nEnter Phone: ";
			getline(cin, C.Phone);
			cout << "\nEnter Account Balance: ";
			cin >> C.AccountBalance;
			cout << "\n\nClient Updated Successfully";
		}
	}

}
StClientInfo ReturnClientByAccountNumber(string AccountNumber, vector <StClientInfo> vClients)
{
	for (StClientInfo C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			return C;
		}
	}
}
void PrintUpdateClientScreen()
{
	if (!CheckAccessTpGivePermission(EnMainMenuPermission::eUpdateClientInfo))
	{
		ShowAccessDeniedMessage();
		return;
	}
	StClientInfo Client;
	vector <StClientInfo> vClients;
	vClients = SaveClientDataFromFile(FileName1);
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";
	cout << "\t\tUpdate Client Info Screen\n";
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";
	string AccountNumber = ReadAccountNumber();
	AccountNumber = AccountNumberExists(AccountNumber, vClients);

	Client = ReturnClientByAccountNumber(AccountNumber, vClients);
	PrintClientCard(Client);

	if (ToDoubleCheck("\n\nAre you sure you want update this client? y/n? ") == 'y')
	{
		UpdateClientData(AccountNumber, vClients);
	}
	LoadClientsDateToFile(vClients, FileName1);
}
void PrintFindClientScreen()
{
	if (!CheckAccessTpGivePermission(EnMainMenuPermission::eFindClient))
	{
		ShowAccessDeniedMessage();
		return;
	}
	vector <StClientInfo> vClients;
	StClientInfo Client;
	vClients = SaveClientDataFromFile(FileName1);

	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";
	cout << "\t\tFind Client Screen\n";
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";

	string AccountNumber = ReadAccountNumber();
	AccountNumber = AccountNumberExists(AccountNumber, vClients);
	Client = ReturnClientByAccountNumber(AccountNumber, vClients);

	PrintClientCard(Client);

}

void AddDepositToAccount(StClientInfo Client, vector <StClientInfo>& vClients)
{
	int Deposit = ReadNumber("\n\nPlease enter deposit amount? ");

	if (tolower(ToDoubleCheck("\nAra you sure you want perform this transaction? y/n? ")) == 'y')
	{
		for (StClientInfo& C : vClients)
		{
			if (C.AccountNumber == Client.AccountNumber)
			{
				C.AccountBalance += Deposit;
				cout << "Done Successfully New Balance = " << C.AccountBalance;
			}
		}

	}
}
void PrintDepositScreen()
{
	StClientInfo Client;
	vector<StClientInfo> vClients;
	vClients = SaveClientDataFromFile(FileName1);
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";
	cout << "\t\t Deposit Screen\n";
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";
	string AccountNumber = ReadAccountNumber();
	AccountNumber = AccountNumberExists(AccountNumber, vClients);

	Client = ReturnClientByAccountNumber(AccountNumber, vClients);
	PrintClientCard(Client);

	AddDepositToAccount(Client, vClients);
	LoadClientsDateToFile(vClients, FileName1);
}
void PrintSummaryInfoForClient(StClientInfo Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber << "| " << setw(30) << left << Client.Name << "| " << setw(10)
		<< left << Client.AccountBalance << endl;
}
double SumBalances(vector <StClientInfo> vClients)
{
	double TotalBalances = 0;
	for (StClientInfo C : vClients)
	{
		TotalBalances += C.AccountBalance;
	}
	return TotalBalances;
}
int ReturnAccountBalanceEnoughToWithdraw(StClientInfo Client, int Withdraw)
{
	if (Withdraw > Client.AccountBalance)
	{
		cout << "Amount Exceeds the balance, You can Withdraw up to : " << Client.AccountBalance;
		cout << "Please Enter another amount? ";
		cin >> Withdraw;

	}
	return Withdraw;
}
vector <StClientInfo> WithdrawAmount(StClientInfo Client, vector <StClientInfo> vClients)
{
	int Withdraw = ReadNumber("\n\nPlease enter Withdraw amount? ");



	for (StClientInfo& C : vClients)
	{
		if (C.AccountNumber == Client.AccountNumber)
		{
			Withdraw = ReturnAccountBalanceEnoughToWithdraw(C, Withdraw);

			if (tolower(ToDoubleCheck("\nAra you sure you want perform this transaction? y/n? ")) == 'y')
			{
				C.AccountBalance -= Withdraw;
				cout << "\nDone Successfully New Balance = " << C.AccountBalance;
			}
		}
	}
	return vClients;
}

void PrintWithdrawScreen()
{
	vector <StClientInfo> vClients;
	vClients = SaveClientDataFromFile(FileName1);
	StClientInfo Client;
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";
	cout << "\t\t Withdraw Screen\n";
	cout << "- - - - - - - - - - - - - - - - - - - - - - - - - - - \n";

	string AccountNumber = ReadAccountNumber();
	AccountNumber = AccountNumberExists(AccountNumber, vClients);

	Client = ReturnClientByAccountNumber(AccountNumber, vClients);
	PrintClientCard(Client);

	vClients = WithdrawAmount(Client, vClients);
	LoadClientsDateToFile(vClients, FileName1);
}
void PrintSummaryOfClientBalancesList(vector <StClientInfo> vClients)
{
	cout << "\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s)\n";
	cout << "------------------------------------------------------------------------------------------------------\n";
	cout << "| " << setw(15) << left << "Account Number " << "| " << setw(30) << left << "Name " << "| "
		<< setw(10) << left << "Account Balance " << endl;
	cout << "------------------------------------------------------------------------------------------------------\n";
	for (StClientInfo C : vClients)
	{
		PrintSummaryInfoForClient(C);
	}
	cout << "------------------------------------------------------------------------------------------------------\n";


}
bool ToDoubleClick(string Massage)
{
	char Answer;
	cout << Massage;
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		return true;
	}
	return false;
}
StUserInfo ConvertUsersLineToRecords(string Line, string Separator = "#//#")
{
	StUserInfo UserInfo;
	vector <string> vUsersRecord = SplitString(Line, Separator);

	UserInfo.Username = vUsersRecord[0];
	UserInfo.Password = vUsersRecord[1];
	UserInfo.Permissions = stoi(vUsersRecord[2]);
	return UserInfo;
}
vector <StUserInfo> SaveDateUserFromFile(string FileName)
{
	vector <StUserInfo> RecordsOfUsers;
	StUserInfo UserInfo;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			UserInfo = ConvertUsersLineToRecords(Line);
			RecordsOfUsers.push_back(UserInfo);
		}
		MyFile.close();
	}
	return RecordsOfUsers;
}

void PrintUserInfo(StUserInfo User)
{
	cout << "\nThe Following are the client detail: \n";
	cout << "-------------------------------------------\n";
	cout << "Username: " << User.Username << endl;
	cout << "Password: " << User.Password << endl;
	cout << "Permission: " << User.Permissions << endl;
	cout << "-------------------------------------------\n";
}
bool FindUserByUserName(vector <StUserInfo> vUsersInfo, string UserName, StUserInfo& User)
{
	for (StUserInfo U : vUsersInfo)
	{
		if (U.Username == UserName)
		{
			User = U;
			return true;
		}
	}
	return false;
}
void ReadUsernamesFoundAndGetIt(vector <StUserInfo> vUsersInfo, StUserInfo& User)
{
	cout << "Please Enter Username? ";
	cin >> User.Username;
	while (!FindUserByUserName(vUsersInfo, User.Username, User))
	{
		cout << "UserName [" << User.Username << "] Not Found,Enter another UserName? ";
		cin >> User.Username;
	}
}
void GoBackToManageUsersMenuMenu()
{
	cout << "Press any key to go back to Manage Users menu.";
	system("Pause>0");

	PrintManageUsersMenuScreen();
}
string ConvertRecordsOfUSerToLine(StUserInfo UserInfo, string Separator = "#//#")
{
	string Line = "";

	Line += UserInfo.Username + Separator;
	Line += UserInfo.Password + Separator;
	Line += to_string(UserInfo.Permissions);

	return Line;
}
vector <StUserInfo>SaveUsersToFile(string FileName, vector <StUserInfo> vUsersInfo)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		string Line;
		for (StUserInfo UserInfo : vUsersInfo)
		{
			if (UserInfo.MarkUser == false)
			{
				Line = ConvertRecordsOfUSerToLine(UserInfo);
				MyFile << Line << endl;
			}
		}

		MyFile.close();
	}
	return vUsersInfo;
}

void MarkUserToDeleteOrUpdate(vector<StUserInfo>& vUsersInfo, StUserInfo& User)
{
	ReadUsernamesFoundAndGetIt(vUsersInfo, User);

	for (StUserInfo& U : vUsersInfo)
	{
		if (User.Username == U.Username)
		{
			U.MarkUser = true;
		}
	}
}

void DeleteUserScreen()
{

	vector<StUserInfo> vUsersInfo = SaveDateUserFromFile(FileName2);
	StUserInfo User;
	cout << "---------------------------------------------\n";
	cout << "\t\tDelete Users Screen\n";
	cout << "---------------------------------------------\n";

	MarkUserToDeleteOrUpdate(vUsersInfo, User);
	if (User.Username == "Salah")
	{
		cout << "\nThis User Can't Delete Him.\n";
		GoBackToManageUsersMenuMenu();
		return;
	}

	PrintUserInfo(User);

	if (ToDoubleClick("\n\nAre You sure you want delete this user? y/n? "))
	{
		SaveUsersToFile(FileName2, vUsersInfo);
		cout << "\nUser Delete Successfully.\n";
	}
	GoBackToManageUsersMenuMenu();
}

void PrintFindUserScreen()
{
	StUserInfo User;
	vector <StUserInfo> vUsersInfo = SaveDateUserFromFile(FileName2);
	cout << "----------------------------------\n";
	cout << "\t\tFind User Screen\n";
	cout << "----------------------------------\n";


	ReadUsernamesFoundAndGetIt(vUsersInfo, User);
	PrintUserInfo(User);


	GoBackToManageUsersMenuMenu();
}
void PrintTotalBalanceScreen()
{
	vector <StClientInfo> vClients;
	vClients = SaveClientDataFromFile(FileName1);

	PrintSummaryOfClientBalancesList(vClients);

	cout << "\t\t\t\tTotalBalances = " << SumBalances(vClients) << endl;

	if (vClients.size() == 0)
	{
		cout << "\t\t\t\tNo Client available in the System!";
	}


}

void TransactionMenu(enTransactionMenuChooses Choose)
{
	switch (Choose)
	{
	case enTransactionMenuChooses::Deposit:
	{
		system("cls");
		PrintDepositScreen();
		GoToBackToTransactionMenu();
		break;
	}
	case enTransactionMenuChooses::TotalBalances:
	{
		system("cls");
		PrintTotalBalanceScreen();
		GoToBackToTransactionMenu();
		break;
	}
	case enTransactionMenuChooses::Withdraw:
	{
		system("cls");
		PrintWithdrawScreen();
		GoToBackToTransactionMenu();
		break;
	}
	case enTransactionMenuChooses::MainMenu:
	{
		system("cls");
		PrintMainMenuScreen();
		break;
	}
	}
}



StUserInfo ReadUserInfoToLogin()
{
	StUserInfo UserInfo;
	cout << "Enter Username? ";
	getline(cin >> ws, UserInfo.Username);
	cout << "\nEnter Password? ";
	getline(cin, UserInfo.Password);
	return UserInfo;
}
void PrintManageUsersMenuScreen();

bool IsUserNameFound(vector<StUserInfo> vUsersInfo, StUserInfo UserInfo)
{
	for (StUserInfo User : vUsersInfo)
	{
		if (UserInfo.Username == User.Username)
		{
			return true;
		}
	}
	return false;
}
int GetPermissionForUsers()
{
	int Permission = 0;
	if (ToDoubleClick("\n\nDo You want to give full access? y/n? "))
	{
		return -1;
	}
	else
	{
		cout << "Do you want to give access to : \n";
		if (ToDoubleClick("\nShow Client List? y/n? "))
		{
			Permission += EnMainMenuPermission::eShowClientList;
		}
		if (ToDoubleClick("\nAdd New Client? y/n? "))
		{
			Permission += EnMainMenuPermission::eAddNewClient;
		}
		if (ToDoubleClick("\nDelete Client? y/n? "))
		{
			Permission += EnMainMenuPermission::eDeleteClient;
		}
		if (ToDoubleClick("\nUpdate Client? y/n? "))
		{
			Permission += EnMainMenuPermission::eUpdateClientInfo;
		}
		if (ToDoubleClick("\nFind Client? y/n? "))
		{
			Permission += EnMainMenuPermission::eFindClient;
		}
		if (ToDoubleClick("\nTransaction? y/n? "))
		{
			Permission += EnMainMenuPermission::eTransaction;
		}
		if (ToDoubleClick("\nManage Users? y/n? "))
		{
			Permission += EnMainMenuPermission::eManageUsers;
		}
	}
	if (Permission == 127)
	{
		return -1;
	}
	return Permission;
}
void UpdateUser(vector <StUserInfo>& vUsersInfo, StUserInfo UserInfo)
{
	for (StUserInfo& User : vUsersInfo)
	{
		if (User.Username == UserInfo.Username)
		{
			cout << "Enter Password? ";
			cin >> User.Password;
			User.Permissions = GetPermissionForUsers();
			return;
		}
	}
}
void UpdateUserScreen()
{
	vector <StUserInfo> vUsersInfo = SaveDateUserFromFile(FileName2);
	StUserInfo User;
	cout << "---------------------------------------------------\n";
	cout << "\t\tUpdate Users Screen\n";
	cout << "---------------------------------------------------\n";

	ReadUsernamesFoundAndGetIt(vUsersInfo, User);
	PrintUserInfo(User);

	if (ToDoubleClick("Are you sure you want update this User? y/n? "))
	{
		UpdateUser(vUsersInfo, User);
		vUsersInfo = SaveUsersToFile(FileName2, vUsersInfo);
		cout << "\nUser update successfully\n";
	}
	GoBackToManageUsersMenuMenu();
}
bool CheckAccessTpGivePermission(EnMainMenuPermission Permission)
{
	if (Permission == EnMainMenuPermission::All)
		return true;
	if (Permission & CurrentUser.Permissions)
		return true;
	else
		return false;
}
vector<StUserInfo> ReturnUsersNotFound(vector<StUserInfo> vUsersInfo)
{
	StUserInfo UserInfo;
	cout << "Adding New User:\n\n";
	cout << "Enter Username? ";
	cin >> UserInfo.Username;
	if (IsUserNameFound(vUsersInfo, UserInfo))
	{
		while (true)
		{
			cout << "\nUser with [" << UserInfo.Username << "] already exist, Enter another username? ";
			cin >> UserInfo.Username;
			if (IsUserNameFound(vUsersInfo, UserInfo))
			{
				continue;
			}
			else
			{
				cout << "Enter Password? ";
				cin >> UserInfo.Password;
				UserInfo.Permissions = GetPermissionForUsers();
				vUsersInfo.push_back(UserInfo);
				break;
			}
		}
	}
	else
	{
		cout << "Enter Password? ";
		cin >> UserInfo.Password;
		UserInfo.Permissions = GetPermissionForUsers();
		vUsersInfo.push_back(UserInfo);
	}
	return vUsersInfo;
}
void PrintAddUsersScreen()
{
	StUserInfo UserInfo;
	vector<StUserInfo> vUsersInfo = SaveDateUserFromFile(FileName2);
	cout << "---------------------------------------\n";
	cout << "\t Add New User Screen\n";
	cout << "---------------------------------------\n";


	vUsersInfo = ReturnUsersNotFound(vUsersInfo);
	vUsersInfo = SaveUsersToFile(FileName2, vUsersInfo);

	cout << "User Added Successfully, ";
	while (ToDoubleClick("do you want to Add more users? y/n? "))
	{
		vUsersInfo = ReturnUsersNotFound(vUsersInfo);
		SaveUsersToFile(FileName2, vUsersInfo);
	}

	GoBackToManageUsersMenuMenu();
}


void PrintInfoForUser(vector <StUserInfo> vUsersData)
{
	for (StUserInfo UserInfo : vUsersData)
	{
		cout << "| " << setw(25) << left << UserInfo.Username << "| " << setw(15)
			<< left << UserInfo.Password << "| " << setw(15)
			<< left << UserInfo.Permissions << endl;
	}
}
void PrintUsersListMenu()
{
	vector <StUserInfo> vUsersData;
	vUsersData = SaveDateUserFromFile(FileName2);

	cout << "\t\t\t\tUsers List (" << vUsersData.size() << ") user(s).\n";
	cout << "-------------------------------------------------------------------\n";
	cout << "| " << setw(25) << left << "User Name" << "| " << setw(15) << left << "Password" << "| "
		<< setw(15) << left << "Permissions" << endl;
	cout << "-------------------------------------------------------------------\n";
	if (vUsersData.size() == 0)
	{
		cout << "\t\t\tNo Users available in the system!";
	}
	else
	{
		PrintInfoForUser(vUsersData);
		cout << "\n-------------------------------------------------------------------\n";
		cout << "\n\n\n\n\n";
	}
	GoBackToManageUsersMenuMenu();
}
void ManageUsersChooses(enManageUsersMenuChooses Chooses)
{
	switch (Chooses)
	{
	case enManageUsersMenuChooses::MainMenue:
	{
		system("cls");
		PrintMainMenuScreen();
		break;
	}
	case enManageUsersMenuChooses::ListUsers:
	{
		system("cls");
		PrintUsersListMenu();
		break;
	}
	case enManageUsersMenuChooses::AddNewUser:
	{
		system("cls");
		PrintAddUsersScreen();
		break;
	}
	case enManageUsersMenuChooses::FindUser:
	{
		system("cls");
		PrintFindUserScreen();
		break;
	}
	case enManageUsersMenuChooses::DeleteUser:
	{
		system("cls");
		DeleteUserScreen();
		break;
	}
	case enManageUsersMenuChooses::eUpdateUser:
	{
		system("cls");
		UpdateUserScreen();
		break;
	}
	}

}

void PrintHeadLoginScreen();
void CheckInfoToLogin()
{

	vector <StUserInfo> vUsersInfo = SaveDateUserFromFile(FileName2);
	StUserInfo UserInfo;
	PrintHeadLoginScreen();
	UserInfo = ReadUserInfoToLogin();

	while (!IsUserFound(vUsersInfo, UserInfo, CurrentUser))
	{
		system("cls");
		PrintHeadLoginScreen();
		cout << "Invalid Username/Password!\n";
		UserInfo = ReadUserInfoToLogin();
	}
	PrintMainMenuScreen();
}

void PrintHeadLoginScreen()
{
	system("cls");
	cout << "------------------------------------------------------\n";
	cout << "\t\t Login Screen\n";
	cout << "------------------------------------------------------\n";
}
void PrintManageUsersMenuScreen()
{
	if (!CheckAccessTpGivePermission(EnMainMenuPermission::eManageUsers))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenu();
		return;
	}
	system("cls");
	cout << "======================================================\n";
	cout << "\t\t Manage Users Menu Screen\n";
	cout << "======================================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New Users.\n";
	cout << "\t[3] Delete Users.\n";
	cout << "\t[4] Update Users.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menu.\n";
	cout << "======================================================\n";

	ManageUsersChooses(enManageUsersMenuChooses(ReadNumber("Choose What do you want to do ? [1 to 6] ? ")));
}
void MainMenuChooses(enMainMenuChooses Choose)
{
	switch (Choose)
	{
	case enMainMenuChooses::ShowClientList:
	{
		system("cls");
		PrintClientsList();
		GoBackToMainMenu();
		break;
	}
	case enMainMenuChooses::AddNewClient:
	{
		system("cls");
		PrintAddNewClientScreen();
		GoBackToMainMenu();
		break;
	}
	case enMainMenuChooses::DeleteClient:
	{
		system("cls");
		PrintDeleteClientScreen();
		GoBackToMainMenu();
		break;
	}
	case enMainMenuChooses::UpdateClientInfo:
	{
		system("cls");
		PrintUpdateClientScreen();
		GoBackToMainMenu();
		break;
	}
	case enMainMenuChooses::FindClient:
	{
		system("cls");
		PrintFindClientScreen();
		GoBackToMainMenu();
		break;
	}
	case enMainMenuChooses::Transaction:
	{
		system("cls");
		PrintTransactionMenuScreen();
	}
	case enMainMenuChooses::ManageUsers:
	{
		system("cls");
		PrintManageUsersMenuScreen();
		break;
	}
	case enMainMenuChooses::Logout:
	{
		system("cls");
		CheckInfoToLogin();
		break;
	}
	}
}


void PrintTransactionMenuScreen()
{
	if (!CheckAccessTpGivePermission(EnMainMenuPermission::eTransaction))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenu();
		return;
	}
	system("cls");
	cout << "======================================================\n";
	cout << "\t\t Transactions Menu Screen\n";
	cout << "======================================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menu.\n";
	cout << "======================================================\n";

	TransactionMenu(enTransactionMenuChooses(ReadNumber("Choose What do you want to do ? [1 to 4] ? ")));
}


void PrintMainMenuScreen()
{

	system("cls");
	cout << "======================================================\n";
	cout << "\t\t Main Menu screen\n";
	cout << "======================================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add new client.\n";
	cout << "\t[3] Delete client.\n";
	cout << "\t[4] Update client info.\n";
	cout << "\t[5] Find client.\n";
	cout << "\t[6] Transaction.\n";
	cout << "\t[7] Manage Users.\n";
	cout << "\t[8] Logout.\n";
	cout << "======================================================\n";


	MainMenuChooses(enMainMenuChooses(ReadNumber("Choose What do you want to do? [1 to 8]? ")));
}

int main()
{
	CheckInfoToLogin();

	system("pause>0");
}