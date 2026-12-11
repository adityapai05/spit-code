#include <iostream>
#include <algorithm>
using namespace std;

class LinkedList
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
    LinkedList()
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

        cout << "Linked List: " << endl;
        Node *curr = head;

        while (curr != nullptr)
        {
            cout << curr->data << " -> ";
            curr = curr->next;
        }

        cout << "NULL" << endl;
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

        while (curr != nullptr && curr->data != val)
        {
            curr = curr->next;
            count++;
        }

        if (curr == nullptr)
        {
            cout << val << " not found in the linked list" << endl;
        }
        else
        {
            cout << val << " found in the linked list at position "
                 << count << endl;
        }
    }

    // Insertion Operations

    void insertAtBeginning(int x)
    {
        Node *node = new Node(x);

        // REVISE: Forgot to connect the new node to the old head.
        node->next = head;

        head = node;

        cout << x << " inserted at the beginning of the linked list" << endl;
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
        }

        cout << x << " inserted at the end of the linked list" << endl;
    }

    void insertBeforeValue(int valToFind, int x)
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty." << endl;
        }
        else if (head->data == valToFind)
        {
            insertAtBeginning(x);
        }
        else
        {
            Node *curr = head;

            // REVISE: Stop BEFORE the target using curr->next.
            // No previous pointer is required.
            while (curr->next != nullptr &&
                   curr->next->data != valToFind)
            {
                curr = curr->next;
            }

            if (curr->next == nullptr)
            {
                cout << valToFind << " not found in the linked list" << endl;
            }
            else
            {
                Node *node = new Node(x);
                node->next = curr->next;
                curr->next = node;

                cout << x << " inserted before " << valToFind
                     << " in the linked list" << endl;
            }
        }
    }

    void insertAfterValue(int valToFind, int x)
    {
        if (head == nullptr)
        {
            cout << "Linked List is empty." << endl;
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
            node->next = curr->next;
            curr->next = node;

            cout << x << " inserted after " << valToFind
                 << " in the linked list" << endl;
        }
    }

    // Deletion Operations

    void deleteFromFront()
    {
        if (head == nullptr)
        {
            cout << "Linked list is empty" << endl;
            return;
        }

        Node *temp = head;
        head = head->next;

        cout << temp->data << " deleted from front of linked list" << endl;

        delete temp;
    }

    void deleteFromEnd()
    {
        if (head == nullptr)
        {
            cout << "Linked list is empty" << endl;
            return;
        }

        // REVISE: Forgot the single-node case.
        // Otherwise curr->next->next causes a null pointer error.
        if (head->next == nullptr)
        {
            deleteFromFront();
            return;
        }

        Node *curr = head;

        // Stop at the second-last node.
        while (curr->next->next != nullptr)
        {
            curr = curr->next;
        }

        Node *temp = curr->next;

        cout << temp->data << " deleted from end of linked list" << endl;

        curr->next = nullptr;
        delete temp;
    }

    void deleteAtPosition(int pos)
    {
        if (head == nullptr)
        {
            cout << "Linked list is empty" << endl;
            return;
        }

        // REVISE: Forgot to validate zero and negative positions.
        if (pos < 1)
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

        // Stop at the node before the position to delete.
        while (curr != nullptr && count != pos - 1)
        {
            curr = curr->next;
            count++;
        }

        // REVISE: Check both curr and curr->next.
        if (curr == nullptr || curr->next == nullptr)
        {
            cout << pos << " not found in linked list" << endl;
        }
        else
        {
            Node *temp = curr->next;
            curr->next = curr->next->next;

            cout << temp->data << " at " << pos
                 << " deleted from the linked list" << endl;

            delete temp;
        }
    }

    // Sorting and Reversing

    void sortList()
    {
        Node *p = head;
        Node *q = nullptr;

        // REVISE: Forgot to check p != nullptr for an empty list.
        // Do not forget the outer loop braces.
        while (p != nullptr && p->next != nullptr)
        {
            q = p->next;

            // REVISE: Previously used q->next != nullptr.
            // That skips the last node.
            while (q != nullptr)
            {
                if (p->data > q->data)
                {
                    swap(p->data, q->data);
                }

                q = q->next;
            }

            // REVISE: Update p inside the outer loop.
            p = p->next;
        }

        cout << "Sorted List: " << endl;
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
        Node *prev = nullptr;
        Node *next = nullptr;

        while (curr != nullptr)
        {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }

        head = prev;
        display();
    }

    // Multiple Linked List Operations

    void concatenate(LinkedList &list2)
    {
        if (list2.head == nullptr)
        {
            cout << "List 2 is empty. Nothing to concatenate." << endl;
            display();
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
        }

        // REVISE: Clear list2.head even if list1 was empty.
        list2.head = nullptr;

        cout << "Concatenated List: " << endl;
        display();
    }

    void mergeAlternating(LinkedList &list2)
    {
        if (list2.head == nullptr)
        {
            cout << "List 2 is empty. Nothing to merge." << endl;
            display();
            return;
        }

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
            // REVISE: Save both next pointers before changing links.
            Node *next1 = curr1->next;
            Node *next2 = curr2->next;

            curr1->next = curr2;

            // REVISE: Check next1, NOT curr1->next.
            // curr1->next has already been changed.
            if (next1 != nullptr)
            {
                // REVISE: Connect to next1, NOT curr1.
                // Connecting to curr1 creates a cycle.
                curr2->next = next1;
            }

            curr1 = next1;
            curr2 = next2;
        }

        list2.head = nullptr;

        cout << "Alternately Merged List: " << endl;
        display();
    }

    void mergeSorted(LinkedList &list2)
    {
        // Both lists must already be sorted.

        Node *curr1 = head;
        Node *curr2 = list2.head;

        // REVISE: Previously created an empty list3.
        // Its head was nullptr, so curr3->data was invalid.
        Node dummy(0);
        Node *curr3 = &dummy;

        while (curr1 != nullptr && curr2 != nullptr)
        {
            if (curr1->data <= curr2->data)
            {
                // REVISE: Connect the actual node instead of copying data.
                curr3->next = curr1;
                curr1 = curr1->next;
            }
            else
            {
                curr3->next = curr2;
                curr2 = curr2->next;
            }

            curr3 = curr3->next;
        }

        // Connect the remaining nodes.
        if (curr1 != nullptr)
        {
            curr3->next = curr1;
        }
        else
        {
            curr3->next = curr2;
        }

        // REVISE: Skip the dummy node.
        head = dummy.next;

        list2.head = nullptr;

        cout << "Sorted Merged List: " << endl;
        display();
    }

    LinkedList getUnion(LinkedList &list2)
    {
        LinkedList result;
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

    LinkedList getIntersection(LinkedList &list2)
    {
        LinkedList result;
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

    // Circular Linked List Operations

    bool hasCycle()
    {
        Node *slow = head;
        Node *fast = head;

        while (fast != nullptr && fast->next != nullptr)
        {
            slow = slow->next;
            fast = fast->next->next;

            // REVISE: Move pointers before comparing.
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
            cout << "Linked list is empty" << endl;
            return;
        }

        // REVISE: Detect existing cycle before finding the last node.
        // Otherwise the traversal runs indefinitely.
        if (hasCycle())
        {
            cout << "Linked list already contains a cycle" << endl;
            return;
        }

        Node *curr = head;

        while (curr->next != nullptr)
        {
            curr = curr->next;
        }

        curr->next = head;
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
            cout << curr->data << " -> ";
            curr = curr->next;

            // REVISE: Check curr, NOT curr->next.
            // Previously skipped the last node.
        } while (curr != nullptr && curr != head);

        if (curr == head)
        {
            cout << "BACK TO HEAD" << endl;
            return;
        }

        cout << "NULL" << endl;
    }

    void detectAndBreakCycle()
    {
        if (head == nullptr)
        {
            cout << "Linked list is empty" << endl;
            return;
        }

        Node *slow = head;
        Node *fast = head;

        // Step 1: Detect cycle.
        while (fast != nullptr && fast->next != nullptr)
        {
            fast = fast->next->next;
            slow = slow->next;

            // REVISE: Previously compared before moving pointers.
            // Both initially point to head.
            if (fast == slow)
            {
                break;
            }
        }

        // REVISE: Previously checked only fast == nullptr.
        // Also check fast->next == nullptr.
        if (fast == nullptr || fast->next == nullptr)
        {
            cout << "No cycle" << endl;
            return;
        }
        else
        {
            cout << "Cycle detected" << endl;

            // Step 2: Find the starting node of the cycle.
            slow = head;

            // REVISE: Move both pointers one step at a time.
            while (slow != fast)
            {
                slow = slow->next;
                fast = fast->next;
            }

            // Step 3: Find the last node of the cycle.
            while (fast->next != slow)
            {
                fast = fast->next;
            }

            // Step 4: Break the cycle.
            fast->next = nullptr;

            cout << "Cycle removed successfully" << endl;
            display();
        }
    }

    // Helper Functions

    bool contains(Node *start, int val)
    {
        Node *curr = start;

        while (curr != nullptr && curr->data != val)
        {
            curr = curr->next;
        }

        if (curr == nullptr)
        {
            return false;
        }
        else
        {
            return true;
        }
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
        }
    }

    void createSecondList(LinkedList &list2)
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
    LinkedList list, list2, result;

    int choice, val, valToFind, pos;

    do
    {
        cout << "\n===== LINKED LIST MENU =====\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert Before Value\n";
        cout << "4. Insert After Value\n";
        cout << "5. Delete from Front\n";
        cout << "6. Delete from End\n";
        cout << "7. Delete at Specified Position\n";
        cout << "8. Search Element\n";
        cout << "9. Display Linked List\n";
        cout << "10. Count Nodes\n";
        cout << "11. Sort List\n";
        cout << "12. Reverse List\n";
        cout << "13. Concatenate with Another List\n";
        cout << "14. Merge Lists Alternately\n";
        cout << "15. Union of Two Lists\n";
        cout << "16. Intersection of Two Lists\n";
        cout << "17. Create Cycle & Display\n";
        cout << "18. Detect & Break Cycle\n";
        cout << "19. Merge Sorted Lists\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
            return 0;

        // REVISE: Normal operations require a non-circular list.
        if (choice != 0 && choice != 17 && choice != 18 &&
            list.hasCycle())
        {
            cout << "Break the cycle before performing this operation."
                 << endl;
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
            list2 = LinkedList();
            list.createSecondList(list2);
            list.concatenate(list2);
            break;

        case 14:
            list2 = LinkedList();
            list.createSecondList(list2);
            list.mergeAlternating(list2);
            break;

        case 15:
            list2 = LinkedList();
            list.createSecondList(list2);

            result = list.getUnion(list2);

            cout << "\nUnion List:\n";
            result.display();
            break;

        case 16:
            list2 = LinkedList();
            list.createSecondList(list2);

            result = list.getIntersection(list2);

            cout << "\nIntersection List:\n";
            result.display();
            break;

        case 17:
            list.createCycle();
            break;

        case 18:
            list.detectAndBreakCycle();
            break;

        case 19:
            list2 = LinkedList();
            list.createSecondList(list2);

            // REVISE: Both lists must be sorted before sorted merge.
            list.sortList();
            list2.sortList();

            list.mergeSorted(list2);
            break;

        case 0:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}