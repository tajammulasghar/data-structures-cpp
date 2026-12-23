#include <iostream>
using namespace std;

struct Node {
	int data;
	Node* left;
	Node* right;
};

void inorder(Node* root) {
	if (root == NULL)
		return;

	inorder(root->left);
	cout << root->data << " ";
	inorder(root->right);
}

void preorder(Node* root) {
	if (root == NULL)
		return;

	cout << root->data << " ";
	preorder(root->left);
	preorder(root->right);
}

void postorder(Node* root) {
	if (root == NULL)
		return;

	postorder(root->left);
	postorder(root->right);
	cout << root->data << " ";
}

int main() {
	Node* root = new Node{ 1, NULL, NULL };

	root->left = new Node{ 2, NULL, NULL };
	root->right = new Node{ 3, NULL, NULL };

	root->left->left = new Node{ 4, NULL, NULL };
	root->left->right = new Node{ 5, NULL, NULL };

	root->right->left = new Node{ 6, NULL, NULL };
	root->right->right = new Node{ 7, NULL, NULL };

	cout << "In-order Traversal: ";
	inorder(root);

	cout << endl;

	cout << "Pre-order Traversal: ";
	preorder(root);

	cout << endl;

	cout << "Post-order Traversal: ";
	postorder(root);

	cout << endl;

	return 0;
}