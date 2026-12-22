/* cf-test
purpose = "Both unowned shared_from_this and explicit construction from an expired weak pointer throw bad_weak_ptr."
clauses = ["util.smartptr.weak.bad","util.smartptr.shared.const","util.smartptr.enab"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Node : std::enable_shared_from_this<Node> {};
int main() {
    int n = 0;
    Node local;
    try { local.shared_from_this(); } catch (const std::bad_weak_ptr&) { n += 20; }
    std::weak_ptr<int> w = std::make_shared<int>(3);
    try { std::shared_ptr<int> p(w); } catch (const std::bad_weak_ptr&) { n += 22; }
    return n;
}
