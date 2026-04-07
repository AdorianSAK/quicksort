//===
//	Libraries
//===

#include <iostream>
#include <random>		//	For random generating numbers

//===
//	Universal variables
//===

const int size = 10;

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

void randomPopulate(Array& array);
void quickSort(Array& array, int l, int r);

//===
//	Start of program
//===

int main()
{
	Array array;

	randomPopulate(array);

	for(int i = 0; i < size; i ++)
	{
		std::cout << array.getValue()[i] << "|\t";
	}
	std::cout << '\n';

	quickSort(array, 0, size - 1);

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
	for(int j = l; j < r; j ++)
	{
		if(array.getValue()[j] <= pivot)
		{
			i ++;
			//	exchange of values.
			int tmp = array.getValue()[i];
			array.getValue()[i] = array.getValue()[j];
			array.getValue()[j] = tmp;
		}
	}
	int tmp = array.getValue()[i + 1];
	array.getValue()[i + 1] = array.getValue()[r];
	array.getValue()[r] = tmp;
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

	//	Not to repeat

		//	This should be used to properly populate the
		//	array without repeatin any values.

bool repeatingValue(const Array& array, int index)
{
	if(index == 0)	//	First value of an array.
	{
		return false;
	}
	for(int i = 0; i < index; i ++)
	{
		if(array.getValue()[i] == array.getValue()[index])
		{
			return true;
		}
	}
	return false;
}

	//	Random population

void randomPopulate(Array& array)
{
	std::random_device roll;
		//	This time I set the limit to 5 times the size.
	std::uniform_int_distribution<> sizeOfD(1, size * 5);
	for(int i = 0; i < size; i ++)
	{
		do
		{
			array.getValue()[i] = sizeOfD(roll);
		}while(repeatingValue(array, i));
	}	
}