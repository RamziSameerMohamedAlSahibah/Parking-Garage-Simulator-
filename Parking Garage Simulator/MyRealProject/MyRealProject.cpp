#include <iostream>
#include<string>
#include <cctype>
using namespace std;
int sqsize = 0;
struct vehicles

{
	string plat;
};
struct exit_history {
	string plat;
	int place_num;

};
// Stack
exit_history* s_exit = NULL;
int top = -1;
bool history_empty()
{
	return top == -1;
}
bool history_full()
{ 
	return top == sqsize - 1; 
}
void push(exit_history regist)
{
	if (history_full())
	{
		cout << "Exit history is full" << endl;
	}
	else 
	{
		top++;
		s_exit[top] = regist;
	}
}
bool pop (exit_history& regist)
{
	if (history_empty())
	{
		return false;
	}
	else
	{
		regist = s_exit[top];
		top--;
		return true;
	}
}
bool peek(exit_history& regist)
{
	if (history_empty())
	{
		return false;
	}
	else
	{
		regist = s_exit[top];
		return true;
	}
}
int s_size()
{
	return top + 1;
}
void show_history()
{
	if (history_empty()) {
		cout << "The history is empty"<<endl;
	}
	else {
		cout << "\n Exit History\n";
		for (int i = top; i >= 0; i--) {
			cout << "Plat: " << s_exit[i].plat << " / Place number: " << s_exit[i].place_num << endl; 


		}
		cout << "Total number of cars that left = " << s_size() << endl;
	}
}
//Queue
vehicles* waitinglist = NULL;
int first = 0;
int last = -1;
bool waitinglist_empty()
{
	return last < first;
}
bool waitinglist_full()
{
	return last == sqsize - 1;
}
int waitinglist_size()
{
	if (waitinglist_empty())
	{
		return 0;
	}else 
	{
		return last - first + 1;
	}
}
void enqueue(vehicles vehicl)
{
	if (waitinglist_full()) {
		cout << "Waiting list is full , canot add vehicle" << endl;
	}
	else 
	{
		last++;
		waitinglist[last] = vehicl;
		cout << "The vehicl: "<<vehicl.plat<<" added to the waiting list" << endl;
	}
}
bool dequeue(vehicles& vehicl)
{
	if (waitinglist_empty())
	{
		return false;
	}
	else { vehicl = waitinglist[first];
	for (int i = first; i < last; i++)
	{
		waitinglist[i] = waitinglist[i + 1];
	}
	last--;
	return true;

	}

}
bool queuepeek(vehicles& vehicl) {
	if (waitinglist_empty())
	{
		return false;
	}
	else {
		vehicl = waitinglist[first];
		return true;
	}
}
bool containwaiting_plat(string plat)
{
	for (int i = first; i <= last; i++) {
		if (waitinglist[i].plat==plat)
		{
			return true; 
		}
	}
	return false;
}
void show_waitinglist() {
	if (waitinglist_empty()) { cout << "The waiting list is empty " << endl; 
	}
	else {
		cout << "\n Waiting Vehicles\n";
		for (int i=first;i<=last;i++)
		{
			cout << i - first + 1 << "Plat:" << waitinglist[i].plat << endl;
		}
		cout<< "Waiting Vehicles =" << waitinglist_size() << endl;

	}
}
// linked list
struct Parking_node
{
	int num;
	bool taken;
	string palt;
	Parking_node* next;
};
Parking_node* head = NULL;
bool hasparked(int num) {
	Parking_node* curent = head;
	while(curent!=NULL)
	{
		if (curent->num == num) {
			return true;
		}
		curent = curent->next;
	}
	return false;
}
bool add_place(int num)
{
	if (num <= 0 || hasparked(num)) {
		return false;
	}
	Parking_node* newnode = new Parking_node;
	newnode->num = num;
	newnode->taken = false;
	newnode->palt = "";
	newnode->next = NULL;
	if (head == NULL) {
		head = newnode;
	}
	else {
		Parking_node* curent = head;
		while (curent->next != NULL)
		{
			curent = curent->next;
		}
		curent->next = newnode;
	}
	return true;
}
int find_first_freeplace() {
	Parking_node* curent = head;
	while (curent != NULL)
	{
		if(curent->taken==false)
		{
			return curent->num;
		}
		curent = curent->next;
	}
	return -1;
}
bool take_place(int num , string palt)
{
	Parking_node* curent = head;
	while (curent != NULL) {
		if (curent->num == num && curent->taken == false) {
			curent->taken = true;
			curent->palt = palt;
			return true;
		}
		curent = curent->next;
	}
	return false;
}
bool freeing_place(int num)
{
	Parking_node* curent = head;
	while(curent!=NULL){
		if (curent->num == num && curent->taken == true)
		{
			curent->taken = false;
			curent->palt = "";
			return true;


		}
		curent = curent->next;
	}
	return false;

}
int places_count() {
	int count = 0;
	Parking_node* curent = head;
	while(curent!=NULL)
	{
		count++;
		curent = curent->next;
	}
	return count;
}
int freeplaces_count() {
	int count = 0;
	Parking_node* curent = head;
	while(curent!=NULL)	{
		if (curent->taken == false)
			count++;
		curent = curent->next;

	}
	return count;

}
void show_places() {
	if (head == NULL) { cout << "No parking place are taken"; }
	else
	{
		cout << "\n Parking Places\n";
		Parking_node* curent = head;
		while (curent != NULL) {
			cout << "Place " << curent->num << ": ";
			if (curent->taken) { cout << "Not free place (plat: " << curent->palt << ")"<<endl; }
			else 
			{
				cout << " free place\n";
			}
			curent = curent->next;
		}
		cout << "Total palces = " << places_count() 
			<< " // Free palses=" << freeplaces_count() 
			<< " //Taked places = " << places_count() - freeplaces_count() << endl;
	}

}
void delete_allplaces()
{
	Parking_node* curent = head;
	while (curent != NULL) {
		Parking_node* temp = curent;
		curent = curent->next;
		delete temp;
	}
	head = NULL;
}
//BST Tree
struct Tnode {
	string plat;
	int place_num;
	Tnode* left;
	Tnode* right;
};
Tnode* root = NULL;
Tnode* add_newnode(Tnode* curent, string plat, int place, bool& added)
{
	if (curent==NULL)
	{
		Tnode* newnode = new Tnode;
		newnode->plat = plat;
		newnode->place_num = place;
		newnode->right = NULL;
		newnode->left = NULL;
		added = true;
		return newnode;
	}
	if(plat<curent->plat)
	{
		curent->left = add_newnode(curent->left, plat, place, added);
	}
	else if (plat > curent->plat)
	{
		curent->right = add_newnode(curent->right, plat, place, added);

	}
	else { added = false; }
	return curent;
}
bool add_vehicl(string plat,int place)
{
	bool added = false;
	root = add_newnode(root, plat ,place, added);
	return added;
}
Tnode* search_node(Tnode* curent, string plat)
{
	if (curent == NULL || curent->plat == plat) { return curent; }
	
if (plat < curent->plat) { return search_node(curent->left, plat); }
	return search_node(curent->right, plat);

}
bool search_vehicl(string plat, int& place) {
	Tnode* result = search_node(root, plat);
	if (result == NULL) { return false; }
	else {
		place = result->place_num;
		return true;
	}
}
Tnode* mini_num(Tnode* curent)
{
	while (curent != NULL && curent->left != NULL) { curent = curent->left; }
	return curent;
}
Tnode* remove_node(Tnode* curent, string plat, bool& removed) {
	if (curent == NULL) { return NULL; }
	if (plat < curent->plat) {
		curent->left = remove_node(curent->left, plat, removed);
	}
	else if (plat > curent->plat) { curent->right = remove_node(curent->right, plat, removed); }
	else {
		removed = true;
		if(curent->left==NULL)
		{
			Tnode* temp = curent->right;
			delete curent;
			return temp;
		}
		if (curent->right == NULL)
		{
			Tnode* temp = curent->left;
			delete curent;
			return temp;
		}
		Tnode* next = mini_num(curent->right);
		curent->plat = next->plat;
		curent->place_num = next->place_num;
		bool ignored = false;
		curent->right = remove_node(curent->right, next->plat, ignored);
	}
	return curent;

}
bool remove_vehicl(string plat) {
	bool removed = false;
	root = remove_node(root, plat, removed);
	return removed;
}
void show_vehcles(Tnode* curent)
{
	if (curent != NULL) {
		show_vehcles(curent->left);
		cout << "plat: " << curent->plat;
		cout << " / place: " << curent->place_num<<endl;
		show_vehcles(curent->right);
	}
}

