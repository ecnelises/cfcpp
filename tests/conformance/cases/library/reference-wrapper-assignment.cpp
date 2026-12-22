/* cf-test
purpose = "Assignment of a wrapper rebinds the wrapper while conversion to a reference aliases the object."
clauses = ["refwrap.const","refwrap.access","refwrap.assign","refwrap.helpers"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
    int a = 20, b = 21;
    std::reference_wrapper x(a);
    auto y = std::ref(b);
    x = y;
    int& r = x;
    r += 1;
    if (&x.get() != &b || a != 20) return 1;
    auto z = std::cref(x);
    static_assert(std::is_same_v<decltype(z), std::reference_wrapper<const int>>);
    return a + z.get();
}
