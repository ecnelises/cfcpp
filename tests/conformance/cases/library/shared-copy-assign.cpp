/* cf-test
purpose = "Copying, moving and self assignment preserve the correct number of owners and only moving empties the source."
clauses = ["util.smartptr.shared.const","util.smartptr.shared.assign","util.smartptr.shared.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
int main() {
    auto a = std::make_shared<int>(40);
    std::shared_ptr<int> b;
    b = a;
    if (b != a || b.use_count() != 2) return 1;
    a = a;
    auto c = std::move(b);
    if (b || b.use_count() != 0 || c.get() != a.get()) return 2;
    c = std::move(c);
    return *c + a.use_count();
}
