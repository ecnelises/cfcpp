/* cf-test
purpose = "to_address uses a pointer_traits customization in preference to operator arrow and otherwise follows a chain of proxy pointers."
clauses = ["pointer.conversion","pointer.traits.optmem"]
mode = "run"
result = 42
*/
#include <memory>
struct Raw {
    int* p;
    int* operator->() const noexcept { return nullptr; }
};
template<> struct std::pointer_traits<Raw> {
    using element_type = int;
    static int* to_address(const Raw& a) noexcept { return a.p; }
};
struct Nested {
    Raw raw;
    Raw operator->() const noexcept { return raw; }
};
int main() {
    int n = 42;
    Nested obj{{&n}};
    return *std::to_address(obj);
}
