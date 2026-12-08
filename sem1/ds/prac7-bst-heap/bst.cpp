#include <iostream>
#include <algorithm>
using namespace std;

class BST
{
private:
    struct Node
    {
        int data;
        Node *left;
        Node *right;

        Node(int data)
        {
            this->data = data;
            left = nullptr;
            right = nullptr;
        }
    };

    Node *root;

public:
    BST()
    {
        root = nullptr;
    }

    Node *insert(Node *node, int data)
    {
        if (node == nullptr)
        {
            return new Node(data);
        }
        if (node->data > data)
        {
            node->left = insert(node->left, data);
        }
        else if (node->data < data)
        {
            node->right = insert(node->right, data); // Fixed '-' to '->'
        }
        return node;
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

    NNode *remove(Node *node, int data)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        if (node->data > data)
        {
            node->left = remove(node->left, data);
        }
        else if (node->data < data)
        {
            node->right = remove(node->right, data);
        }
        else
        {
            if (node->left == nullptr || node->right == nullptr)
            {
                Node *temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }

            Node *temp = getMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data);
        }
        return node; 
    }

    bool search(Node *node, int data)
    {
        if (node == nullptr)
        {
            return false;
        }
        if (node->data == data)
        {
            return true;
        }
        if (node->data > data)
        {
            return search(node->left, data); 
        }
        return search(node->right, data); 
    }

    int getHeight(Node *node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        return 1 + max(getHeight(node->left), getHeight(node->right));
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
        cout << "Inorder: ";
        inorder();
    }

    void remove(int data)
    {
        root = remove(root, data);
        cout << "Inorder: ";
        inorder();
    }

    bool search(int data)
    {
        return search(root, data);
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

    void levelorder()
    {
        levelorder(root);
        cout << endl;
    }
};

int main()
{
    BST tree;

    int choice, data;

    do
    {
        cout << "\n========== BINARY SEARCH TREE ==========\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Search\n";
        cout << "4. Inorder Traversal\n";
        cout << "5. Preorder Traversal\n";
        cout << "6. Postorder Traversal\n";
        cout << "7. Levelorder Traversal\n";
        cout << "8. Get Tree Height\n";
        cout << "0. Exit\n";
        cout << "========================================\n";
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
            cout << "Enter data to delete: ";
            if (!(cin >> data))
            {
                return 0;
            }
            tree.remove(data);
            break;

        case 3:
            cout << "Enter data to search: ";
            if (!(cin >> data))
            {
                return 0;
            }
            if (tree.search(data))
            {
                cout << data << " found in the tree.\n";
            }
            else
            {
                cout << data << " not found in the tree.\n";
            }
            break;

        case 4:
            cout << "Inorder: ";
            tree.inorder();
            break;

        case 5:
            cout << "Preorder: ";
            tree.preorder();
            break;

        case 6:
            cout << "Postorder: ";
            tree.postorder();
            break;

        case 7:
            cout << "Levelorder: ";
            tree.levelorder();
            break;

        case 8:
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
