/* cf-test
purpose = "Aliasing an empty group can store a non-null pointer and has no associated strong count."
clauses = ["util.smartptr.shared.const","util.smartptr.shared.obs","util.smartptr.weak.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
int main() {
    int n = 42;
    std::shared_ptr<int> empty;
    std::shared_ptr<int> alias(empty, &n);
    std::weak_ptr<int> w = alias;
    if (!alias || alias.use_count() || !w.expired() || w.lock()) return 1;
    if (empty.owner_before(alias) || alias.owner_before(empty)) return 2;
    return *alias;
}
