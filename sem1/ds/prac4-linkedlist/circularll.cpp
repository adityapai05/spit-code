#include <iostream>
#include <algorithm>
using namespace std;

class CircularLinkedList
{
private:
    struct Node
    {
        int data;
        Node *next;

        Node(int x)
        {
            data = x;
            next = nullptr;
        }
    };

    Node *head;

public:
    CircularLinkedList()
    {
        head = nullptr;
    }

    // Basic Operations

    int countNodes()
    {
        if (head == nullptr)
        {
            return 0;
        }

        Node *curr = head;
        int count = 0;

        // CLL: Stop when we return to head.
        do
        {
            count++;
            curr = curr->next;

        } while (curr != head);

        return count;
    }

    void display()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *curr = head;

        do
        {
            cout << curr->data << " -> ";
            curr = curr->next;

        } while (curr != head);

        cout << "BACK TO HEAD" << endl;
    }

    void search(int val)
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *curr = head;
        int count = 1;

        do
        {
            if (curr->data == val)
            {
                cout << val << " found at position "
                     << count << endl;
                return;
            }

            curr = curr->next;
            count++;

        } while (curr != head);

        cout << val << " not found" << endl;
    }

    // Insertion Operations

    void insertAtBeginning(int x)
    {
        Node *node = new Node(x);
        if (head == nullptr)
        {
            node->next = node;
        }
        else
        {
            Node *curr = head;
            while (curr->next != head)
            {
                curr = curr->next;
            }
            curr->next = node;
            node->next = head;
        }
        head = node;
        cout << x << " inserted at beginning of linked list" << endl;
    }

    void insertAtEnd(int x)
    {
        Node *node = new Node(x);
        if (head == nullptr)
        {
            node->next = node;
            head = node;
        }
        else
        {
            Node *curr = head;
            while (curr->next != head)
            {
                curr = curr->next;
            }
            node->next = head;
            curr->next = node;
        }
        cout << x << " inserted at the end of linked list" << endl;
    }

    void insertBeforeValue(int valToFind, int x)
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        if (head->data == valToFind)
        {
            insertAtBeginning(x);
            return;
        }

        Node *curr = head;

        // CLL: Stop before target or before returning to head.
        while (curr->next != head &&
               curr->next->data != valToFind)
        {
            curr = curr->next;
        }

        if (curr->next == head)
        {
            cout << valToFind << " not found" << endl;
        }
        else
        {
            Node *node = new Node(x);

            node->next = curr->next;
            curr->next = node;

            display();
        }
    }

    void insertAfterValue(int valToFind, int x)
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *curr = head;

        do
        {
            if (curr->data == valToFind)
            {
                Node *node = new Node(x);

                node->next = curr->next;
                curr->next = node;

                display();
                return;
            }

            curr = curr->next;

        } while (curr != head);

        cout << valToFind << " not found" << endl;
    }

    // Deletion Operations

    void deleteFromFront()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty. Deletion not possible." << endl;
            return;
        }

        Node *temp = head;

        // REVISE: Forgot to handle the single-node case.
        if (head->next == head)
        {
            head = nullptr;
        }
        else
        {
            head = head->next;
            Node *curr = head;

            while (curr->next != temp)
            {
                curr = curr->next;
            }

            curr->next = head;
        }

        cout << temp->data << " deleted from front of linked list" << endl;
        delete temp;
    }

    void deleteFromEnd()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty. Deletion not possible." << endl;
            return;
        }

        // REVISE: Handle single-node deletion separately.
        if (head->next == head)
        {
            deleteFromFront();
            return;
        }

        Node *curr = head;

        // Stop at the second-last node.
        while (curr->next->next != head)
        {
            curr = curr->next;
        }

        Node *temp = curr->next;
        curr->next = head;

        cout << temp->data << " deleted from end of linked list" << endl;
        delete temp;
    }

    void deleteAtPosition(int pos)
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        // CLL: Validate position to avoid wrapping around.
        if (pos < 1 || pos > countNodes())
        {
            cout << "Invalid Position" << endl;
            return;
        }

        if (pos == 1)
        {
            deleteFromFront();
            return;
        }

        Node *curr = head;
        int count = 1;

        while (count != pos - 1)
        {
            curr = curr->next;
            count++;
        }

        Node *temp = curr->next;
        curr->next = temp->next;

        delete temp;
        display();
    }

    // Sorting and Reversing

    void sortList()
    {
        if (head == nullptr || head->next == head)
        {
            display();
            return;
        }

        Node *p = head;
        Node *q = nullptr;

        // CLL: Different termination conditions.
        while (p->next != head)
        {
            q = p->next;

            while (q != head)
            {
                if (p->data > q->data)
                {
                    // Only swap values, not nodes.
                    swap(p->data, q->data);
                }

                q = q->next;
            }

            p = p->next;
        }

        cout << "Sorted List:" << endl;
        display();
    }

    void reverseList()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty. Reversing not possible." << endl;
            return;
        }

        if (head->next == head)
        {
            cout << "Linked List has only one node." << endl;
            return;
        }

        Node *curr = head;
        Node *prev = nullptr;
        Node *next = nullptr;

        do
        {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;

        } while (curr != head);

        // REVISE: Forgot to restore the circular connection.
        head->next = prev;

        head = prev;

        display();
    }

    // Multiple Linked List Operations

    void concatenate(CircularLinkedList &list2)
    {
        if (head == nullptr)
        {
            head = list2.head;
            // REVISE: Forgot to clear list2.head before returning.
            list2.head = nullptr;
            display();
            return;
        }
        if (list2.head == nullptr)
        {
            display();
            return;
        }
        Node *curr = head;
        while (curr->next != head)
        {
            curr = curr->next;
        }
        curr->next = list2.head;
        curr = list2.head;
        while (curr->next != list2.head)
        {
            curr = curr->next;
        }
        curr->next = head;
        list2.head = nullptr;
        display();
    }

    void mergeAlternating(CircularLinkedList &list2)
    {
        if (head == nullptr)
        {
            head = list2.head;
            list2.head = nullptr;
            display();
            return;
        }

        if (list2.head == nullptr)
        {
            display();
            return;
        }

        // Step 1: Convert both circular lists into linear lists.

        Node *last1 = head;

        while (last1->next != head)
        {
            last1 = last1->next;
        }

        last1->next = nullptr;

        Node *last2 = list2.head;

        while (last2->next != list2.head)
        {
            last2 = last2->next;
        }

        last2->next = nullptr;

        // Step 2: Same alternating merge as SLL.

        Node *curr1 = head;
        Node *curr2 = list2.head;

        while (curr1 != nullptr && curr2 != nullptr)
        {
            Node *next1 = curr1->next;
            Node *next2 = curr2->next;

            curr1->next = curr2;

            if (next1 != nullptr)
            {
                curr2->next = next1;
            }

            curr1 = next1;
            curr2 = next2;
        }

        // Step 3: Restore the circular connection.

        Node *curr = head;

        while (curr->next != nullptr)
        {
            curr = curr->next;
        }

        curr->next = head;

        list2.head = nullptr;

        display();
    }

    CircularLinkedList getUnion(CircularLinkedList &list2)
    {
        CircularLinkedList result;

        if (head != nullptr)
        {
            Node *curr = head;

            do
            {
                if (!contains(result.head, curr->data))
                {
                    result.appendSilent(curr->data);
                }

                curr = curr->next;

            } while (curr != head);
        }

        if (list2.head != nullptr)
        {
            Node *curr = list2.head;

            do
            {
                if (!contains(result.head, curr->data))
                {
                    result.appendSilent(curr->data);
                }

                curr = curr->next;

            } while (curr != list2.head);
        }

        return result;
    }

    CircularLinkedList getIntersection(CircularLinkedList &list2)
    {
        CircularLinkedList result;

        if (head != nullptr && list2.head != nullptr)
        {
            Node *curr = head;

            do
            {
                if (!contains(result.head, curr->data) &&
                    contains(list2.head, curr->data))
                {
                    result.appendSilent(curr->data);
                }

                curr = curr->next;

            } while (curr != head);
        }

        return result;
    }

    // Circular Link Verification

    void verifyCircularLink()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *curr = head;

        while (curr->next != head &&
               curr->next != nullptr)
        {
            curr = curr->next;
        }

        if (curr->next == head)
        {
            cout << "Circular link is valid" << endl;
        }
        else
        {
            cout << "Circular link is broken" << endl;
        }
    }

    // Helper Functions

    bool contains(Node *start, int val)
    {
        if (start == nullptr)
        {
            return false;
        }

        Node *curr = start;

        do
        {
            if (curr->data == val)
            {
                return true;
            }

            curr = curr->next;

        } while (curr != start);

        return false;
    }

    void appendSilent(int x)
    {
        Node *node = new Node(x);

        if (head == nullptr)
        {
            // CLL: Single node points to itself.
            node->next = node;
            head = node;
        }
        else
        {
            Node *curr = head;

            while (curr->next != head)
            {
                curr = curr->next;
            }

            node->next = head;
            curr->next = node;
        }
    }

    void createSecondList(CircularLinkedList &list2)
    {
        int n, val;

        cout << "Enter number of nodes for 2nd list: ";
        cin >> n;

        for (int i = 0; i < n; i++)
        {
            cout << "Enter value " << i + 1 << ": ";
            cin >> val;

            list2.appendSilent(val);
        }
    }
};

