// Clone Of a Clone Lab.cpp Adam Morales
//
#include <string>	
#include <iostream>
using namespace std;




class person{

private:
	string* name;
	double* height;
	int* age;
	int* cloneNumber;


public: 
	
	person(string n, double h, int a) {
		name =new string (n);
		height =new double (h);
		age =new int (a);
		cloneNumber =new int (0);
	}

	person(const person& other) {
		name = new string(*other.name);// Deep copy of person Attributes 
		height = new double(*other.height);
		age = new int(*other.age);
		cloneNumber = new int(*other.cloneNumber + 1);

		applyMutation();
	}

	void applyMutation() {
		int chance = *cloneNumber * 10;
		if (chance > 100) {
			chance = 100;

	}

		int randomValue = rand() % 100;// Generate a random value between 0 and 99, if it's less than the chance, apply mutation, increasingly likely as the clone number increases
		if (randomValue < chance) {
			
			double heightChange = (rand() % 1001 - 500) / 100.0;
			*height += heightChange;

			int ageChange = (rand() % 41) - 20;
			*age += ageChange;

			if (!name->empty()) {// Ensure name is not empty before mutating
				int numChanges = rand() % name->length() + 1; 

				for (int i = 0; i < numChanges; i++) {
					int index = rand() % name->length();
					(*name)[index] = 'a' + (rand() % 26);
				}
			}
		}
	 }

		
	person& operator=(const person& other) {// Assignment operator to handle self-assignment and deep copy
		if (this == &other) {// Check for self-assignment
			return *this;
		}

		string* newName = new string(*other.name);// Deep copy of person Attributes
			double* newHeight = new double(*other.height);
			int* newAge = new int(*other.age);
			int* newCloneNumber = new int(*other.cloneNumber);


			delete name;// Clean up existing resources
		delete height;
		delete age;
		delete cloneNumber;

		name = newName;// Assign new values to the current object
		height = newHeight;
		age = newAge;
		cloneNumber = newCloneNumber;


		
		return *this;// Return the current object to allow for chained assignments
	}

	~person() {// Destructor to clean up dynamically allocated memory
		delete name;
		delete height;
		delete age;
		delete cloneNumber;
	}


	void print() const {
		cout << "Name: " << *name << endl;
		cout << "Height: " << *height << endl;
		cout << "Age: " << *age << endl;
		cout << "Clone Number: " << *cloneNumber << endl;
	}

};





int main()
{
	
	cout << "Testing Alice, 5.5 ft, 30 years old\n";
	person p("Alice", 5.5, 30);

	for (int i = 0; i < 10; i++) {
		p = person(p);

		p.print();
		cout << "\n";
	}



	cout<<"\nNow Testing Bob, 6.0 ft, 25 years old\n";
	person ph("Bob", 6.0, 25);
	for (int i = 0; i < 10; i++) {
		ph = person(ph);
		ph.print();
		cout << "\n";
	}


}