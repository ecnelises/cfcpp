/* cf-test
purpose = "Identical pointer types preserve the pointer value through a non-constexpr bit_cast."
clauses = ["bit.cast"]
mode = "run"
result = 0
*/
#include <bit>
struct Handle { int* ptr; };
int main() {
    int n = 42;
    Handle h{&n};
    auto p = std::bit_cast<int*>(h);
    return p == &n && *p == 42 ? 0 : 1;
}
