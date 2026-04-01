#include <iostream>
#include <cstdio>
#include <algorithm>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>  // isupper|lawer, isdiget
#include <iomanip> // setw()
//#include <ctime>
#include "math.h";
using namespace std;
using namespace math;

struct  strUser
{
	string username;
	string password;
	string role;
	string phone;
	string status;
};
struct strbook {
	int id;
	string name;
	string category;
	int quantity;
	int price;
};

void Print_LibraryName() {
	cout << "\n========================================\n";
	cout << "          Welcome to Smart Library  \n";
	cout << "========================================\n\n";
}


bool chick_user(strUser inputuser, strUser& loogeduser)
{
	ifstream file("users.txt");

	if (!file.is_open()) {

		cout << "error file" << endl;

		return false;
	}

	strUser fileuser;

	while (file >> fileuser.username >> fileuser.password >> fileuser.role >> fileuser.status >> fileuser.phone)
	{
		if (inputuser.username == fileuser.username && inputuser.password == fileuser.password && fileuser.status == "active")
		{
			loogeduser = fileuser;
			file.close();
			return true;
		}
		else if (inputuser.status == "inactive")
		{
			cout << "This acount is suspended. Pleace contact mangement" << endl;
			return false;
		}
	}

	file.close();
	return false;
}

bool isvalunumber(strUser user)
{
	if (user.phone.length() != 9)
	{
		cout << "enter 9 number" << endl;
		return false;
	}

	for (char& p : user.phone)
	{
		if (!isdigit(p))
		{
			cout << "enter adiget number " << endl;
			return false;
		}
	}

	string prefix = user.phone.substr(0, 2);

	if (prefix == "77" || prefix == "78" || prefix == "71" || prefix == "73")
		return true;

	return false;
}

bool userExists(string username)
{
	ifstream file("users.txt");

	strUser u;

	while (file >> u.username >> u.password >> u.role)
	{
		if (u.username == username)
		{
			file.close();
			return true;
		}

	}

	file.close();
	return false;

}


void AddUserToFile()
{
	strUser newuser;

	do
	{
		newuser.username = readWord("Enter your new User_Name: ");

		if (userExists(newuser.username))
		{
			cout << "The User_Name already exists.Please try agine." << endl;
		}

		else
			break;
	} while (true);

	cout << "Enter The password: ";
	cin >> newuser.password;

	do
	{
		cout << "Enter the permissions (boss / employee)" << endl;
		cin >> newuser.role;

		if (newuser.role != "boss" && newuser.role != "employee")
		{
			cout << "The entry is incorrect Please write only (boss / employee) " << endl;
			cin >> newuser.role;
		}
		else
			break;
	} while (true);

	do
	{
		cout << "Enter status (active/inactive)" << endl;
		cin >> newuser.status;
	} while (newuser.status != "active" && newuser.status != "inactive");

	do
	{
		cout << "Pleace enter the phone number" << endl;
		cin >> newuser.phone;

	} while (!isvalunumber(newuser));

	ofstream file("users.txt", ios::app);

	file << newuser.username << " " << newuser.password << " " << newuser.role << " " << newuser.status
		<< " " << newuser.phone << endl;
	file.close();

	cout << "\n\n The user was added successfully.\n\n";

}


void deleteEmployee() {
	ifstream file("users.txt");
	ofstream temp("temp.txt", ios::out | ios::trunc);
	string username;

	if (!file.is_open() || !temp.is_open()) {
		cout << "error.\n";
		return;
	}

	cout << "Enter the username you want to delted: ";
	cin >> username;

	strUser u;
	bool found = false;

	while (file >> u.username >> u.password >> u.role >> u.status >> u.phone) {

		if (u.username == username && u.role == "employee") {
			found = true;
			continue;
		}

		temp << u.username << " "
			<< u.password << " "
			<< u.role << " " << u.status << " " << u.phone << endl;
	}

	file.close();
	temp.close();

	remove("users.txt");
	rename("temp.txt", "users.txt");

	if (found) {
		cout << "\n\n the operation was successful .\n";
	}
	else {
		cout << "\n\n Employee name not found or type not found (Manager).\n";
	}
}

void systemReports() {
	ifstream file("users.txt");

	if (!file.is_open()) {
		cout << "error.\n";
		return;
	}

	strUser u;
	int totalUsers = 0;
	int boss = 0;
	int employees = 0;

	cout << "\n===== System Reports =====\n";

	while (file >> u.username >> u.password >> u.role >> u.status >> u.phone) {
		totalUsers++;

		if (u.role == "boss")
			boss++;
		else if (u.role == "employee")
			employees++;

		cout << "- Username: " << u.username
			<< " | Role: " << u.role << endl;
	}

	file.close();

	cout << "\n----- Summary -----\n";
	cout << "Total Users   : " << totalUsers << endl;
	cout << "Managers      : " << boss << endl;
	cout << "Employees     : " << employees << endl;
	cout << "===========================\n";
}

