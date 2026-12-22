/* cf-test
purpose = "An array of derived objects cannot initialize a base array owner even when the first base address is unchanged."
clauses = ["unique.ptr.runtime.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <memory>
struct B {};
struct D : B { int extra; };
void f(D* p) {
    std::unique_ptr<B[]> b(p); // cf-fail
}
