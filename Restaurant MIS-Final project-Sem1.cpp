//LAB FINAL PROJECT
//REST. MIS

#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

//MENU ITEM MANAGEMENT CODE (FUNCTIONS):

void Add_Items(int*& menuID, int*& menuCategory, double*& menuPrice, bool*& menuAvailability, int& k) {
	int addCount;

	cout << "\nEnter how many items you want to add: ";
	cin >> addCount;

	int newSize = k + addCount;

	int* newID = new int[newSize];
	int* newCat = new int[newSize];
	double* newPrice = new double[newSize];
	bool* newAvail = new bool[newSize];

	for (int i = 0; i < k; i++) {
		newID[i] = menuID[i];
		newCat[i] = menuCategory[i];
		newPrice[i] = menuPrice[i];
		newAvail[i] = menuAvailability[i];
	}

	for (int i = k; i < newSize; i++) {
		cout << "\n--- ITEM " << i + 1 << " ---\n";

		bool validID;
		do {
			cout << "Enter item ID (positive number): ";
			cin >> newID[i];

			if (newID[i] <= 0) {
				cout << "ID must be positive!" << endl;
				validID = false;
			}
			else {
				validID = true;
				for (int j = 0; j < i; j++) {
					if (newID[i] == newID[j]) {
						cout << "This ID already exists! Enter a new one." << endl;
						validID = false;
						break;
					}
				}
			}
		} while (!validID);

		do {
			cout << "Enter item category (positive number): ";
			cin >> newCat[i];
			if (newCat[i] <= 0)
				cout << "Category must be positive!" << endl;
		} while (newCat[i] <= 0);

		do {
			cout << "Enter item price (positive number in dollars): ";
			cin >> newPrice[i];
			if (newPrice[i] <= 0)
				cout << "Price must be positive!" << endl;
		} while (newPrice[i] <= 0);


		int temp;
		do {
			cout << "Is this item available? (0-NO / 1-YES): ";
			cin >> temp;
			if (temp != 0 && temp != 1)
				cout << "Invalid input! Enter 0 for NO or 1 for YES." << endl;
		} while (temp != 0 && temp != 1);

		newAvail[i] = (temp == 1);

		if (newAvail[i])
			cout << "Item IS available" << endl;
		else
			cout << "Item is NOT available" << endl;
	}


	if (k > 0) {
		delete[] menuID;
		delete[] menuCategory;
		delete[] menuPrice;
		delete[] menuAvailability;
	}

	menuID = newID;
	menuCategory = newCat;
	menuPrice = newPrice;
	menuAvailability = newAvail;
	k = newSize;
}

void display_Items(int* menuID, int* menuCategory, double* menuPrice, bool* menuAvailability, int k) {
	if (k == 0) {
		cout << "No items in the menu yet.\n";
		return;
	}
	for (int i = 0; i < k; i++) {
		cout << "\nID: " << menuID[i] << endl;
		cout << "Category: " << menuCategory[i] << endl;
		cout << "Price: $" << menuPrice[i] << endl;
		cout << "Status: " << (menuAvailability[i] ? "Available" : "Not Available") << endl;
	}
}

void Delete_Items_Logical(int* menuID, int* menuCategory, double* menuPrice, bool* menuAvailability, int k) {
	int ID;
	do {
		cout << "\nEnter the ID of the item you want to remove: ";
		cin >> ID;
	} while (ID < 0);

	bool found = false;
	for (int i = 0; i < k; i++) {
		if (menuID[i] == ID) {
			menuAvailability[i] = false;
			cout << "\nItem with ID " << menuID[i] << " has been deleted (marked unavailable).";
			found = true;
			break;
		}
	}
	if (!found)
		cout << "\nItem with this ID is not found!";
}

