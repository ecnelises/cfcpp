/* cf-test
purpose = "Reserving additional vector storage transfers each unique owner and preserves the addresses of the pointees."
clauses = ["unique.ptr.single.ctor","vector.capacity","vector.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <vector>
int main() {
    std::vector<std::unique_ptr<int>> v;
    v.push_back(std::make_unique<int>(18));
    int* p = v.front().get();
    v.push_back(std::make_unique<int>(24));
    v.reserve(12);
    if (p != v.front().get()) return 1;
    return *p + *v.back();
}
