/* cf-test
purpose = "Vector erase returns an iterator to the element that followed the erased subrange."
clauses = ["vector.modifiers"]
mode = "run"
result = 0
hosted = true
*/
#include <vector>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    auto p = v.erase(v.begin() + 1, v.begin() + 3);
    return p == v.begin() + 1 && *p == 4 && v.size() == 2 ? 0 : 1;
}
