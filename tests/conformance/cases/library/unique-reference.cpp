/* cf-test
purpose = "Moving an owner with a reference deleter preserves the identity of the callable."
clauses = ["unique.ptr.single.ctor","unique.ptr.single.dtor","unique.ptr.single.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Count {
    int n = 0;
    void operator()(int* p) { n += *p; delete p; }
};
int main() {
    Count d;
    {
        std::unique_ptr<int, Count&> x(new int(42), d);
        auto y = std::move(x);
        if (&y.get_deleter() != &d) return 1;
    }
    return d.n;
}