void Update_Price_Availability(int* menuID, int* menuCategory, double* menuPrice, bool* menuAvailability, int k) {
	int ID;
	int choice;
	bool found = false;

	do {
		cout << "\nEnter the ID of the item you want to update: ";
		cin >> ID;
		for (int i = 0; i < k; i++) {
			if (menuID[i] == ID) { found = true; break; }
		}
		if (!found) cout << "This ID is not found. Please try again!\n";
	} while (!found);

	do {
		cout << "\n1 = Update Price | 0 = Update Availability: ";
		cin >> choice;
		if (choice < 0 || choice > 1) cout << "Invalid input!\n";
	} while (choice < 0 || choice > 1);

	switch (choice) {
	case 1:
		for (int i = 0; i < k; i++) {
			if (menuID[i] == ID) {
				do {
					cout << "New price: ";
					cin >> menuPrice[i];
					if (menuPrice[i] <= 0) cout << "Price must be positive!\n";
				} while (menuPrice[i] <= 0);
				cout << "New price of item " << menuID[i] << " is $" << menuPrice[i] << endl;
				break;
			}
		}
		break;

	case 0: {
		int temp;
		do {
			cout << "Available? (1=Yes, 0=No): ";
			cin >> temp;
			if (temp > 1 || temp < 0) cout << "Invalid input!\n";
		} while (temp > 1 || temp < 0);

		for (int i = 0; i < k; i++) {
			if (menuID[i] == ID) {
				menuAvailability[i] = (temp == 1);
				cout << "Item " << menuID[i] << " is now " << (menuAvailability[i] ? "Available" : "Not available") << endl;
				break;
			}
		}
		break;
	}
	}
}

void Search_by_ID(int* menuID, int* menuCategory, double* menuPrice, bool* menuAvailability, int k) {
	int id;
	bool found = false;

	do {
		found = false;
		cout << "\nEnter item ID to search: ";
		cin >> id;

		for (int i = 0; i < k; i++) {
			if (menuID[i] == id) {
				found = true;
				cout << "ID: " << menuID[i]
					<< "  Category: " << menuCategory[i]
					<< "  Price: $" << menuPrice[i]
					<< "  Status: " << (menuAvailability[i] ? "Available" : "Not Available") << endl;
				break;
			}
		}
		if (!found) cout << "ID not found. Try again.\n";
	} while (!found);
}

void sort_by_price_category(int* menuID, int* menuCategory, double* menuPrice, bool* menuAvailability, int k) {
	int choice;
	do {
		cout << "\n1. Sort by Category\n2. Sort by Price\n3. Exit Sort Menu\nEnter: ";
		cin >> choice;

		if (choice == 1) {
			for (int i = 0; i < k - 1; i++)
				for (int j = 0; j < k - i - 1; j++)
					if (menuCategory[j] > menuCategory[j + 1]) {
						swap(menuCategory[j], menuCategory[j + 1]);
						swap(menuID[j], menuID[j + 1]);
						swap(menuPrice[j], menuPrice[j + 1]);
						swap(menuAvailability[j], menuAvailability[j + 1]);
					}
			cout << "Sorted by CATEGORY.\n";
		}
		else if (choice == 2) {
			for (int i = 0; i < k - 1; i++)
				for (int j = 0; j < k - i - 1; j++)
					if (menuPrice[j] > menuPrice[j + 1]) {
						swap(menuCategory[j], menuCategory[j + 1]);
						swap(menuID[j], menuID[j + 1]);
						swap(menuPrice[j], menuPrice[j + 1]);
						swap(menuAvailability[j], menuAvailability[j + 1]);
					}
			cout << "Sorted by PRICE.\n";
		}
		else if (choice != 3)
			cout << "Invalid choice!\n";

	} while (choice != 3);
}

// TABLE MANAGEMENT

