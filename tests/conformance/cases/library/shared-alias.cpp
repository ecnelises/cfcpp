/* cf-test
purpose = "Aliased members have different stored pointers but equivalent ownership across shared and weak views."
clauses = ["util.smartptr.shared.const","util.smartptr.shared.obs","util.smartptr.ownerless"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Both { int x; int y; };
int main() {
    auto p = std::make_shared<Both>(Both{18,24});
    std::shared_ptr<int> x(p, &p->x);
    int* right = &p->y;
    std::shared_ptr<int> y(std::move(p), right);
    if (p || x == y || x.use_count() != 2) return 1;
    std::weak_ptr<int> w = y;
    std::owner_less<> less;
    if (less(x, w) || less(w, x)) return 2;
    return *x + *w.lock();
}
