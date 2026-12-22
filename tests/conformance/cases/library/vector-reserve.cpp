/* cf-test
purpose = "A vector with sufficient reserved space retains its data pointer across push_back."
clauses = ["vector.capacity","vector.modifiers","expr.const"]
mode = "constexpr"
*/
#include <vector>
constexpr bool test() {
    std::vector<int> v;
    v.reserve(3);
    v.push_back(2);
    auto* p = v.data();
    v.push_back(5);
    v.push_back(8);
    return v.size() == 3 && p == v.data() && *p == 2 && p[2] == 8;
}
static_assert(test());