void Add_Table(int*& tableID, int*& capacity, int*& status, int& m) {
	int tablecount;
	do {
		cout << "Enter how many tables you want to add: ";
		cin >> tablecount;
		if (tablecount <= 0) cout << "Invalid! Enter a positive number." << endl;
	} while (tablecount <= 0);

	int newsize = m + tablecount;
	int* newtable = new int[newsize];
	int* newCapacity = new int[newsize];
	int* newstatus = new int[newsize];

	for (int i = 0; i < m; i++) {
		newtable[i] = tableID[i];
		newCapacity[i] = capacity[i];
		newstatus[i] = status[i];
	}

	for (int i = m; i < newsize; i++) {
		bool valid;
		do {
			valid = true;
			cout << "Enter table ID for table " << i + 1 << ": ";
			cin >> newtable[i];
			if (newtable[i] < 0) valid = false;
			for (int j = 0; j < i; j++)
				if (newtable[i] == newtable[j]) valid = false;
			if (!valid) cout << "Invalid or duplicate ID. Try again.\n";
		} while (!valid);

		do {
			cout << "Enter capacity: ";
			cin >> newCapacity[i];
			if (newCapacity[i] < 0) cout << "Invalid!\n";
		} while (newCapacity[i] < 0);

		do {
			cout << "Enter status (0-free, 1-occupied, 2-reserved): ";
			cin >> newstatus[i];
			if (newstatus[i] < 0 || newstatus[i] > 2) cout << "Invalid!\n";
		} while (newstatus[i] < 0 || newstatus[i] > 2);
	}

	delete[] tableID;
	delete[] capacity;
	delete[] status;

	tableID = newtable;
	capacity = newCapacity;
	status = newstatus;
	m = newsize;

	cout << tablecount << " table(s) added successfully!\n";
}

void Update_Capacity(int* tableID, int* capacity, int* status, int m) {
	int tableid2;
	bool found = false;


	do {
		found = false;
		cout << "\nEnter table ID to update capacity: ";
		cin >> tableid2;

		for (int i = 0; i < m; i++) {
			if (tableid2 == tableID[i]) {
				found = true;
				cout << "Current capacity: " << capacity[i] << endl;
				do {
					cout << "Enter new capacity: ";
					cin >> capacity[i];
					if (capacity[i] < 0) cout << "Must be positive!\n";
				} while (capacity[i] < 0);
				cout << "New capacity of table " << i + 1 << " is " << capacity[i] << endl;
				break;
			}
		}

		if (!found) cout << "Table not found!\n";

	} while (!found);
}

void change_status(int* tableID, int* capacity, int* status, int m) {
	int choice;
	bool found;

	do {
		found = false;
		cout << "\nEnter table ID to update status: ";
		cin >> choice;

		for (int i = 0; i < m; i++) {
			if (choice == tableID[i]) {
				found = true;
				do {
					cout << "New status (0-Free, 1-Occupied, 2-Reserved): ";
					cin >> status[i];
					if (status[i] < 0 || status[i] > 2) cout << "Invalid!\n";
				} while (status[i] < 0 || status[i] > 2);

				if (status[i] == 0) cout << "Table " << i + 1 << " is now FREE\n";
				else if (status[i] == 1) cout << "Table " << i + 1 << " is now OCCUPIED\n";
				else cout << "Table " << i + 1 << " is now RESERVED\n";
				break;
			}
		}
		if (!found) cout << "Table ID not found!\n";
	} while (!found);
}

void Display_tables(int* tableID, int* capacity, int* status, int m) {
	if (m == 0) { cout << "No tables added yet.\n"; return; }
	for (int i = 0; i < m; i++) {
		cout << "\nTable " << i + 1 << " | ID: " << tableID[i] << " | Capacity: " << capacity[i] << " | Status: ";
		if (status[i] == 0) cout << "Free";
		else if (status[i] == 1) cout << "Occupied";
		else cout << "Reserved";
		cout << endl;
	}
}

void Search_Table_by_ID(int* tableID, int* capacity, int* status, int m) {
	int table;
	bool found = false;
	do {
		found = false;
		cout << "\nEnter table ID: ";
		cin >> table;
		for (int i = 0; i < m; i++) {
			if (table == tableID[i]) {
				found = true;
				cout << "ID: " << tableID[i] << " | Capacity: " << capacity[i] << " | Status: ";
				if (status[i] == 0) cout << "Free";
				else if (status[i] == 1) cout << "Occupied";
				else cout << "Reserved";
				cout << endl;
			}
		}
		if (!found) cout << "Not found! Try again.\n";
	} while (!found);
}