void remove_tree(Tnode*curent){
	if (curent!=NULL)
	{
		remove_tree(curent->left);
		remove_tree(curent->right);
		delete curent;
	}
}
void show_parkedvehicles() {
	if (root == NULL) { cout << "No vehicles ar psrked.\n"; }
	else {
		cout << "\n parked vehicles\n";
			show_vehcles(root);
	}
}
// Some functions

string normal_plat(string plat) {
	for (int i = 0; i < (int)plat.length(); i++) {
		plat[i] = (char)toupper((unsigned char)plat[i]);
		

	}
	return plat;
}
string read_line(string mess)
{
	string val;
	cout << mess;
	getline(cin, val);
	return val;
}
int read_int(string mess)
{
	int val;
	while (true)
	{
		cout << mess;
		if (cin >> val) {
			cin.ignore(10000, '\n');
			return val;
		}
		cout << "wrong input, enter a number";
		cin.clear();
		cin.ignore(10000, '\n');
	}
}

bool park_vehical(vehicles v, int place_num) {
	if (take_place(place_num, v.plat) == false) { return false; }
	if (add_vehicl(v.plat, place_num) == false) { freeing_place(place_num);
	return false;
	}
	cout << "vehical : " << v.plat << " // parked in place : " << place_num << ".\n";
	return true;

}
void parked_waitingvehicles()
{
	while (waitinglist_empty() == false) {
		int freeplace = find_first_freeplace();
		if (freeplace == -1) { break; }
		vehicles next_vehicl;
		if (dequeue(next_vehicl) == false) { break; }
		park_vehical(next_vehicl, freeplace);
	}
}
void new_vehicl()
{
	vehicles v;
	v.plat = normal_plat(read_line("enter vehicl plat :"));
	if (v.plat == "") {
		cout << "plat canot be empty" << endl;
		return;
	}
	int place_num;
	if (search_vehicl(v.plat,place_num)||containwaiting_plat(v.plat))
	{
		cout << "this plat is already parked or wating ."<<endl;
		return;
	}
	parked_waitingvehicles();
	int freeplace = find_first_freeplace();
	if (waitinglist_empty()==false || freeplace==-1)
	{
		enqueue(v);
	}
	else { park_vehical(v, freeplace); }
}
void exit_vehicl() {
	string plat = normal_plat(read_line("enter the plat of the exiting vehicl:"));
	int place_num;
	if (search_vehicl(plat, place_num) == false)
	{
		cout << "no parked vehicl was found with this plat ." << endl;
		return;
	}
	if (remove_vehicl(plat) == false || freeing_place(place_num) == false) {
		cout << "the vehicl could not be removed .please chek the  operations.";
	}
	exit_history rec;
	rec.plat = plat;
	rec.place_num = place_num;
	if (history_full()) { cout << "exit history is full ,cannot save more exits." << endl; }
	else { push(rec); }
	cout << "vehicl : " << plat << " exited from place : " << place_num << endl;
	parked_waitingvehicles();
}
void search_vehiclbyplat()
{
	string plat = normal_plat(read_line("enter plat to search :"));
	int place_num;
	if (search_vehicl(plat,place_num))
	{
		cout << "vehicl parked in place : " << place_num << endl;
	}
	else if (containwaiting_plat(plat)) { cout << "vehicl in the waiting list. " << endl; }
	else{ cout << "vehicl not found." << endl; }
}
void addparkigplace()
{
	int num = read_int("enter new parking place :");
	if (add_place(num)) {
		cout << "parking place added successfully ." << endl;
		parked_waitingvehicles();
	}
	else { cout << "wrong or duplicate place number." << endl; }
}
void show_lastexit()
{
	exit_history rec;
	if(peek(rec))
	{
		cout << "last exit : plat " << rec.plat << " / place :" << rec.place_num << endl;
	}
	else { cout << "not have exit records  "<<endl; }
}

