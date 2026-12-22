/* cf-test
purpose = "Transferring a unique owner retains its custom deleter, while a null unique pointer creates an empty group."
clauses = ["util.smartptr.shared.const","util.smartptr.shared.dest","unique.ptr.single.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Count {
    int* p;
    void operator()(int* v) const { *p += *v; delete v; }
};
int main() {
    int n = 0;
    auto a = std::unique_ptr<int, Count>(new int(42), Count{&n});
    std::shared_ptr<int> b = std::move(a);
    std::shared_ptr<int> empty = std::move(a);
    if (a || b.use_count() != 1 || empty.use_count() != 0) return 1;
    b.reset();
    return n;
}
