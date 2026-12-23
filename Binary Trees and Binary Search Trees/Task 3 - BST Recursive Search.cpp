#include <iostream>
using namespace std;

struct Node {
	int data;
	Node* left;
	Node* right;
};

Node* insert(Node* root, int value) {
	if (root == NULL) {
		return new Node{ value, NULL, NULL };
	}

	if (value < root->data) {
		root->left = insert(root->left, value);
	}
	else if (value > root->data) {
		root->right = insert(root->right, value);
	}

	return root;
}

bool search(Node* root, int key) {
	if (root == NULL)
		return false;

	if (root->data == key)
		return true;

	if (key < root->data)
		return search(root->left, key);

	return search(root->right, key);
}

int main() {
	Node* root = NULL;
	int n, value, key;

	cout << "How many values do you want to insert? ";
	cin >> n;

	for (int i = 0; i < n; i++) {
		cout << "Enter value: ";
		cin >> value;

		root = insert(root, value);
	}

	cout << "Enter value to search: ";
	cin >> key;

	if (search(root, key)) {
		cout << key << " exists in the BST." << endl;
	}
	else {
		cout << key << " does not exist in the BST." << endl;
	}

	return 0;
}