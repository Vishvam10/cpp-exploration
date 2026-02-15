#include <iostream>
#include <memory>
#include <vector>

using std::vector, std::shared_ptr, std::weak_ptr, std::cout, std::make_shared;

struct Tensor
{
    double value;
    vector<shared_ptr<Tensor>> parents;
    vector<weak_ptr<Tensor>> children;

    Tensor(double v) : value(v) {}
    ~Tensor() { cout << "Tensor destructor called for node : " << value << "\n"; }
};

void exp1()
{
    auto a = make_shared<Tensor>(1.0);

    // another shared_ptr pointing to same object
    auto b = a;

    cout << "a's refcount : " << a.use_count() << "\n";

    cout << "After resetting b :\n";

    // reduces count by 1 and sets b == nullptr
    b.reset();

    cout << "\tb == nullptr ? " << (b == nullptr) << "\n";
    cout << "\ta's refcount : " << a.use_count() << "\n";

    // reduces count to 0 so Tensor's destructor is called
    a.reset();
}

void exp2()
{
    auto a = make_shared<Tensor>(1.0);
    auto b = make_shared<Tensor>(2.0);

    cout << "a use_count : " << a.use_count() << "\n";
    cout << "b use_count : " << b.use_count() << "\n";

    auto c = make_shared<Tensor>(a->value + b->value);
    c->parents = {a, b};

    a->children.push_back(c);
    b->children.push_back(c);

    cout << "After creating c :\n";

    cout << "\ta use_count : " << a.use_count() << "\n";
    cout << "\tb use_count : " << b.use_count() << "\n";
    cout << "\tc use_count : " << c.use_count() << "\n";

    // weak_ptr does NOT increase refcount. 0 = alive, 1 = dead
    cout << "\ta->children[0] expired ? " << a->children[0].expired() << "\n";

    // Reduces count by 1 and sets c == nullptr
    c.reset();

    cout << "After resetting c :\n";
    std::cout << "\tc == nullptr ? " << (c == nullptr) << "\n";
    cout << "\ta use_count : " << a.use_count() << "\n";
    cout << "\tb use_count : " << b.use_count() << "\n";
    cout << "\ta->children[0] expired ? " << a->children[0].expired() << "\n";
}

int main(int argc, char *argv[])
{
    if (argc > 1)
    {
        std::string flag = argv[1];
        if (flag == "exp1")
        {
            exp1();
        }
        else if (flag == "exp2")
        {
            exp2();
        }
        else
        {
            std::cout << "Unknown flag. Use exp1 or exp2.\n";
        }
    }
    else
    {
        std::cout << "Please provide a flag : exp1 or exp2\n";
    }
    cout << "\n\n";
}