// ORDER MANAGEMENT


void Add_Order(int* menuID, int* menuCategory, double* menuPrice, bool* menuAvailability, int k,
	int*& orderedItems, int*& orderQty, int*& orderTable, int*& orderStatus, int& orderCount, int tableNumber) {

	int newOrders;
	do {
		cout << "How many items do you want to order? ";
		cin >> newOrders;
		if (newOrders < 0) cout << "Invalid! Enter a positive number.\n";
	} while (newOrders < 0);

	int newSize = orderCount + newOrders;

	int* newOrderedItems = new int[newSize];
	int* newOrderQty = new int[newSize];
	int* newOrderTable = new int[newSize];
	int* newOrderStatus = new int[newSize];

	for (int i = 0; i < orderCount; i++) {
		newOrderedItems[i] = orderedItems[i];
		newOrderQty[i] = orderQty[i];
		newOrderTable[i] = orderTable[i];
		newOrderStatus[i] = orderStatus[i];
	}

	for (int i = orderCount; i < newSize; i++) {
		int selectedItem;
		bool found;

		do {
			found = false;
			cout << "\nItem " << i + 1 << " ID: ";
			cin >> selectedItem;

			for (int j = 0; j < k; j++) {
				if (selectedItem == menuID[j]) {
					if (!menuAvailability[j]) {
						cout << "This item is not available!\n";
						break;
					}
					found = true;
					newOrderedItems[i] = selectedItem;
					newOrderTable[i] = tableNumber;
					newOrderStatus[i] = 0;

					do {
						cout << "Quantity: ";
						cin >> newOrderQty[i];
					} while (newOrderQty[i] <= 0);

					cout << "Price for this item: $" << menuPrice[j] * newOrderQty[i] << endl;
					break;
				}
			}
			if (!found) cout << "Item not found! Try again.\n";
		} while (!found);
	}

	if (orderCount > 0) {
		delete[] orderedItems;
		delete[] orderQty;
		delete[] orderTable;
		delete[] orderStatus;
	}

	orderedItems = newOrderedItems;
	orderQty = newOrderQty;
	orderTable = newOrderTable;
	orderStatus = newOrderStatus;
	orderCount = newSize;
}

void modify_Qty(int* menuID, int* menuCategory, double* menuPrice, bool* menuAvailability, int k,
	int* orderedItems, int* orderQty, int orderCount) {
	int item;
	bool found;

	do {
		found = false;
		cout << "\nEnter item ID to change quantity: ";
		cin >> item;

		for (int i = 0; i < orderCount; i++) {
			if (item == orderedItems[i]) {
				found = true;
				do {
					cout << "New quantity: ";
					cin >> orderQty[i];
					if (orderQty[i] <= 0) cout << "Must be positive!\n";
				} while (orderQty[i] <= 0);
				cout << "Quantity updated to " << orderQty[i] << ".\n";
				break;
			}
		}
		if (!found) cout << "ID not found!\n";
	} while (!found);
}

void Mark_As_Served(int* orderTable, int* orderStatus, int orderCount) {
	int tableNumber;
	cout << "\nEnter table number to mark as served: ";
	cin >> tableNumber;

	bool found = false;
	for (int i = 0; i < orderCount; i++) {
		if (orderTable[i] == tableNumber) {
			orderStatus[i] = 1;
			found = true;
		}
	}

	if (found) cout << "All orders for table " << tableNumber << " marked as served.\n";
	else cout << "No orders found for table " << tableNumber << "!\n";
}

void Display_Orders(int* orderedItems, int* orderQty, int* orderTable, int* orderStatus, int orderCount) {
	if (orderCount == 0) { cout << "No orders yet.\n"; return; }

	int tableNumber;
	cout << "Enter table number (0 for all): ";
	cin >> tableNumber;

	bool found = false;
	for (int i = 0; i < orderCount; i++) {
		if (tableNumber == 0 || orderTable[i] == tableNumber) {
			cout << "Table: " << orderTable[i]
				<< "  Item ID: " << orderedItems[i]
				<< "  Qty: " << orderQty[i]
				<< "  Status: " << (orderStatus[i] == 1 ? "Served" : "Pending") << endl;
			found = true;
		}
	}
	if (!found) cout << "No orders found.\n";
}


