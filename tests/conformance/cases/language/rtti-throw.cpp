/* cf-test
purpose = "Failed reference conversion and typeid on a null polymorphic indirection throw distinct exceptions."
clauses = ["expr.dynamic.cast","expr.typeid"]
mode = "run"
result = 42
*/
#include <typeinfo>
struct Base { virtual ~Base() = default; };
struct Derived : Base {};
int main() {
    int count = 0;
    Base b;
    Base* p = nullptr;
    try { (void)dynamic_cast<Derived&>(b); }
    catch (const std::bad_cast&) { count += 40; }
    try { (void)typeid(*p); }
    catch (const std::bad_typeid&) { count += 2; }
    return count;
}
