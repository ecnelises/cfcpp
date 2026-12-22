/* cf-test
purpose = "C++23 allows local owners, array qualification conversion and release followed by delete during constant evaluation."
clauses = ["unique.ptr.create","unique.ptr.runtime.ctor","unique.ptr.single.modifiers","expr.const"]
mode = "constexpr"
years = [23,26]
*/
#include <memory>
constexpr int check() {
    std::unique_ptr<const int[]> a = std::make_unique<int[]>(2);
    auto b = std::make_unique<int>(42);
    int* p = b.release();
    int n = a[1] + *p;
    delete p;
    return n;
}
static_assert(check() == 42);