double Calculate_Bill_With_Random(int tableNumber, int* orderTable, int* orderItem, int* orderQty,
	int* orderStatus, int orderCount, int* menuID, double* menuPrice, int k) {
	double total = 0;

	for (int i = 0; i < orderCount; i++) {
		if (orderTable[i] == tableNumber && orderStatus[i] == 0) {
			for (int j = 0; j < k; j++) {
				if (orderItem[i] == menuID[j]) {
					total += orderQty[i] * menuPrice[j];
					break;
				}
			}
		}
	}

	if (total == 0) {
		cout << "No pending orders for table " << tableNumber << ".\n";
		return 0;
	}

	srand(time(0));
	int discount = rand() % 2;
	double percent = (rand() % 11 + 5) / 100.0;

	if (discount == 0) {
		cout << "Applying discount of " << percent * 100 << "%\n";
		total -= total * percent;
	}
	else {
		cout << "Applying service fee of " << percent * 100 << "%\n";
		total += total * percent;
	}

	cout << fixed << setprecision(2);
	cout << "Total for table " << tableNumber << ": $" << total << endl;
	return total;
}

void Close_Bill(int*& transID, int*& transTable, double*& transAmount, int& transCount,
	int* orderTable, int* orderStatus, int orderCount, double total) {

	if (total <= 0) {
		cout << "Please calculate the bill first (option 1).\n";
		return;
	}

	int tableID;
	cout << "\nEnter table ID to close: ";
	cin >> tableID;

	int* id = new int[transCount + 1];
	int* tab = new int[transCount + 1];
	double* amt = new double[transCount + 1];

	for (int i = 0; i < transCount; i++) {
		id[i] = transID[i];
		tab[i] = transTable[i];
		amt[i] = transAmount[i];
	}

	id[transCount] = transCount + 1;
	tab[transCount] = tableID;
	amt[transCount] = total;

	if (transCount > 0) {
		delete[] transID;
		delete[] transTable;
		delete[] transAmount;
	}

	transID = id;
	transTable = tab;
	transAmount = amt;
	transCount++;

	for (int i = 0; i < orderCount; i++)
		if (orderTable[i] == tableID)
			orderStatus[i] = 1;

	cout << "Bill closed for table " << tableID << ". Total = $" << total << endl;
}

// REPORTS

void Report_Served_Count(int* orderStatus, int orderCount) {
	int c = 0;
	for (int i = 0; i < orderCount; i++)
		if (orderStatus[i] == 1) c++;
	cout << "\nServed orders: " << c << endl;
}

void Report_Category_Count(int* orderItems, int orderCount, int* menuID, int* menuCat, int menuCount) {
	cout << "\n===== CATEGORY ORDER COUNT =====\n";
	for (int cat = 1; cat <= 10; cat++) {
		int count = 0;
		for (int i = 0; i < orderCount; i++)
			for (int j = 0; j < menuCount; j++)
				if (orderItems[i] == menuID[j] && menuCat[j] == cat)
					count++;
		if (count > 0)
			cout << "Category " << cat << ": " << count << " orders\n";
	}
}

void Report_DailyRevenue(double* transAmount, int transCount) {
	double sum = 0;
	for (int i = 0; i < transCount; i++) sum += transAmount[i];
	cout << "\n===== DAILY REVENUE =====\n$" << sum << endl;
}

void Report_MenuAvailability(bool* menuAvail, int menuCount) {
	int available = 0, unavailable = 0;
	for (int i = 0; i < menuCount; i++) {
		if (menuAvail[i]) available++; else unavailable++;
	}
	cout << "\n===== MENU AVAILABILITY =====\n";
	cout << "Available: " << available << " | Unavailable: " << unavailable << endl;
	for (int i = 0; i < menuCount; i++)
		cout << "Item " << i + 1 << ": " << (menuAvail[i] ? "Available" : "Not Available") << endl;
}

