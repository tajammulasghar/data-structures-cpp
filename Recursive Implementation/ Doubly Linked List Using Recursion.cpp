
#include <iostream>
using namespace std;

struct Node
{
	int data;
	Node* prev;
	Node* next;
};

Node* insertBeginning(Node* head, int value)
{
	Node* newNode = new Node();
	newNode->data = value;
	newNode->prev = NULL;
	newNode->next = head;

	if (head != NULL)
		head->prev = newNode;

	return newNode;
}

Node* insertEnd(Node* head, int value)
{
	if (head == NULL)
	{
		Node* newNode = new Node();
		newNode->data = value;
		newNode->prev = NULL;
		newNode->next = NULL;
		return newNode;
	}

	head->next = insertEnd(head->next, value);

	if (head->next != NULL)
		head->next->prev = head;

	return head;
}

Node* insertPosition(Node* head, int value, int pos)
{
	if (pos < 1)
		return head;

	if (pos == 1)
		return insertBeginning(head, value);

	if (head == NULL)
	{
		cout << "Invalid position!" << endl;
		return NULL;
	}

	head->next = insertPosition(head->next, value, pos - 1);

	if (head->next != NULL)
		head->next->prev = head;

	return head;
}

Node* deleteValue(Node* head, int value)
{
	if (head == NULL)
	{
		cout << "Value not found!" << endl;
		return NULL;
	}

	if (head->data == value)
	{
		Node* temp = head->next;

		if (temp != NULL)
			temp->prev = NULL;

		delete head;
		return temp;
	}

	head->next = deleteValue(head->next, value);

	if (head->next != NULL)
		head->next->prev = head;

	return head;
}

Node* deletePosition(Node* head, int pos)
{
	if (pos < 1 || head == NULL)
	{
		cout << "Invalid position!" << endl;
		return head;
	}

	if (pos == 1)
	{
		Node* temp = head->next;

		if (temp != NULL)
			temp->prev = NULL;

		delete head;
		return temp;
	}

	head->next = deletePosition(head->next, pos - 1);

	if (head->next != NULL)
		head->next->prev = head;

	return head;
}

int search(Node* head, int value, int pos = 1)
{
	if (head == NULL)
		return -1;

	if (head->data == value)
		return pos;

	return search(head->next, value, pos + 1);
}

void printForward(Node* head)
{
	if (head == NULL)
	{
		cout << "NULL" << endl;
		return;
	}

	cout << head->data << " <-> ";
	printForward(head->next);
}

void printReverse(Node* head)
{
	if (head == NULL)
		return;

	if (head->next != NULL)
	{
		printReverse(head->next);
	}
	else
	{
		cout << "NULL <-> ";
	}

	cout << head->data << " <-> ";
}

Node* getLast(Node* head)
{
	if (head == NULL || head->next == NULL)
		return head;

	return getLast(head->next);
}

bool checkPalindrome(Node* left, Node* right)
{
	if (left == NULL || right == NULL)
		return true;

	if (left == right || left->next == right)
		return true;

	if (left->data != right->data)
		return false;

	return checkPalindrome(left->next, right->prev);
}

void freeList(Node* head)
{
	if (head == NULL)
		return;

	Node* temp = head->next;
	delete head;
	freeList(temp);
}

int main()
{
	Node* head = NULL;

	head = insertBeginning(head, 10);
	head = insertEnd(head, 20);
	head = insertEnd(head, 30);
	head = insertEnd(head, 20);
	head = insertEnd(head, 10);

	cout << "Doubly Linked List:" << endl;
	printForward(head);

	cout << "\nReverse Order:" << endl;
	Node* last = getLast(head);
	printReverse(last);
	cout << "NULL" << endl;

	cout << "\nInsert 15 at Position 3:" << endl;
	head = insertPosition(head, 15, 3);
	printForward(head);

	cout << "\nDelete Value 15:" << endl;
	head = deleteValue(head, 15);
	printForward(head);

	cout << "\nDelete Node at Position 2:" << endl;
	head = deletePosition(head, 2);
	printForward(head);

	cout << "\nSearch for 30:" << endl;
	int result = search(head, 30);

	if (result != -1)
		cout << "Found at position: " << result << endl;
	else
		cout << "Value not found!" << endl;

	cout << "\nPalindrome Check:" << endl;

	last = getLast(head);

	if (checkPalindrome(head, last))
		cout << "The list is a Palindrome." << endl;
	else
		cout << "The list is not a Palindrome." << endl;

	freeList(head);

	system("pause");
	return 0;
}
