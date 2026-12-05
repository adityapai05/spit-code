#include <iostream>
#include <algorithm>
using namespace std;

class AVLTree
{
private:
    struct Node
    {
        int data;
        int height;
        Node *left;
        Node *right;

        Node(int data)
        {
            this->data = data;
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
        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));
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

        // LL Case
        if (getBalanceFactor(node) > 1 &&
            getBalanceFactor(node->left) >= 0)
        {
            return rightRotate(node);
        }

        // RR Case
        if (getBalanceFactor(node) < -1 &&
            getBalanceFactor(node->right) <= 0)
        {
            return leftRotate(node);
        }

        // LR Case
        if (getBalanceFactor(node) > 1 &&
            getBalanceFactor(node->left) < 0)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RL Case
        if (getBalanceFactor(node) < -1 &&
            getBalanceFactor(node->right) > 0)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node *insert(Node *node, int data)
    {
        if (node == nullptr)
        {
            return new Node(data);
        }

        if (data == node->data)
        {
            return node;
        }
        else if (data < node->data)
        {
            node->left = insert(node->left, data);
        }
        else if (data > node->data)
        {
            node->right = insert(node->right, data);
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

    void inorder(Node *node)
    {
        if (node == nullptr)
        {
            return;
        }

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node *node)
    {
        if (node == nullptr)
        {
            return;
        }

        cout << node->data << " ";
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
        cout << node->data << " ";
    }

    // Wrapper Methods

    void insert(int data)
    {
        root = insert(root, data);
        cout << "Preorder: ";
        preorder();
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

    int choice, data;

    do
    {
        cout << "\n========== AVL TREE ==========\n";
        cout << "1. Insert\n";
        cout << "2. Inorder Traversal\n";
        cout << "3. Preorder Traversal\n";
        cout << "4. Postorder Traversal\n";
        cout << "5. Get Tree Height\n";
        cout << "0. Exit\n";
        cout << "==============================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            return 0;
        }

        switch (choice)
        {
        case 1:
            cout << "Enter data: ";
            if (!(cin >> data))
            {
                return 0;
            }
            tree.insert(data);
            break;

        case 2:
            cout << "Inorder: ";
            tree.inorder();
            break;

        case 3:
            cout << "Preorder: ";
            tree.preorder();
            break;

        case 4:
            cout << "Postorder: ";
            tree.postorder();
            break;

        case 5:
            cout << "Tree Height: "
                 << tree.getHeight() << endl;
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