void Report_TableStatus(int* tableStatus, int tableCount) {
	int f = 0, o = 0, r = 0;
	for (int i = 0; i < tableCount; i++) {
		if (tableStatus[i] == 0) f++;
		else if (tableStatus[i] == 1) o++;
		else r++;
	}
	cout << "\n===== TABLE STATUS =====\n";
	cout << "Free: " << f << " | Occupied: " << o << " | Reserved: " << r << endl;
}

void Report_TotalRevenue(double* transactionAmount, int transactionCount) {
	double total = 0;
	for (int i = 0; i < transactionCount; i++) total += transactionAmount[i];
	cout << "\n===== TOTAL REVENUE =====\n$" << total << endl;
}


void BubbleSortByID(int* menuID, int* menuCat, double* menuPrice, bool* menuAvail, int k) {
	for (int i = 0; i < k - 1; i++)
		for (int j = 0; j < k - i - 1; j++)
			if (menuID[j] > menuID[j + 1]) {
				swap(menuID[j], menuID[j + 1]);
				swap(menuCat[j], menuCat[j + 1]);
				swap(menuPrice[j], menuPrice[j + 1]);
				swap(menuAvail[j], menuAvail[j + 1]);
			}
}

int BinarySearch(int* menuID, int left, int right, int target) {
	while (left <= right) {
		int mid = left + (right - left) / 2;
		if (menuID[mid] == target) return mid;
		if (menuID[mid] < target) left = mid + 1;
		else right = mid - 1;
	}
	return -1;
}

