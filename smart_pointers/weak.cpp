#include <iostream>
#include <memory>
#include <vector>

using std::vector, std::shared_ptr, std::weak_ptr, std::cout, std::make_shared;

/*

================================================================================
std::weak_ptr<T>
================================================================================

- Holds a non-owning reference to an object managed by shared_ptr.
- Does not increase reference count.
- Can be converted to shared_ptr temporarily using lock().
- Useful for back-references in DAGs or caches to prevent memory leaks.

*/

struct Tensor
{
    double value;
    vector<weak_ptr<Tensor>> children; // non-owning back-references

    Tensor(double v) : value(v) {}
    ~Tensor() { cout << "Tensor destructor called for node : " << value << "\n"; }
};

int main()
{
    auto a = make_shared<Tensor>(1.0);
    auto b = make_shared<Tensor>(2.0);

    // Owning object : c depends on a + b
    auto c = make_shared<Tensor>(a->value + b->value);
    cout << "After creating c :\n";
    cout << "\ta use_count : " << a.use_count() << "\n"; // 1 (just a)
    cout << "\tb use_count : " << b.use_count() << "\n"; // 1 (just b)
    cout << "\tc use_count : " << c.use_count() << "\n"; // 1 (just c)

    // Back-references using weak_ptr (does NOT increase refcount)
    a->children.push_back(c);
    b->children.push_back(c);

    // weak_ptr does NOT increase refcount. 0 = alive, 1 = dead
    cout << "\ta->children[0] expired ? " << a->children[0].expired() << "\n";

    // Reduces count by 1 and sets c == nullptr
    c.reset();

    cout << "After resetting c :\n";
    cout << "\tc == nullptr ? " << (c == nullptr) << "\n";
    cout << "\ta->children[0] expired ? " << a->children[0].expired() << "\n";
}