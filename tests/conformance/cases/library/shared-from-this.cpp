/* cf-test
purpose = "A const view can recover a shared owner while weak_from_this does not extend the lifetime."
clauses = ["util.smartptr.enab","util.smartptr.shared.create","util.smartptr.weak.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Node : std::enable_shared_from_this<Node> {
    int n;
    explicit Node(int i) : n(i) {}
};
int main() {
    auto a = std::make_shared<Node>(40);
    const Node& view = *a;
    auto w = view.weak_from_this();
    auto b = view.shared_from_this();
    if (a.get() != b.get() || b.owner_before(a) || a.owner_before(b)) return 1;
    int n = b->n + w.use_count();
    a.reset();
    b.reset();
    return w.expired() ? n : 2;
}
