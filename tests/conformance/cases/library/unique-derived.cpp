/* cf-test
purpose = "Converting an owner adjusts its pointer and virtual deletion destroys the complete object once."
clauses = ["unique.ptr.single.ctor","unique.ptr.single.asgn","unique.ptr.dltr.dflt","class.dtor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Base {
    int value;
    virtual ~Base() {}
};
struct Derived : Base {
    int* count;
    Derived(int* p) : count(p) { value = 40; }
    ~Derived() override { ++*count; }
};
int read(std::unique_ptr<Base> p) { return p->value; }
int main() {
    int count = 0;
    int n = read(std::make_unique<Derived>(&count));
    std::unique_ptr<Base> p;
    p = std::make_unique<Derived>(&count);
    p.reset();
    return n + count;
}
