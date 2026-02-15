#include <memory>
#include <iostream>

/*

================================================================================
std::unique_ptr<T>
================================================================================

- Owns one object exclusively.
- When the unique_ptr goes out of scope, it deletes the object automatically.
- Cannot be copied, only moved.

*/

struct Node
{
    int data;
    std::unique_ptr<Node> next;
    Node *prev;

    Node(int data) : data(data), prev(nullptr)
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
    std::unique_ptr<Node> head;
    Node *cur;

    DoublyLinkedList(int headData)
    {
        std::cout << "DLL constructor called\n";
        head = std::make_unique<Node>(headData);
        cur = head.get();
        std::cout << "DLL constructed\n";
    }

    ~DoublyLinkedList()
    {
        std::cout << "DLL destructor called\n";
    }

    void add(int data)
    {
        auto node = std::make_unique<Node>(data);
        node->prev = cur;
        cur->next = std::move(node);
        cur = cur->next.get();
    }

    void print()
    {
        Node *curr = head.get();
        while (curr)
        {
            std::cout << curr->data << " ";
            curr = curr->next.get();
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
}