void updateStatus() {
	string target; char choice; bool found = false;
	cout << "Employee name: ";
	cin >> target;

	ifstream file("users.txt");
	vector<strUser> users;
	strUser u;

	while (file >> u.username >> u.password >> u.role >> u.status >> u.phone) {
		if (u.username == target) {
			found = true;
			cout << "current situation : (" << u.status << ") .Do you want to convert it (y/n): ";
			cin >> choice;
			if (choice == 'y' || choice == 'Y') {
				u.status = (u.status == "active" ? "inactive" : "active");
				cout << "changed to : " << u.status << endl;
			}
		}
		users.push_back(u);
	}
	file.close();

	if (!found) { cout << "The employee could not be found!\n"; return; }

	ofstream out("users.txt");
	for (auto& usr : users)
		out << usr.username << " " << usr.password << " " << usr.role << " " << usr.status << " " << usr.phone << endl;
}

void manager_menu() {
	int choice;
	bool running = true;

	do {

		cout << "\n====================================" << endl;
		cout << "           MANAGER MENU             " << endl;
		cout << "====================================" << endl;
		cout << "1. Add New User" << endl;
		cout << "2. Delete User" << endl;
		cout << "3. View System Reports" << endl;
		cout << "4. Update Inventory" << endl;
		cout << "5. Logout" << endl;
		cout << "------------------------------------" << endl;

		cout << "Enter your choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			cout << "\n[Action] Navigating to Add User module..." << endl;
			AddUserToFile();

			break;
		case 2:
			cout << "\n[Action] Navigating to Delete User module..." << endl;
			deleteEmployee();
			break;
		case 3:
			cout << "\n[Action] Displaying system reports..." << endl;
			systemReports();
			break;
		case 4:
			cout << "\n[Action] Opening Update Status..." << endl;
			updateStatus();
			break;
		case 5:
			cout << "\nLogging out. Returning to Login screen..." << endl;
			running = false;
			break;
		default:
			cout << "\nInvalid choice! Please try again." << endl;
		}
	} while (running);
}

void addNewBook()
{
	ofstream file("books.txt", ios::app);

	strbook b;

	b.id = readPnumber("Enter Book Id:");

	b.name = readWord("Enter Book name:");

	b.category = readWord("Enter Book category (science/history/literature):");

	b.quantity = readPnumber("Enter Quantity:");

	b.price = readPnumber("Enter Book Price:");

	file << b.id << " " << b.name << " " << b.category << " " << b.quantity << " " << b.price << endl;

	file.close();
	cout << "Book added successfully" << endl;

}

void sellBook() {
	ifstream file("books.txt");
	ofstream temp("temp.txt");
	ofstream salesFile("sales.txt", ios::app);

	if (!file || !temp) {
		cout << "Error: Could not open files.\n";
		return;
	}

	int sellID, qtyToSell;
	bool found = false;
	strbook b;

	cout << "Enter Book ID: ";
	cin >> sellID;

	while (file >> b.id >> b.name >> b.category >> b.quantity >> b.price) {
		if (b.id == sellID) {
			found = true;
			cout << "Book: " << b.name << " | Available: " << b.quantity << " | Book Price: " << b.price << "$"
				<< "\nEnter quantity to sell: ";
			cin >> qtyToSell;

			if (qtyToSell > 0 && qtyToSell <= b.quantity) {
				b.quantity -= qtyToSell;
				int totalsell = qtyToSell * b.price;
				cout << "Done! Total Price: $" << totalsell << endl;
				if (salesFile.is_open())
				{
					salesFile << b.id << " " << b.name << " " << qtyToSell << " " << totalsell << endl;
				}
			}
			else {
				cout << "Invalid quantity or out of stock.\n";
			}
		}

		temp << b.id << " " << b.name << " " << b.category << " " << b.quantity << " " << b.price << endl;
	}

	file.close();
	temp.close();
	salesFile.close();

	if (found) {
		remove("books.txt");
		rename("temp.txt", "books.txt");
	}
	else {
		remove("temp.txt");
		cout << "Book not found.\n";
	}
}


void displayInventory() {
	ifstream file("books.txt");

	cout << "\nEnter category to display (science/ history/ literature or (type 'all' for all categories)): ";
	string select;
	cin >> select;

	strbook b;
	bool found = false;

	cout << "\nID | Name | Category | Quantity | Price\n";
	cout << "-------------------------------\n";

	while (file >> b.id >> b.name >> b.category >> b.quantity >> b.price) {
		if (select == "all" || b.category == select) {
			cout << b.id << " | " << b.name << " | "
				<< b.category << " | " << b.quantity << " | " << b.price << "$" << endl;
			found = true;
		}
	}

	if (!found)
		cout << "No books found in this category.\n";

	file.close();
}

