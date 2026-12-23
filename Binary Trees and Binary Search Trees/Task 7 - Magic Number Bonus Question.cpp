#include <iostream>
using namespace std;

int findLargest(int arr[], int n) {
	if (n == 1)
		return arr[0];

	int largest = findLargest(arr, n - 1);

	if (arr[n - 1] > largest)
		return arr[n - 1];

	return largest;
}

bool subsetSum(int arr[], int n, int target) {
	if (target == 0)
		return true;

	if (n == 0)
		return false;

	if (arr[n - 1] > target)
		return subsetSum(arr, n - 1, target);

	return subsetSum(arr, n - 1, target - arr[n - 1]) ||
		subsetSum(arr, n - 1, target);
}

bool checkMagic(int arr[], int n, int candidate) {
	if (n == 0)
		return false;

	if (arr[n - 1] == candidate)
		return checkMagic(arr, n - 1, candidate);

	return subsetSum(arr, n, candidate);
}

int findMagic(int arr[], int n) {
	if (n <= 1)
		return -1;

	int largest = findLargest(arr, n);

	if (checkMagic(arr, n, largest))
		return largest;

	int index = -1;

	for (int i = 0; i < n; i++) {
		if (arr[i] == largest) {
			index = i;
			break;
		}
	}

	int temp = arr[index];
	arr[index] = arr[n - 1];
	arr[n - 1] = temp;

	return findMagic(arr, n - 1);
}

int main() {
	int n;

	cout << "Enter number of elements: ";
	cin >> n;

	int* arr = new int[n];

	cout << "Enter positive integers: ";

	for (int i = 0; i < n; i++) {
		cin >> arr[i];
	}

	int result = findMagic(arr, n);

	if (result != -1) {
		cout << "Magic Number: " << result << endl;
	}
	else {
		cout << "No Magic Number exists." << endl;
	}

	delete[] arr;

	return 0;
}