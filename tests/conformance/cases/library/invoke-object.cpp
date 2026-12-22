/* cf-test
purpose = "Invoking a data member on a derived object yields an assignable reference, and invoking a member function respects its signature."
clauses = ["func.invoke","func.require","expr.mptr.oper"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct Base {
    int n;
    int read(int extra) const noexcept { return n + extra; }
};
struct Derived : Base {};
int main() {
    Derived d;
    static_assert(std::is_same_v<decltype(std::invoke(&Base::n, d)), int&>);
    static_assert(noexcept(std::invoke(&Base::read, d, 2)));
    std::invoke(&Base::n,d) = 40;
    return std::invoke(&Base::read,d,2);
}