int main()
{
    CircularLinkedList list, list2, result;

    int choice, val, valToFind, pos;

    do
    {
        cout << "\n===== CIRCULAR LINKED LIST MENU =====\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert Before Value\n";
        cout << "4. Insert After Value\n";
        cout << "5. Delete from Front\n";
        cout << "6. Delete from End\n";
        cout << "7. Delete at Specified Position\n";
        cout << "8. Search Element\n";
        cout << "9. Display Circular List\n";
        cout << "10. Count Nodes\n";
        cout << "11. Sort List\n";
        cout << "12. Reverse List\n";
        cout << "13. Concatenate with Another List\n";
        cout << "14. Merge Lists Alternately\n";
        cout << "15. Union of Two Lists\n";
        cout << "16. Intersection of Two Lists\n";
        cout << "17. Verify Circular Link\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice))
            return 0;

        switch (choice)
        {
        case 1:
            cout << "Enter value to insert: ";
            cin >> val;
            list.insertAtBeginning(val);
            break;

        case 2:
            cout << "Enter value to insert: ";
            cin >> val;
            list.insertAtEnd(val);
            break;

        case 3:
            cout << "Enter value to find: ";
            cin >> valToFind;

            cout << "Enter value to insert: ";
            cin >> val;

            list.insertBeforeValue(valToFind, val);
            break;

        case 4:
            cout << "Enter value to find: ";
            cin >> valToFind;

            cout << "Enter value to insert: ";
            cin >> val;

            list.insertAfterValue(valToFind, val);
            break;

        case 5:
            list.deleteFromFront();
            break;

        case 6:
            list.deleteFromEnd();
            break;

        case 7:
            cout << "Enter position to delete: ";
            cin >> pos;
            list.deleteAtPosition(pos);
            break;

        case 8:
            cout << "Enter element to search: ";
            cin >> val;
            list.search(val);
            break;

        case 9:
            list.display();
            break;

        case 10:
            cout << "Total nodes: "
                 << list.countNodes() << endl;
            break;

        case 11:
            list.sortList();
            break;

        case 12:
            list.reverseList();
            break;

        case 13:
            list2 = CircularLinkedList();
            list.createSecondList(list2);
            list.concatenate(list2);
            break;

        case 14:
            list2 = CircularLinkedList();
            list.createSecondList(list2);
            list.mergeAlternating(list2);
            break;

        case 15:
            list2 = CircularLinkedList();
            list.createSecondList(list2);

            result = list.getUnion(list2);

            cout << "Union List:" << endl;
            result.display();
            break;

        case 16:
            list2 = CircularLinkedList();
            list.createSecondList(list2);

            result = list.getIntersection(list2);

            cout << "Intersection List:" << endl;
            result.display();
            break;

        case 17:
            list.verifyCircularLink();
            break;

        case 0:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);

    return 0;
}