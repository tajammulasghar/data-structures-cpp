
#include <iostream>
using namespace std;


int calculateSum(int arr[], int size)
{
	
	if (size == 0)
	{
		return 0;
	}


	return arr[size - 1] + calculateSum(arr, size - 1);
}

int main()
{
	int arr[] = { 10, 20, 30, 40, 50 };
	int size = 5;

	int sum = calculateSum(arr, size);

	cout << "Sum of array elements = " << sum << endl;

	system("pause");
	return 0;
}
