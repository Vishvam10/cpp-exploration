#include <iostream>

struct Node
{
    int data;
    Node *next;
    Node *prev;

    Node(int data) : data(data), next(nullptr), prev(nullptr)
    {
        std::cout << "Node " << data << " created\n";
    }

    ~Node()
    {
        std::cout << "Node " << data << " destroyed\n";
    }
};

struct DoublyLinkedList
{
    Node *head;
    Node *cur;

    DoublyLinkedList(int headData)
    {
        std::cout << "DLL constructor called\n";
        head = new Node(headData);
        cur = head;
        std::cout << "DLL constructed\n";
    }

    ~DoublyLinkedList()
    {
        std::cout << "DLL destructor called\n";
        Node *current = head;
        while (current)
        {
            Node *next = current->next;
            delete current;
            current = next;
        }
        std::cout << "DLL destroyed\n";
    }

    void add(int data)
    {
        Node *node = new Node(data);
        cur->next = node;
        node->prev = cur;
        cur = node;
    }

    void insert(int index, int data)
    {
        if (index == 0)
        {
            Node *node = new Node(data);
            node->next = head;
            if (head)
                head->prev = node;
            head = node;
            if (!cur)
                cur = head;
            return;
        }

        Node *curr = head;
        int i = 0;
        while (curr && i < index - 1)
        {
            curr = curr->next;
            i++;
        }

        if (!curr)
        {
            std::cout << "Index out of bounds, adding at the end\n";
            add(data);
            return;
        }

        Node *node = new Node(data);
        node->next = curr->next;
        node->prev = curr;
        if (curr->next)
            curr->next->prev = node;
        curr->next = node;

        if (node->next == nullptr)
            cur = node;
    }

    void del(int data)
    {
        Node *curr = head;

        while (curr && curr->data != data)
            curr = curr->next;

        if (!curr)
        {
            std::cout << "Data " << data << " not found\n";
            return;
        }

        if (curr->prev)
            curr->prev->next = curr->next;
        else
            head = curr->next;

        if (curr->next)
            curr->next->prev = curr->prev;
        else
            cur = curr->prev;

        delete curr;
        std::cout << "Deleted node with data " << data << "\n";
    }

    Node *find(int data)
    {
        Node *curr = head;
        while (curr)
        {
            if (curr->data == data)
                return curr;
            curr = curr->next;
        }
        return nullptr;
    }

    void update(int oldData, int newData)
    {
        Node *node = find(oldData);
        if (node)
        {
            node->data = newData;
            std::cout << "Updated " << oldData << " to " << newData << "\n";
        }
        else
        {
            std::cout << "Data " << oldData << " not found\n";
        }
    }

    void reverse()
    {
        Node *curr = head;
        Node *temp = nullptr;

        cur = head;
        while (curr)
        {
            temp = curr->prev;
            curr->prev = curr->next;
            curr->next = temp;
            if (!curr->prev)
                head = curr;
            curr = curr->prev;
        }
        std::cout << "List reversed\n";
    }

    void print()
    {
        Node *curr = head;
        while (curr)
        {
            std::cout << curr->data << " ";
            curr = curr->next;
        }
        std::cout << "\n";
    }
};

int main()
{
    DoublyLinkedList dll(0);

    dll.add(1);
    dll.add(2);
    dll.add(3);

    dll.print();
    dll.insert(2, 99);
    dll.print();
    dll.update(99, 100);
    dll.print();
    dll.del(2);
    dll.print();

    dll.reverse();
    dll.print();
}