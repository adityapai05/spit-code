#include <iostream>
using namespace std;

class PriorityQueue
{
private:
    struct Node
    {
        int data;
        int priority;
        Node *next;

        Node(int value, int p)
        {
            data = value;
            priority = p;
            next = nullptr;
        }
    };

    Node *front = nullptr;
    Node *rear = nullptr;

public:
    void enqueue(int value, int p)
    {
        Node *node = new Node(value, p);

        if (isEmpty())
        {
            front = node;
            rear = node;
        }
        else if (front->priority < p)
        {
            node->next = front;
            front = node;
        }
        // REVISE: Use >= to handle equal priorities at rear.
        else if (rear->priority >= p)
        {
            rear->next = node;
            rear = node;
        }
        else
        {
            Node *curr = front;

            // REVISE: Use >= to preserve FIFO for equal priorities.
            while (curr->next != nullptr && curr->next->priority >= p)
            {
                curr = curr->next;
            }

            node->next = curr->next;
            curr->next = node;
        }

        cout << value << " with priority " << p << " enqueued" << endl;
    }

    void dequeue()
    {
        if(isEmpty()) {
            cout << "Underflow. Dequeue not possible." << endl;
            return;
        }
        Node *temp = front;
        if(front == rear) {
            front = nullptr;
            rear = nullptr;
        }
        else {
            front = front->next;
        }
        cout << temp->data << " with priority " << temp->priority << " dequeued" << endl;
        delete temp;
    }

    bool isEmpty()
    {
        return front == nullptr;
    }

    void peekFront()
    {
        if (isEmpty())
        {
            cout << "Queue is empty" << endl;
            return;
        }

        cout << "Front element: " << front->data
             << " | Priority: " << front->priority << endl;
    }

    void peekRear()
    {
        if (isEmpty())
        {
            cout << "Queue is empty" << endl;
            return;
        }

        cout << "Rear element: " << rear->data
             << " | Priority: " << rear->priority << endl;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty" << endl;
            return;
        }

        Node *curr = front;

        cout << "Priority Queue: ";

        while (curr != nullptr)
        {
            cout << "[" << curr->data << ", "
                 << curr->priority << "] -> ";

            curr = curr->next;
        }

        cout << "NULL" << endl;
    }
};

int main()
{
    PriorityQueue q;
    int choice, value, p;

    do
    {
        cout << "\n===== PRIORITY QUEUE MENU =====\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Is Empty\n";
        cout << "4. Peek Front\n";
        cout << "5. Peek Rear\n";
        cout << "6. Display\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";
            cin >> value;

            cout << "Enter priority: ";
            cin >> p;

            q.enqueue(value, p);
            break;

        case 2:
            q.dequeue();
            break;

        case 3:
            cout << (q.isEmpty() ? "Empty" : "Not empty") << endl;
            break;

        case 4:
            q.peekFront();
            break;

        case 5:
            q.peekRear();
            break;

        case 6:
            q.display();
            break;

        case 0:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);

    return 0;
}