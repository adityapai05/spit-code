#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

class AVLTree
{
private:
    struct Node
    {
        int patientID;
        string name;
        int age;
        string diagnosis;

        int height;
        Node *left;
        Node *right;

        Node(int patientID, string name, int age, string diagnosis)
        {
            this->patientID = patientID;
            this->name = name;
            this->age = age;
            this->diagnosis = diagnosis;

            height = 1;
            left = nullptr;
            right = nullptr;
        }
    };

    Node *root;

public:
    AVLTree()
    {
        root = nullptr;
    }

    // AVL Utility Methods

    int getHeight(Node *node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        return node->height;
    }

    int getBalanceFactor(Node *node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        return getHeight(node->left) - getHeight(node->right);
    }

    void updateHeight(Node *node)
    {
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }

    Node *leftRotate(Node *node)
    {
        Node *temp = node->right;
        node->right = temp->left;
        temp->left = node;
        updateHeight(node);
        updateHeight(temp);
        return temp;
    }

    Node *rightRotate(Node *node)
    {
        Node *temp = node->left;
        node->left = temp->right;
        temp->right = node;
        updateHeight(node);
        updateHeight(temp);
        return temp;
    }

    Node *balance(Node *node)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        if (getBalanceFactor(node) > 1 && getBalanceFactor(node->left) >= 0)
        {
            return rightRotate(node);
        }
        if (getBalanceFactor(node) < -1 && getBalanceFactor(node->right) <= 0)
        {
            return leftRotate(node);
        }
        if (getBalanceFactor(node) > 1 && getBalanceFactor(node->left) < 0)
        {
            node->left = leftRotate(node);
            return rightRotate(node);
        }
        if (getBalanceFactor(node) < -1 && getBalanceFactor(node->right) > 0)
        {
            node->right = rightRotate(node);
            return leftRotate(node);
        }
        return node;
    }

    // Patient Record Operations

    Node *insert(Node *node, int patientID, string name,
                 int age, string diagnosis)
    {
        if (node == nullptr)
        {
            return new Node(patientID, name, age, diagnosis);
        }
        if (patientID == node->patientID)
        {
            return node;
        }
        else if (patientID < node->patientID)
        {
            node->left = insert(node->left, patientID, name, age, diagnosis);
        }
        else if (patientID > node->patientID)
        {
            node->right = insert(node->right, patientID, name, age, diagnosis);
        }
        else
        {
            return node;
        }
        updateHeight(node);
        return balance(node);
    }

    Node *getMin(Node *node)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        while (node->left != nullptr)
        {
            node = node->left;
        }
        return node;
    }

    Node *remove(Node *node, int patientID)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        if (patientID == node->patientID)
        {
            if (node->left == nullptr || node->right == nullptr)
            {
                Node *temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }
            else
            {
                Node *temp = getMin(node->right);
                node->patientID = temp->patientID;
                node->name = temp->name;
                node->age = temp->age;
                node->diagnosis = temp->diagnosis;
                node->right = remove(node->right, patientID);
            }
        }
        else if (patientID < node->patientID)
        {
            node->left = remove(node->left, patientID);
        }
        else if (patientID > node->patientID)
        {
            node->right = remove(node->right, patientID);
        }
        else
        {
            return node;
        }
        updateHeight(node);
        return balance(node);
    }

    Node *search(Node *node, int patientID)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        if (node->patientID == patientID)
        {
            return node;
        }
        else if (node->patientID > patientID)
        {
            return search(node->left, patientID);
        }
        else
        {
            return search(node->right, patientID);
        }
    }

    // Traversals

    void inorder(Node *node)
    {
        if (node == nullptr)
        {
            return;
        }

        inorder(node->left);
        displayPatient(node);
        inorder(node->right);
    }

    void preorder(Node *node)
    {
        if (node == nullptr)
        {
            return;
        }

        displayPatient(node);
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node *node)
    {
        if (node == nullptr)
        {
            return;
        }

        postorder(node->left);
        postorder(node->right);
        displayPatient(node);
    }

    // Display Patient Details

    void displayPatient(Node *node)
    {
        if (node == nullptr)
        {
            cout << "Patient not found!" << endl;
            return;
        }

        cout << "\nPatient ID : " << node->patientID;
        cout << "\nName       : " << node->name;
        cout << "\nAge        : " << node->age;
        cout << "\nDiagnosis  : " << node->diagnosis;
        cout << "\n------------------------------\n";
    }

    // Wrapper Methods

    void insert(int patientID, string name,
                int age, string diagnosis)
    {
        root = insert(root, patientID, name, age, diagnosis);
    }

    void remove(int patientID)
    {
        root = remove(root, patientID);
    }

    void search(int patientID)
    {
        Node *patient = search(root, patientID);
        displayPatient(patient);
    }

    int getHeight()
    {
        return getHeight(root);
    }

    void inorder()
    {
        inorder(root);
        cout << endl;
    }

    void preorder()
    {
        preorder(root);
        cout << endl;
    }

    void postorder()
    {
        postorder(root);
        cout << endl;
    }
};

int main()
{
    AVLTree tree;

    int choice;
    int patientID, age;
    string name, diagnosis;

    do
    {
        cout << "\n====== HOSPITAL PATIENT RECORDS ======\n";
        cout << "1. Add Patient\n";
        cout << "2. Delete Patient\n";
        cout << "3. Search Patient\n";
        cout << "4. Display Patients (Inorder)\n";
        cout << "5. Display Patients (Preorder)\n";
        cout << "6. Display Patients (Postorder)\n";
        cout << "7. Get Tree Height\n";
        cout << "0. Exit\n";
        cout << "======================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            return 0;
        }

        switch (choice)
        {
        case 1:
            cout << "Enter Patient ID: ";
            cin >> patientID;

            cout << "Enter Patient Name: ";
            getline(cin >> ws, name);

            cout << "Enter Patient Age: ";
            cin >> age;

            cout << "Enter Diagnosis: ";
            getline(cin >> ws, diagnosis);

            tree.insert(patientID, name, age, diagnosis);
            break;

        case 2:
            cout << "Enter Patient ID to delete: ";
            cin >> patientID;

            tree.remove(patientID);
            break;

        case 3:
            cout << "Enter Patient ID to search: ";
            cin >> patientID;

            tree.search(patientID);
            break;

        case 4:
            cout << "\nPatient Records (Inorder):\n";
            tree.inorder();
            break;

        case 5:
            cout << "\nPatient Records (Preorder):\n";
            tree.preorder();
            break;

        case 6:
            cout << "\nPatient Records (Postorder):\n";
            tree.postorder();
            break;

        case 7:
            cout << "Tree Height: " << tree.getHeight() << endl;
            break;

        case 0:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}