#include <iostream>
#include <algorithm>
using namespace std;

class DoublyLinkedList
{
private:
    struct Node
    {
        int data;
        Node *prev;
        Node *next;

        Node(int x)
        {
            data = x;
            prev = nullptr;
            next = nullptr;
        }
    };

    Node *head;

public:
    DoublyLinkedList()
    {
        head = nullptr;
    }

    // Basic Operations

    int countNodes()
    {
        Node *curr = head;
        int count = 0;

        while (curr != nullptr)
        {
            curr = curr->next;
            count++;
        }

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

        cout << "NULL <-> ";

        while (curr != nullptr)
        {
            cout << curr->data << " <-> ";
            curr = curr->next;
        }

        cout << "NULL" << endl;
    }

    void displayReverse()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *curr = head;

        // Reach the last node.
        while (curr->next != nullptr)
        {
            curr = curr->next;
        }

        // DLL: Traverse backwards using prev.
        while (curr != nullptr)
        {
            cout << curr->data << " <-> ";
            curr = curr->prev;
        }

        cout << "NULL" << endl;
    }

    void search(int val)
    {
        Node *curr = head;
        int count = 1;

        while (curr != nullptr && curr->data != val)
        {
            curr = curr->next;
            count++;
        }

        if (curr == nullptr)
        {
            cout << val << " not found" << endl;
        }
        else
        {
            cout << val << " found at position " << count << endl;
        }
    }

    // Insertion Operations

    void insertAtBeginning(int x)
    {
        Node *node = new Node(x);

        node->next = head;

        if (head != nullptr)
        {
            head->prev = node;
        }

        // REVISE: Update head AFTER establishing connections.
        head = node;

        cout << x << " inserted at the beginning" << endl;
        display();
    }

    void insertAtEnd(int x)
    {
        Node *node = new Node(x);

        if (head == nullptr)
        {
            head = node;
        }
        else
        {
            Node *curr = head;

            while (curr->next != nullptr)
            {
                curr = curr->next;
            }

            curr->next = node;

            // DLL: Additional backward connection.
            node->prev = curr;
        }

        display();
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
        while (curr != nullptr && curr->data != valToFind)
        {
            curr = curr->next;
        }
        if (curr == nullptr)
        {
            cout << valToFind << " not found in the linked list" << endl;
        }
        else
        {
            Node *node = new Node(x);
            node->prev = curr->prev;
            node->next = curr;
            // REVISE: Forgot to update previous node's next.
            curr->prev->next = node;
            curr->prev = node;
            cout << x << " inserted before " << valToFind << " in the linked list" << endl;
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
        while (curr != nullptr && curr->data != valToFind)
        {
            curr = curr->next;
        }
        if (curr == nullptr)
        {
            cout << valToFind << " not found in the linked list" << endl;
        }
        else
        {
            Node *node = new Node(x);
            node->prev = curr;
            node->next = curr->next;
            // REVISE: Forgot to update next node's prev.
            // Check nullptr because curr could be the last node.
            if (curr->next != nullptr)
            {
                curr->next->prev = node;
            }
            curr->next = node;
            cout << x << " inserted after " << valToFind << " in the linked list" << endl;
        }
    }

    // Deletion Operations

    void deleteFromFront()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *temp = head;
        head = head->next;

        // DLL: Remove backward connection to old head.
        if (head != nullptr)
        {
            head->prev = nullptr;
        }

        delete temp;
        display();
    }

    void deleteFromEnd()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        if (head->next == nullptr)
        {
            deleteFromFront();
            return;
        }

        Node *curr = head;

        // DLL: Can directly stop at the last node.
        while (curr->next != nullptr)
        {
            curr = curr->next;
        }

        curr->prev->next = nullptr;

        delete curr;
        display();
    }

    void deleteAtPosition(int pos)
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        if (pos == 1)
        {
            deleteFromFront();
            return; // REVISE: Forgot return.
        }

        if (pos < 1)
        {
            cout << "Invalid Position" << endl;
            return; // REVISE: Forgot return.
        }

        Node *curr = head;
        int count = 1;

        while (curr != nullptr && count != pos)
        {
            curr = curr->next;
            count++;
        }

        if (curr == nullptr)
        {
            cout << "Invalid Position" << endl;
        }
        else
        {
            curr->prev->next = curr->next;

            // REVISE: Handle deletion of the last node.
            if (curr->next != nullptr)
            {
                curr->next->prev = curr->prev;
            }

            delete curr;

            cout << "Node at position " << pos << " deleted" << endl;
            display();
        }
    }
    // Sorting and Reversing

    void sortList()
    {
        Node *p = head;
        Node *q = nullptr;

        // Identical to SLL because only data is swapped.
        while (p != nullptr && p->next != nullptr)
        {
            q = p->next;

            while (q != nullptr)
            {
                if (p->data > q->data)
                {
                    swap(p->data, q->data);
                }

                q = q->next;
            }

            p = p->next;
        }

        display();
    }

    void reverseList()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }
        Node *curr = head;
        while (curr != nullptr)
        {
            Node *temp = curr->next;
            curr->next = curr->prev;
            curr->prev = temp;
            // REVISE: Remember the last processed node as new head.
            head = curr;
            curr = curr->prev;
        }

        display();
    }

    // Multiple Linked List Operations

    void concatenate(DoublyLinkedList &list2)
    {
        if (list2.head == nullptr)
        {
            cout << "Second list is empty" << endl;
            return;
        }

        if (head == nullptr)
        {
            head = list2.head;
        }
        else
        {
            Node *curr = head;

            while (curr->next != nullptr)
            {
                curr = curr->next;
            }

            curr->next = list2.head;

            // DLL: Connect backwards as well.
            list2.head->prev = curr;
        }

        list2.head = nullptr;
        display();
    }

    void mergeAlternating(DoublyLinkedList &list2)
    {
        if (head == nullptr)
        {
            head = list2.head;
            list2.head = nullptr;
            display();
            return;
        }

        Node *curr1 = head;
        Node *curr2 = list2.head;

        while (curr1 != nullptr && curr2 != nullptr)
        {
            Node *next1 = curr1->next;
            Node *next2 = curr2->next;

            curr1->next = curr2;
            curr2->prev = curr1; // DLL

            if (next1 != nullptr)
            {
                curr2->next = next1;
                next1->prev = curr2; // DLL
            }

            curr1 = next1;
            curr2 = next2;
        }

        list2.head = nullptr;
        display();
    }

    DoublyLinkedList getUnion(DoublyLinkedList &list2)
    {
        DoublyLinkedList result;
        Node *curr = head;

        while (curr != nullptr)
        {
            if (!contains(result.head, curr->data))
            {
                result.appendSilent(curr->data);
            }

            curr = curr->next;
        }

        curr = list2.head;

        while (curr != nullptr)
        {
            if (!contains(result.head, curr->data))
            {
                result.appendSilent(curr->data);
            }

            curr = curr->next;
        }

        return result;
    }

    DoublyLinkedList getIntersection(DoublyLinkedList &list2)
    {
        DoublyLinkedList result;
        Node *curr = head;

        while (curr != nullptr)
        {
            if (!contains(result.head, curr->data) &&
                contains(list2.head, curr->data))
            {
                result.appendSilent(curr->data);
            }

            curr = curr->next;
        }

        return result;
    }

    // Circular Doubly Linked List Operations

    bool hasCycle()
    {
        Node *slow = head;
        Node *fast = head;

        while (fast != nullptr && fast->next != nullptr)
        {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast)
            {
                return true;
            }
        }

        return false;
    }

    void createCycle()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        if (hasCycle())
        {
            cout << "Cycle already exists" << endl;
            return;
        }

        Node *curr = head;

        while (curr->next != nullptr)
        {
            curr = curr->next;
        }

        curr->next = head;
        head->prev = curr; // DLL

        displayCycle();
    }

    void displayCycle()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *curr = head;

        do
        {
            cout << curr->data << " <-> ";
            curr = curr->next;

        } while (curr != nullptr && curr != head);

        if (curr == head)
        {
            cout << "BACK TO HEAD" << endl;
        }
        else
        {
            cout << "NULL" << endl;
        }
    }

    void detectAndBreakCycle()
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty" << endl;
            return;
        }

        Node *slow = head;
        Node *fast = head;

        while (fast != nullptr && fast->next != nullptr)
        {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast)
            {
                break;
            }
        }

        if (fast == nullptr || fast->next == nullptr)
        {
            cout << "No cycle" << endl;
            return;
        }

        slow = head;

        while (slow != fast)
        {
            slow = slow->next;
            fast = fast->next;
        }

        while (fast->next != slow)
        {
            fast = fast->next;
        }

        fast->next = nullptr;

        // DLL: Restore the head's backward pointer.
        head->prev = nullptr;

        cout << "Cycle removed successfully" << endl;
        display();
    }

    // Helper Functions

    bool contains(Node *start, int val)
    {
        Node *curr = start;

        while (curr != nullptr && curr->data != val)
        {
            curr = curr->next;
        }

        return curr != nullptr;
    }

    void appendSilent(int x)
    {
        Node *node = new Node(x);

        if (head == nullptr)
        {
            head = node;
        }
        else
        {
            Node *curr = head;

            while (curr->next != nullptr)
            {
                curr = curr->next;
            }

            curr->next = node;
            node->prev = curr; // DLL
        }
    }

    void createSecondList(DoublyLinkedList &list2)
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
    DoublyLinkedList list, list2, result;

    int choice, val, valToFind, pos;

    do
    {
        cout << "\n===== DOUBLY LINKED LIST MENU =====\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert Before Value\n";
        cout << "4. Insert After Value\n";
        cout << "5. Delete from Front\n";
        cout << "6. Delete from End\n";
        cout << "7. Delete at Specified Position\n";
        cout << "8. Search Element\n";
        cout << "9. Display Forward\n";
        cout << "10. Display Backward\n";
        cout << "11. Count Nodes\n";
        cout << "12. Sort List\n";
        cout << "13. Reverse List\n";
        cout << "14. Concatenate with Another List\n";
        cout << "15. Merge Lists Alternately\n";
        cout << "16. Union of Two Lists\n";
        cout << "17. Intersection of Two Lists\n";
        cout << "18. Create Cycle & Display\n";
        cout << "19. Detect & Break Cycle\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice))
            return 0;

        if (choice != 0 && choice != 18 &&
            choice != 19 && list.hasCycle())
        {
            cout << "Break the cycle first" << endl;
            continue;
        }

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
            list.displayReverse();
            break;

        case 11:
            cout << "Total nodes: "
                 << list.countNodes() << endl;
            break;

        case 12:
            list.sortList();
            break;

        case 13:
            list.reverseList();
            break;

        case 14:
            list2 = DoublyLinkedList();
            list.createSecondList(list2);
            list.concatenate(list2);
            break;

        case 15:
            list2 = DoublyLinkedList();
            list.createSecondList(list2);
            list.mergeAlternating(list2);
            break;

        case 16:
            list2 = DoublyLinkedList();
            list.createSecondList(list2);

            result = list.getUnion(list2);

            cout << "Union List:" << endl;
            result.display();
            break;

        case 17:
            list2 = DoublyLinkedList();
            list.createSecondList(list2);

            result = list.getIntersection(list2);

            cout << "Intersection List:" << endl;
            result.display();
            break;

        case 18:
            list.createCycle();
            break;

        case 19:
            list.detectAndBreakCycle();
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