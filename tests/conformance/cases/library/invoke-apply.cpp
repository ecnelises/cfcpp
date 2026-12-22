/* cf-test
purpose = "apply uses INVOKE semantics and make_tuple unwraps reference_wrapper into the tuple element type."
clauses = ["tuple.apply","tuple.creation","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <tuple>
struct X { int n; int inc(int i) { return n += i; } };
int main() {
    X x{40};
    auto t = std::make_tuple(std::ref(x), 2);
    static_assert(std::is_same_v<decltype(t), std::tuple<X&, int>>);
    if (std::apply(&X::inc, t) != 42) return 1;
    return x.n;
}
