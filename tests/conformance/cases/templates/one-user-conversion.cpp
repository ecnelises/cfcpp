/* cf-test
purpose = "Direct initialization can convert a constructor argument but two consecutive user-defined conversions do not form an implicit conversion."
clauses = ["over.best.ics","class.conv.ctor","meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Inner {
    int n;
    Inner(int i) : n(i) {}
};
struct Outer {
    Inner slot;
    Outer(Inner input) : slot(input) {}
};
struct Explicit { explicit Explicit(int) {} };
static_assert(!std::is_convertible_v<int, Outer>);
static_assert(std::is_constructible_v<Outer, int>);
static_assert(!std::is_convertible_v<int, Explicit>);
static_assert(std::is_constructible_v<Explicit, int>);
int main() {
    Outer object(42);
    return object.slot.n;
}
