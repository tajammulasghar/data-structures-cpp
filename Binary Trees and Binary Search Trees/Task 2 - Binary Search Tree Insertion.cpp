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

void inorder(Node* root) {
	if (root == NULL)
		return;

	inorder(root->left);
	cout << root->data << " ";
	inorder(root->right);
}

int main() {
	Node* root = NULL;
	int n, value;

	cout << "How many values do you want to insert? ";
	cin >> n;

	for (int i = 0; i < n; i++) {
		cout << "Enter value: ";
		cin >> value;

		root = insert(root, value);
	}

	cout << "BST in ascending order: ";
	inorder(root);

	cout << endl;

	return 0;
}