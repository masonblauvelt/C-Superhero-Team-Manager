// Name: Mason Blauvelt
// File Name: project2.cpp
// Date: 24 September, 2026
// Program Description: Creates a linked list of superheros with their names and roles which can do functions

#include <iostream>
#include <fstream> //needed header files
#include <iomanip>
#include <string>
using namespace std;

int COUNT = 0; //global variable count for number of heros

/**
*struct for heros that has name role and next
*/
struct Heros {
	string name;
	string role;
	Heros* next;
};


Heros* buildTeam(string filename);
int getMenuChoice();
void showTeam(Heros* head);
void deployHero(Heros* head);//prototypes
Heros* removeHero(Heros* &head);
Heros* rearrangeTeam(Heros*& head);
Heros* destroyList(Heros*& head);


/**
*main where the program loops and gets the filename
**/
int main() {
	string filename;
	cout << "Enter the superhero filename: "; // gets the filename from user
	cin >> filename;
	Heros* head = buildTeam(filename); //builds the team
	int choice = 0; //for user choice
	while (head == NULL) { //meand file didnt have anything
		cout << "Failed. Enter the superheo filename: " << endl;
		cin >> filename;
		head = buildTeam(filename); //gets input if needed
	}
	cout << "Superhero team created!"<<endl; // means linked list is created
	while (choice != 5) { //loop for program until choice is 5
		choice = getMenuChoice();
		if (choice == 1) { //shows team
			showTeam(head);
		}
		if (choice == 2) { //deploys hero
			deployHero(head);
		}
		if (choice == 3) { //removes target hero
			removeHero(head);
		}
		if (choice == 4) { //rearranges team
			rearrangeTeam(head);
		}
	}
	destroyList(head); //destroys list
	cout << "The team is ready for its next mission!" << endl; //prints when program is done
}
/**
* gets the users choice and returns it
**/
int getMenuChoice() {
	cout << "1) Show the team" << endl << "2) Deploy a superhero" << endl << "3) Remove a superhero" << endl << "4) Rearrange the team" << endl << "5) Quit" << endl; //prints menu
	int choice;
	cout << "\nEnter your option: "; 
	cin >> choice; //user input
	while (choice > 5 || choice < 1) {
		cout << "\nInvalid choice. Enter again: " << endl; //returns this if too big or small
		cin >> choice;
	}
		return choice;
}
/**
* gets the file and builds linked list
**/
Heros* buildTeam(string filename) {
	ifstream inFile(filename.c_str()); //opens file
	if (!inFile) { //checks if file opened
		return NULL;
	}
	Heros* head = NULL; //sets head to null
	Heros* tail = NULL; //sets tail to null
	string line;
	string name; //strings for line,name,role
	string role;
	int del; //delimeter for |
	while (getline(inFile, line)) { //loop to read in data
		del = line.find('|'); //gets index of the delimeter
		name = line.substr(0, del); //gets the name which is from the beginning until the delimeter
		role = line.substr(del + 1); //gets the role which is after the delimeter till the end
		Heros* pnew = new Heros; //new heros for inserting at the end
		pnew->name = name; //sets pnews hero name
		pnew->role = role; //sets pnew hero role
		pnew->next = NULL; //sets pnew next to being null
		if (head == NULL) { //if head is null it sets it to pnew and tail to pnew
			head = pnew;
			tail = pnew;
		}
		else {
			tail->next = pnew; // if not empty then it fills the linked list in by tail next being the pnew 
			tail = pnew; //then making the tail be pnew which is the new item
		}
		COUNT++; //adds one to superhero count
	}
	return head;
}
/**
* prints the team
**/
void showTeam(Heros* head) {
	cout << "------------------------------------" << endl; //header for printing list off
	Heros* walker = head;//walker for traversing
	int index = 1; //index of the superheo
	while (walker != NULL) { //loop for printing
		cout << index << ")" << left<< setw(18) << walker->name << walker->role << endl; //prints index,name,and role with formatting
		walker = walker->next; // moves to next node
		index++;//adds one to index
	}
	cout << "------------------------------------" << endl; //footer for printing list off
}
/**
* deploys a hero but dosent remove from list
**/
void deployHero(Heros* head) {
	int heroNum;
	cout << "Enter the superhero number(1-" << COUNT << "): "<<endl;
	cin >> heroNum;//gets user input
	Heros* walker = head;
	while (heroNum > COUNT || heroNum < 1) { //validates user input
		cout << "Invalid choice. Enter again: " << endl;
		cin >> heroNum;
	}
	for (int i = 1; i < heroNum; i++) { //gets to the target hero
		walker = walker->next; //moves one by one through each node
	}
		cout << walker->name << " has been deployed role is " << walker->role << endl; //gets the heros name and role and prints
	
}
/**
* removes a hero from list by getting target
**/
Heros* removeHero(Heros* &head) {
	int remove;
	cout << "Enter the superhero number(1-"<<COUNT<<"): "<<endl;
	cin >> remove;//user input
	if (remove < 0 || remove > COUNT) { //makes sure input is inbounds
		cout << "Invalid number."<<endl;
		return head;
	}
	if (remove == 1) { //if you remove the first hero
		Heros* temp = head; //makes temp that equals head
		head = head->next; //sets head to head next
		cout << temp->name << " has been removed from the team!" << endl; //prints the temp hero which is the removed one
		delete temp; //deletes the name and stuff with temp
		COUNT--; //removes one from count
		temp = NULL; //sets temp to null
		return head;
	}
	Heros* cur = head; //makes cur equal to head
	Heros* pre = NULL; //makes pre to null
	for (int i = 1; i < remove; i++) { //goes to target
		pre = cur; //sets pre to cur
		cur = cur->next; //then makes cur to cur->next which is next node
		if (cur == NULL) { //if cur is null then out of bounds
			cout << "Invalid number." << endl;
			return head;
		}
	}
	pre->next = cur->next; // sets pre next to cur next which deletes the item inbetween
	cout << cur->name << " has been removed from the team!" << endl; //prints removed hero name
	delete cur; //delets the cur value
	COUNT--; //removes hero from count
	cur = NULL; //sets cur and pre to null
	pre = NULL;
	return head;

}
/**
* rearranges team with pointer manipulation
**/
Heros* rearrangeTeam(Heros* &head) {
	int start;
	int end;
	cout << "Enter the starting superhero number (1-"<<COUNT<<"): " << endl;
	cin >> start; //user input
	cout << "Enter the ending superhero number (1-"<<COUNT<<"): " << endl;
	cin >> end; //user input
	while (start < 1 || end > COUNT || end < start) { //checks if valid input
		cout << "Invalid number. Enter start: " << endl;
		cin >> start;
		cout << "Enter end: " << endl;
		cin >> end;
	}
	if (start == 1) { //dont change if they use 1 for start
		cout << "Team rearranged!" << endl;
		return head;
	}

	Heros* preStarts = NULL; //sets new hero to null
	Heros* starts = head; //sets starts to head
	for (int i = 1; i < start; i++) {
		preStarts = starts; //sets prestart to starts
		starts = starts->next; //sets starts to the next hero
	} 
	Heros* ends = starts; //sets the ends to starts
	for (int i = start; i < end; i++) {
		ends = ends->next; //sets ends to ends next until reaches end
	}
	preStarts->next = ends->next; //sets prestart next to ends next
	ends->next = head; //sets ends next to the head
	head = starts; //sets starts to head
	cout << "Team rearranged!" << endl;
	return head;
	
}
/**
* destroys the list by deleting first node repeatedly
**/
Heros* destroyList(Heros* &head) {
	while (head != NULL) {
		Heros* tmp = head;
		head = head->next;
		delete tmp; //detes first node
		tmp = NULL;
	}
	return head;
}
