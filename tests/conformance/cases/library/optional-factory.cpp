/* cf-test
purpose = "Factories support deduction, explicit element types and initializer-list construction and replacement."
clauses = ["optional.specalg","optional.ctor","optional.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
#include <vector>
int main() {
    auto a = std::make_optional(20);
    auto b = std::make_optional<long>(22);
    auto list = std::make_optional<std::vector<int>>({1,2,3});
    if (list->size() != 3) return 1;
    auto& v = list.emplace({*a, int(*b)});
    return v[0] + v[1];
}
