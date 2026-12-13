// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Andrew Bennett
//
// Write your program in this file. Your program must use variables,
// if/else, a loop, functions, at least one array, a pointer, a
// reference, std::string, a struct, iostream, iomanip (including setw),
// and one additional library from Week 15: fstream, cctype, or rand.
// Classes, the vector container, and images are not allowed.

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>

using std::cin;
using std::cout;
using std::left;
using std::right;
using std::setw;
using std::setprecision;
using std::fixed;
using std::endl;
using std::string;

//Personal Expense Report
//Planned Features:
//check total expenses for a category
//check total overall expenses
//list expenses

struct Expense {
  string category;
  int amount;
};

void printExpense(Expense* toPrint) {
  // needed to put the dereference in parenthesis here in order to access the member variables
  // because the . operator has higher priority than * dereference so it was trying to access members of the address
  cout  << left << setw(16) << (*toPrint).category << right << setw(6) << (*toPrint).amount << endl;
}

// populate the categories array with all manually created categories
void populateCategories(string arrayToPopulate[], int& arraySize)
{
  arrayToPopulate[0] = "Bills";
  arrayToPopulate[1] = "Grocery";
  arrayToPopulate[2] = "Entertainment";
  arrayToPopulate[3] = "Saving";
  //set array size based on how many categories youve added - wanted to do it here rather than in main because
  //this is where categories would be added or removed so anyone doing that would have it on the mind and be more
  //likely to remember to update the arraySize
  arraySize = 4;
}

//iterate through the array and add up the some of expense in the selected category
int categoryTotal(string chosenCategory, Expense budgetArray[], int arraySize)
{
  int sum = 0;
  
  for(int i = 0; i < arraySize; i++)
  {
    if(budgetArray[i].category == chosenCategory)
    {
      sum = sum + budgetArray[i].amount;
    }
  }

  return sum;
}

// iterate throguh the array and add up the sum of all expenses
int overallTotal(Expense budgetArray[], int arraySize)
{
  int sum = 0;

  for(int i = 0; i < arraySize; i++)
  {
    sum = sum + budgetArray[i].amount;
  }

  return sum;
}

// takes user input to added a new expense to the budget planner
void addNewExpense(string categoryList[],int catListSize, Expense& currentExpense)
{
  bool end = false;
  bool haveCategory = false;
  int catInput = 0;
  int amntInput = 0;

  do
  {
    do 
    {
      for(int i = 0; i < catListSize; i++)
      {
        cout << "Select the appropriate category for the current expense: " << endl;
        cout << i + 1 << " for " << categoryList[i] << endl;
      }

      cout << "5 to exit" << endl;
      cin >> catInput;

      if (catInput == 1 || catInput == 2 || catInput == 3 || catInput == 4)
      {
        currentExpense.category = categoryList[catInput - 1];
        haveCategory = true;
      }

      else if(catInput == 5)
      {
        end = true;
        haveCategory = true;
      }

      else
      {
        cout << "Invalid input, try again" << endl;
      }
    }while(haveCategory == false);

    cout << "How much was this expense? ";
    cin >> amntInput;
    currentExpense.amount = amntInput;
    end = true;
  }while (end == false);

}

void menuOperation(Expense budgetArray[], int arraySize)
{
  int menuInput = 0;
  bool menuEnd = false;

  do
  {
    cout << "What would you like to do next?" << endl;
    cout << "1 to list all expenses." << endl;
    cout << "2 to total the expenses for a category." << endl;
    cout << "3 to check overall expenses." << endl;
    cout << "4 to exit" << endl;
    cin >> menuInput;

    if(menuInput == 1)
    {
      cout << left << setw(16) << "Category" << right << setw(6) << "Amount" << endl;
      for(int i = 0; i < arraySize; i++)
      {      
        printExpense(&budgetArray[i]);
      }    
    }

    else if(menuInput == 2)
    {
      int catInput = 0;
      cout << "Select the category you want the total for" << endl;
      cout << "1 for Bills" << endl;
      cout << "2 for Grocery" << endl;
      cout << "3 for Entertainment" << endl;
      cout << "4 for Saving" << endl;
      cin >> catInput;

      if(catInput == 1)
      {
        cout << categoryTotal("Bills", budgetArray, arraySize) << endl;
      }
      else if(catInput == 2)
      {
        cout << categoryTotal("Grocery", budgetArray, arraySize) << endl;
      }
      else if(catInput == 3)
      {
        cout << categoryTotal("Entertainment", budgetArray, arraySize) << endl;
      }
      else if(catInput == 4)
      {
        cout << categoryTotal("Saving", budgetArray, arraySize) << endl;
      }
      else
      {
        cout << "Invalid input, Try again." << endl;
      }

    }

    else if(menuInput == 3)
    {
      cout << overallTotal(budgetArray, arraySize) << endl;
    }

    else if(menuInput == 4)
    {
      menuEnd = true;
    }

    else
    {
      cout << "Invalid input, try again." << endl;
    }
  }while (menuEnd == false);
}

int main() {
  //Randomly select how many expenses will be input
  srand(static_cast<unsigned>(time(nullptr)));
  int N = rand() % 5 + 1;

  int M = 0;

  // generate an array of expense categories
  string categories[4];
  populateCategories(categories, M);

  Expense budget[N];

  char input;
  bool end = false;
  bool exited = false;

  do
  {
    cout << "Input " << N << " expenses." << endl;
    cout << "Would you like to input expenses Y/N?" << endl;
    cin >> input;

    if(input == 'Y' || input == 'y')
    {
      for(int i = 0; i < N; i++)
      {
        addNewExpense(categories, M, budget[i]);
      }
      end = true;
    }

    else if(input == 'N' || input == 'n')
    {
      exited = true;
      end = true;
    }

    else
    {
      cout << "Invalid input, try again" << endl;
    }
  } while (end == false);
  
  // if answer was no then exit program
  if(exited == true)
  {
    return 0;
  }

  menuOperation(budget, N);  

  return 0;
}
