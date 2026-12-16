
#include <iostream>
using namespace std;

int findMax(int arr[], int size)
{
	if (size == 1)
		return arr[0];

	int max = findMax(arr, size - 1);

	if (arr[size - 1] > max)
		return arr[size - 1];

	return max;
}

int subsetSum(int arr[], int size, int target)
{
	if (target == 0)
		return 1;

	if (size == 0 || target < 0)
		return 0;

	return subsetSum(arr, size - 1, target - arr[size - 1])
		|| subsetSum(arr, size - 1, target);
}

int checkMagic(int arr[], int size, int max)
{
	if (size <= 1)
		return -1;

	int index = findIndex(arr, size, max);

	return checkMagicHelper(arr, size, index, max);
}

int findIndex(int arr[], int size, int value)
{
	if (size == 0)
		return -1;

	if (arr[size - 1] == value)
		return size - 1;

	return findIndex(arr, size - 1, value);
}

int checkMagicHelper(int arr[], int size, int index, int max)
{
	if (index == -1)
		return -1;

	int result = subsetSum(arr, size, max);

	return result;
}

int findMagic(int arr[], int size)
{
	if (size <= 1)
		return -1;

	int max = findMax(arr, size);
	int index = findIndex(arr, size, max);

	if (subsetSumWithoutMax(arr, size, index, max))
		return max;

	int newArrSize = size - 1;
	int newArr[100];

	return findMagicHelper(arr, size, index, newArr, newArrSize);
}

bool subsetSumWithoutMax(int arr[], int size, int index, int target)
{
	if (size == 0)
		return false;

	if (index == size - 1)
	{
		int temp[100];
		copyArray(arr, temp, size, index);
		return subsetSum(temp, size - 1, target);
	}

	int temp[100];
	copyArray(arr, temp, size, index);
	return subsetSum(temp, size - 1, target);
}

void copyArray(int arr[], int temp[], int size, int skip, int i = 0, int j = 0)
{
	if (i == size)
		return;

	if (i == skip)
		copyArray(arr, temp, size, skip, i + 1, j);
	else
	{
		temp[j] = arr[i];
		copyArray(arr, temp, size, skip, i + 1, j + 1);
	}
}

int findMagicHelper(int arr[], int size, int index, int temp[], int newSize)
{
	copyArray(arr, temp, size, index);
	return findMagic(temp, newSize);
}

int main()
{
	int arr[] = { 2, 3, 5, 8, 13 };
	int size = 5;

	int result = findMagic(arr, size);

	if (result != -1)
		cout << "Magic Number: " << result << endl;
	else
		cout << "No Magic Number Found!" << endl;

	system("pause");
	return 0;
}