int main() {

	int k = 0;
	int* menuID = nullptr;
	int* menuCategory = nullptr;
	double* menuPrice = nullptr;
	bool* menuAvailability = nullptr;

	int m = 0;
	int* tableID = nullptr;
	int* capacity = nullptr;
	int* status = nullptr;

	int* orderedItems = nullptr;
	int* orderQty = nullptr;
	int* orderTable = nullptr;
	int* orderStatus = nullptr;
	int orderCount = 0;

	int* transactionID = nullptr;
	int* transactionTable = nullptr;
	double* transactionAmount = nullptr;
	int transactionCount = 0;

	double lastCalculatedBill = 0;

	int choice;

	do {
		cout << "\n========== MAIN MENU ==========\n";
		cout << "1. Menu Management\n";
		cout << "2. Table Management\n";
		cout << "3. Order Management\n";
		cout << "4. Transaction Handling\n";
		cout << "5. Reports\n";
		cout << "0. Exit\n";
		cout << "Enter choice: ";
		cin >> choice;

		switch (choice) {

		case 1: {
			int c1;
			do {
				cout << "\n--- MENU MANAGEMENT ---\n";
				cout << "1. Add Menu Item\n2. Display Menu Items\n3. Delete Menu Item\n";
				cout << "4. Update Menu Item\n5. Search by ID\n6. Sort Menu\n7. Binary Search by ID\n0. Back\n";
				cout << "Enter: ";
				cin >> c1;

				switch (c1) {
				case 1: Add_Items(menuID, menuCategory, menuPrice, menuAvailability, k); break;
				case 2: display_Items(menuID, menuCategory, menuPrice, menuAvailability, k); break;
				case 3: Delete_Items_Logical(menuID, menuCategory, menuPrice, menuAvailability, k); break;
				case 4: Update_Price_Availability(menuID, menuCategory, menuPrice, menuAvailability, k); break;
				case 5: Search_by_ID(menuID, menuCategory, menuPrice, menuAvailability, k); break;
				case 6: sort_by_price_category(menuID, menuCategory, menuPrice, menuAvailability, k); break;
				case 7: {
					BubbleSortByID(menuID, menuCategory, menuPrice, menuAvailability, k);
					int target;
					cout << "Enter item ID to search: ";
					cin >> target;
					int result = BinarySearch(menuID, 0, k - 1, target);
					if (result == -1)
						cout << "Item not found.\n";
					else
						cout << "Found! ID: " << menuID[result]
						<< "  Price: $" << menuPrice[result]
						<< "  Category: " << menuCategory[result]
						<< "  Available: " << (menuAvailability[result] ? "Yes" : "No") << endl;
					break;
				}
				}
			} while (c1 != 0);
			break;
		}

		case 2: {
			int c2;
			do {
				cout << "\n--- TABLE MANAGEMENT ---\n";
				cout << "1. Add Table(s)\n2. Display Tables\n3. Update Capacity\n4. Change Status\n5. Search by ID\n0. Back\n";
				cout << "Enter: ";
				cin >> c2;

				switch (c2) {
				case 1: Add_Table(tableID, capacity, status, m); break;
				case 2: Display_tables(tableID, capacity, status, m); break;
				case 3: Update_Capacity(tableID, capacity, status, m); break;
				case 4: change_status(tableID, capacity, status, m); break;
				case 5: Search_Table_by_ID(tableID, capacity, status, m); break;
				}
			} while (c2 != 0);
			break;
		}

		case 3: {
			int c3;
			do {
				cout << "\n--- ORDER MANAGEMENT ---\n";
				cout << "1. Create Order\n2. Modify Quantity\n3. Mark as Served\n4. Display Orders\n0. Back\n";
				cout << "Enter: ";
				cin >> c3;

				switch (c3) {
				case 1: {
					int tableNum;
					cout << "Enter table number for this order: ";
					cin >> tableNum;
					Add_Order(menuID, menuCategory, menuPrice, menuAvailability, k,
						orderedItems, orderQty, orderTable, orderStatus, orderCount, tableNum);
					break;
				}
				case 2: modify_Qty(menuID, menuCategory, menuPrice, menuAvailability, k, orderedItems, orderQty, orderCount); break;
				case 3: Mark_As_Served(orderTable, orderStatus, orderCount); break;
				case 4: Display_Orders(orderedItems, orderQty, orderTable, orderStatus, orderCount); break;
				}
			} while (c3 != 0);
			break;
		}

		case 4: {
			int c4;
			do {
				cout << "\n--- TRANSACTION HANDLING ---\n";
				cout << "1. Calculate Bill\n2. Close Bill\n0. Back\n";
				cout << "Enter: ";
				cin >> c4;

				switch (c4) {
				case 1: {
					int t;
					cout << "Enter table: ";
					cin >> t;
					lastCalculatedBill = Calculate_Bill_With_Random(t, orderTable, orderedItems, orderQty,
						orderStatus, orderCount, menuID, menuPrice, k);
					break;
				}
				case 2:
					Close_Bill(transactionID, transactionTable, transactionAmount, transactionCount,
						orderTable, orderStatus, orderCount, lastCalculatedBill);
					lastCalculatedBill = 0;
					break;
				}
			} while (c4 != 0);
			break;
		}

		case 5: {
			int c5;
			do {
				cout << "\n--- REPORTS ---\n";
				cout << "1. Menu Availability\n2. Table Status\n3. Daily Revenue\n";
				cout << "4. Orders per Category\n5. Total Revenue\n6. Served Orders Count\n7. Display Orders\n0. Back\n";
				cout << "Enter: ";
				cin >> c5;

				switch (c5) {
				case 1: Report_MenuAvailability(menuAvailability, k); break;
				case 2: Report_TableStatus(status, m); break;
				case 3: Report_DailyRevenue(transactionAmount, transactionCount); break;
				case 4: Report_Category_Count(orderedItems, orderCount, menuID, menuCategory, k); break;
				case 5: Report_TotalRevenue(transactionAmount, transactionCount); break;
				case 6: Report_Served_Count(orderStatus, orderCount); break;
				case 7: Display_Orders(orderedItems, orderQty, orderTable, orderStatus, orderCount); break;
				}
			} while (c5 != 0);
			break;
		}

		case 0:
			cout << "\nExiting...\n";
			break;

		default:
			cout << "Invalid choice!\n";
		}

	} while (choice != 0);

	return 0;
}