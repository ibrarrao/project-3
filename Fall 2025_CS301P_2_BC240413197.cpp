#include <iostream>
using namespace std;

class Node {
private:
    int data;
    Node* left;
    Node* right;
public:
    Node(int d) {
        data = d;
        left = right = NULL;
    }

    int getData() { return data; }
    Node* getLeft() { return left; }
    Node* getRight() { return right; }

    void setData(int d) { data = d; }
    void setLeft(Node* l) { left = l; }
    void setRight(Node* r) { right = r; }
};

class BST {
private:
    Node* root;

    // INSERT
    Node* insertRec(Node* root, int value) {
        if (root == NULL)
            return new Node(value);

        if (value < root->getData())
            root->setLeft(insertRec(root->getLeft(), value));
        else if (value > root->getData())
            root->setRight(insertRec(root->getRight(), value));

        return root;
    }

    // DELETE
    Node* deleteRec(Node* root, int value) {
        if (root == NULL)
            return root;

        if (value < root->getData()) {
            root->setLeft(deleteRec(root->getLeft(), value));
        }
        else if (value > root->getData()) {
            root->setRight(deleteRec(root->getRight(), value));
        }
        else {
            // No child or one child
            if (root->getLeft() == NULL) {
                Node* temp = root->getRight();
                delete root;
                return temp;
            }
            else if (root->getRight() == NULL) {
                Node* temp = root->getLeft();
                delete root;
                return temp;
            }

            // Two children
            Node* temp = root->getRight();
            while (temp->getLeft() != NULL)
                temp = temp->getLeft();

            root->setData(temp->getData());
            root->setRight(deleteRec(root->getRight(), temp->getData()));
        }
        return root;
    }

    // SEARCH
    Node* searchRec(Node* root, int value) {
        if (root == NULL || root->getData() == value)
            return root;

        if (value < root->getData())
            return searchRec(root->getLeft(), value);

        return searchRec(root->getRight(), value);
    }

    // FIND MAX
    int findMaxNum() {
        if (root == NULL)
            return -1;

        Node* current = root;
        while (current->getRight() != NULL)
            current = current->getRight();

        return current->getData();
    }

public:
    BST() { root = NULL; }

    void insert(int value) { root = insertRec(root, value); }
    void remove(int value) { root = deleteRec(root, value); }
    bool search(int value) { return (searchRec(root, value) != NULL); }
    int findMax() { return findMaxNum(); }

    void inorder(Node* root) {
        if (root == NULL) return;
        inorder(root->getLeft());
        cout << root->getData() << " ";
        inorder(root->getRight());
    }

    void display() { inorder(root); }
};

int main() {
    // ?? Replace with your VUID
    string studentID = "BC240413197";

    cout << "---------------------------------------\n";
    cout << "Number Management System - " << studentID << "\n";
    cout << "---------------------------------------\n";

    BST tree;

    int numbers[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(numbers) / sizeof(numbers[0]);

    cout << "\nInsertion Data for BST        -> 50, 30, 70, 20, 40, 60, 80";

    for (int i = 0; i < n; i++)
        tree.insert(numbers[i]);

    cout << "\n\nBST inorder after insertion   : ";
    tree.display();

    tree.remove(30);
    cout << "\n\nBST inorder after 30 deletion : ";
    tree.display();

    int searchVal = 70;
    cout << "\n\nSearching for " << searchVal << "              : ";
    if (tree.search(searchVal))
        cout << "Found!\n\n";
    else
        cout << "Not Found!\n\n";

    cout << "BST max value                 : " << tree.findMax() << endl;

    return 0;
}
