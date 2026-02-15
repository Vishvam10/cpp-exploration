#include <iostream>
#include <memory>
#include <vector>

using std::vector, std::shared_ptr, std::cout, std::make_shared;

/*

================================================================================
std::shared_ptr<T>
================================================================================

- Owns an object with shared ownership.
- Object is deleted when the **last shared_ptr owning it** is destroyed.
- Keeps reference count in a separate control block.
- Can be copied and moved freely.

- NOTE : Use std::weak_ptr to hold a non-owning reference to avoid cycles.

*/

struct Tensor
{
    double value;
    vector<shared_ptr<Tensor>> parents;

    Tensor(double v) : value(v) {}
    ~Tensor() { cout << "Tensor destructor called\n"; }
};

void exp1()
{
    auto a = make_shared<Tensor>(1.0);

    // Another shared_ptr pointing to same object
    auto b = a;

    cout << "a's refcount : " << a.use_count() << "\n";

    // Reduces count by 1 and sets b == nullptr
    b.reset();
    cout << "After resetting b:\n";
    cout << "\tb == nullptr ? " << (b == nullptr) << "\n";
    cout << "\ta's refcount : " << a.use_count() << "\n";

    // Reduces count to 0 so Tensor's destructor is called
    a.reset();
}

int main()
{
    exp1();
}