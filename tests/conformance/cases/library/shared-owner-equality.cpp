/* cf-test
purpose = "C++26 hashes and compares control block identities across pointer types even after the object expires."
clauses = ["util.smartptr.owner.equal","util.smartptr.owner.hash","util.smartptr.weak.obs"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <memory>
#include <utility>
#if __cpp_lib_smart_ptr_owner_equality < 202306L
#error missing shared ownership equality
#endif
struct Pair { int a; int b; };
int main() {
    auto p = std::make_shared<Pair>(Pair{20,22});
    std::shared_ptr<int> alias(p, &p->b);
    std::weak_ptr<int> w = alias;
    std::weak_ptr<Pair> z = p;
    std::owner_equal same;
    std::owner_hash hash;
    if (!same(p, w) || !alias.owner_equal(z) || hash(p) != hash(alias)) return 1;
    auto previous = w.owner_hash();
    alias.reset();
    p.reset();
    if (!w.expired() || !same(w,z) || hash(w) != previous) return 2;
    return !same(p,w) && same(p,alias) ? 42 : 3;
}