void show_menu()
{
	cout << "\n --------------------Parkking Garage Simulator---------------\n";
	cout << "1- Add new parking place  " << endl;
	cout << "2- Enter new vehicl  (park or wait)" <<  endl;
	cout << "3- Exit vehicl" << endl;
	cout << "4- Search for vehicl by plat" << endl;
	cout << "5- Show free and taken places " << endl;
	cout << "6- Show last exit  operation"<<endl;
	cout << "7- Show all exit  operations" << endl;
	cout << "8- Show parked vehicles by plat" << endl;
		cout << "0-Exit " << endl;
		cout << "------------------------------------------------------------------" << endl;

}
int main()
{
	int initailplaces;
	do {
		initailplaces = read_int("Enter the number of parking places in the garage:");
		if (initailplaces <= 0) { cout<< " the number of parking places must be grater than zero." << endl; }

	} while (initailplaces <= 0);
	sqsize = initailplaces;
	s_exit = new exit_history[sqsize];
	waitinglist = new vehicles[sqsize];
	for (int i = 1; i <= initailplaces; i++)  add_place(i); 
	cout << "Parking garage simulator started with " << initailplaces << "place." << endl;
	int choice;
	do 
	{
		show_menu();
		choice = read_int("Choose an option:");
		switch (choice)
		{
		case 1: addparkigplace();
			break;
		case 2: new_vehicl();
			break;
		case 3: exit_vehicl();
			break;
		case 4:search_vehiclbyplat();
			break;
		case 5: show_places();
			break;
		case 6: show_lastexit();
			break;
		case 7: show_history();
			break;
		case 8: show_parkedvehicles();
			break;
		case 0: cout << "Goodbye." << endl;
			break;
		default: cout << "wrong menu choice, please choose from 0 to 8 ." << endl;

		}
		
	} while (choice != 0);
	delete_allplaces();
	remove_tree(root);
	root = NULL;
	delete[] s_exit;
	delete[] waitinglist;
	return 0;
}


