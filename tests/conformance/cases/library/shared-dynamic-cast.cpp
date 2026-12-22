/* cf-test
purpose = "A failed rvalue dynamic_pointer_cast retains its source and a successful one transfers ownership."
clauses = ["util.smartptr.shared.cast","util.smartptr.shared.const"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Base { virtual ~Base() {} };
struct Value : Base {
    int n;
    explicit Value(int x) : n(x) {}
};
struct Other : Base {};
int main() {
    std::shared_ptr<Base> p = std::make_shared<Value>(42);
    auto bad = std::dynamic_pointer_cast<Other>(std::move(p));
    if (bad || !p || p.use_count() != 1) return 1;
    auto ok = std::dynamic_pointer_cast<Value>(std::move(p));
    return !p && ok && ok.use_count() == 1 ? ok->n : 2;
}
