//===
//	Libraries
//===

#include <iostream>

//===
//	Universal variables
//===

const int size = 10;
int comparison = 0;
int change = 0;

//===
//	Class definition
//===

class Array
{
private:
	int values[10];
public:
		//	This time I will initialize the values of the array (at 0)
		//	when the default constructor works.
	Array()
	{
		for(int i = 0; i < size; i ++)
		{
			this->values[i] = 0;
		}
	}
		//	Mix of getters and setters
	int* getValue()
	{
		return values;
	}

	const int* getValue() const
	{
		return values;
	}
};

//===
//	Prototyping
//===

bool isValidInt(const std::string& input);
void fillIn(Array& array);
void show(const Array& array);
void quickSort(Array& array, int l, int r);

//===
//	Start of program
//===

int main()
{
	Array array;

	std::string optionInput;
	int cursorPosition;
	bool hasBeenPopulated = false;
	bool hasbeenOrdered = false;

	do
	{
		std::cout << "PICK AN OPTION:\n"
				  << "1. ASSIGN VALUES\n"
				  << "2. ORDER VALUES\n"
				  << "3. SHOW VALUES\n"
				  << "4. SUMMARY\n"
				  << "5. EXIT\nOPTION:\t";

		std::getline(std::cin, optionInput);
		cursorPosition = std::stoi(optionInput);

		//	Menu
		switch(cursorPosition)
		{
		case 1:
			fillIn(array);
			hasBeenPopulated = true;
			break;
		case 2:
			if(!hasBeenPopulated)
			{
				std::cout << "\nError: The array hasn't been populated yet!\n"
						  << "Assign values first.\n\n";
				break;
			}
			comparison = 0;
			change = 0;
			quickSort(array, 0, size - 1);
			std::cout << "\nThe array has been arranged by quicksort method.\n\n";
			hasbeenOrdered = true;
			break;
		case 3:
			if(!hasBeenPopulated)
			{
				std::cout << "\nError: The array hasn't been populated yet!\n"
						  << "Assign values first.\n\n";
				break;
			}
			show(array);
			break;
		case 4:
			if(!hasbeenOrdered)
			{
				std::cout << "\nError: The array hasn't been ordered yet!\n"
						  << "Order values first.\n\n";
				break;
			}
			std::cout << "\nFor the last arrangement, " << comparison
					  << " value comparison has been made and " << change
					  << " changes has been made.\n\n";
			break;
		}
	}while(cursorPosition != 5);

	for(int i = 0; i < size; i ++)
	{
		std::cout << array.getValue()[i] << "|\t";
	}
	std::cout << "\n\n";

	//std::cout << "\npi\tp\ti\tl\tr\tj\n"
	//		  << "=========================================================\n";
	quickSort(array, 0, size - 1);

	std::cout << '\n';

	for(int i = 0; i < size; i ++)
	{
		std::cout << array.getValue()[i] << "|\t";
	}
	std::cout << '\n';

	return 0;
}

//===
//	Functions
//===

	//	Partition Function required for sorting
int partition(Array& array, int l, int r)
{
	int pivot = array.getValue()[r];
	int i = l - 1;

	//	Messaging
	//std::cout << "Partitioning from " << l << " to " << r << '\n';
	//std::cout << "Pivot: " << pivot << '\n';

	for(int j = l; j < r; j ++)
	{
		//	Messaging
		//std::cout << "j=" << j << " | comparing " << array.getValue()[j]
		//		  << " with pivot " << pivot << '\n';

		if(array.getValue()[j] <= pivot)
		{
			i ++;
			//	exchange of values.
			int tmp = array.getValue()[i];
			array.getValue()[i] = array.getValue()[j];
			array.getValue()[j] = tmp;

			change ++;
			//	Some Feedback
			//std::cout << "Swapped: ";
			//for (int k = 0; k < size; k++)
			//{
			//	std::cout << array.getValue()[k] << " ";	
			//}
			//std::cout << '\n';
		}
		comparison ++;
	}
	int tmp = array.getValue()[i + 1];
	array.getValue()[i + 1] = array.getValue()[r];
	array.getValue()[r] = tmp;
	change ++;

	//	"\npi\tp\ti\tl\tr\tj\n"
	//std::cout << i + 1 << '\t' << pivot << '\t' << i << '\t'
	//		  << l << '\t' << r << '\t' << '\n';

	//std::cout << "Pivot placed at position " << i + 1 << '\n';

	return i + 1;
}

	//	QuickSorting.

void quickSort(Array& array, int l, int r)
{
	if(l < r)
	{
		int pi = partition(array, l, r);	//	pivot index.
		quickSort(array, l, pi - 1);
		quickSort(array, pi + 1, r);
	}
}

	//	Populate the Array Method

void fillIn(Array& array)
{
	std::string input;
	std::cout << "Please, pick ten integer values to populate the array:\n";
	int count = 0;

	while(count < 10)
	{
		while(true)
		{
			std::cout << "Enter value " << count + 1 << ": ";
			std::getline(std::cin, input);
			if(isValidInt(input))
			{
				array.getValue()[count] =  std::stoi(input);
				break;
			}
			std::cout << "Invalid integer. Try again:\n";
		}
		count ++;
	}
	std::cout << "\nThe array has been populated correctly.\n\n";
	
	return;
}

	//	Show array info

void show(const Array& array)
{
	std::cout << "\n";

	for(int i = 0; i < 10; i ++)
	{
		std::cout << array.getValue()[i] << " | ";
	}
	std::cout << "\n\n";
	return;
}

//===
//	System Functions
//===

bool isValidInt(const std::string& input)
{
    if (input.empty()) return false;

    int start = 0;

    if (input[0] == '-' || input[0] == '+')
        start = 1;

    for (int i = start; i < input.size(); i ++)
    {
        if(!isdigit(input[i]))
        {
        	return false;
        }
    }

    return true;
}