void searchBook() {
	ifstream file("books.txt");
	if (!file.is_open()) {
		cout << "Cannot open books.txt. Please make sure the file exists.\n";
		return;
	}

	int searchID;
	cout << "Enter Book ID to search: ";
	cin >> searchID;

	strbook b;
	bool found = false;

	while (file >> b.id >> b.name >> b.category >> b.quantity >> b.price) {
		if (b.id == searchID) {
			cout << "\n===== Book Found =====\n";
			cout << "ID       : " << b.id << endl;
			cout << "Name     : " << b.name << endl;
			cout << "Category : " << b.category << endl;
			cout << "Quantity : " << b.quantity << endl;
			cout << "Price    : $" << b.price << endl;
			cout << "=====================\n";
			found = true;
			break;
		}
	}

	if (!found) {
		cout << "Book with ID " << searchID << " not found.\n";
	}

	file.close();
}

void printReport()
{
	ifstream file("sales.txt");
	strbook d;
	int total = 0;

	cout << left << setw(10) << "ID" << setw(20) << "Name" << setw(10) << "Qty" << setw(10) << "Price" << endl;
	cout << "--------------------------------------------------\n";

	while (file >> d.id >> d.name >> d.quantity >> d.price) {
		cout << left << setw(10) << d.id << setw(20) << d.name << setw(10) << d.quantity << setw(10) << d.price << endl;
		total += d.price;
	}

	cout << "--------------------------------------------------\n";
	cout << "Total Sales: " << total << endl;

	file.close();


}


void printBooksFromFileByPriceDesc() {
	fstream file("books.txt", ios::in);
	vector<strbook> books;
	strbook b;

	if (!file.is_open()) {
		cout << "Error: Cannot open books.txt\n";
		return;
	}

	while (file >> b.id >> b.name >> b.category >> b.quantity >> b.price) {
		books.push_back(b);
	}
	file.close();

	sort(books.begin(), books.end(),
		[](const strbook& a, const strbook& b) {
			return a.price > b.price;
		}
	);

	cout << "ID | Name | Category | Quantity | Price\n";
	cout << "---------------------------------------\n";

	for (const auto& book : books) {
		cout << book.id << " | "
			<< book.name << " | "
			<< book.category << " | "
			<< book.quantity << " | "
			<< book.price << endl;
	}
}

bool returnbook(int targetId, const string& newName) {
	fstream file("books.txt", ios::in);
	vector<strbook> books;
	strbook b;
	bool found = false;

	if (!file.is_open()) {
		cout << "Error: Cannot open books.txt\n";
		return false;
	}

	while (file >> b.id >> b.name >> b.category >> b.quantity >> b.price) {
		if (b.id == targetId) {
			b.name = newName;
			found = true;
		}
		books.push_back(b);
	}
	file.close();

	if (!found) {
		cout << "Product not found.\n";
		return false;
	}

	file.open("books.txt", ios::out);
	for (const auto& book : books) {
		file << b.id << " " << b.name << " " << b.category << " " << b.quantity << " " << b.price << endl;
	}
	file.close();

	return true;
}

void updatebook()
{
	int id;
	string newname;

	cout << "Enter book ID ";
	cin >> id;

	cout << "Enter new name ";
	cin >> newname;

	if (returnbook(id, newname))
		cout << "book name id update " << endl;

}

void employee_menu() {
	int choice;
	bool running = true;

	do {
		cout << "\n====================================" << endl;
		cout << "         Employee MENU       " << endl;
		cout << "====================================" << endl;
		cout << "1. Add New Books" << endl;
		cout << "2. Display Inventory" << endl;
		cout << "3. Sell Book" << endl;
		cout << "4. Search Book" << endl;
		cout << "5. Print reports" << endl;
		cout << "6. order books " << endl;
		cout << "7. Update book " << endl;
		cout << "8.Logout " << endl;

		cout << "------------------------------------" << endl;

		choice = readPnumber("Enter your choice:");


		switch (choice) {
		case 1:
			cout << "\n[Action] Displaying books inventory..." << endl;
			addNewBook();
			break;

		case 2:
			cout << "\n[Action] Adding new book to inventory..." << endl;

			displayInventory();
			break;

		case 3:
			cout << "\n[Action] Selling a book..." << endl;
			sellBook();
			break;

		case 4:
			cout << "\n[Action] Searching for a book..." << endl;
			searchBook();
			break;

		case 5:
			cout << "\n[Action] Printing for areports..." << endl;
			printReport();
			break;

		case 6:
			printBooksFromFileByPriceDesc();
			break;

		case 7:
			updatebook();
			break;

		case 8:
			cout << "\nReturning to previous menu / Logout...\n";
			cout << "Thank you \n";
			running = false;
			break;

		default:
			cout << "\nInvalid choice! Please try again." << endl;
		}

	} while (running);
}

void read_data()
{
	strUser user;
	strUser loogeduser;
	Print_LibraryName();
	do
	{
		cout << " enter the username" << endl;
		cin >> user.username;

		cout << "enter the password" << endl;
		cin >> user.password;

		if (chick_user(user, loogeduser))
		{
			if (loogeduser.role == "boss")
			{
				cout << " Hello,Mr.Boss " << endl;
				manager_menu();
			}

			else
			{
				cout << " Hello,Mr.Employee " << endl;
				employee_menu();
			}

		}

		else
			cout << "Incorrect user data, please try agine \n" << endl;

	} while (!chick_user(user, loogeduser));
}

int main() {

	read_data();

	return 0;
}