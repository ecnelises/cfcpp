/* cf-test
purpose = "Bounded arrays convert to unbounded arrays without changing ownership or the number of elements to destroy."
clauses = ["util.smartptr.shared.create","util.smartptr.shared.obs","util.smartptr.shared.dest"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Slot {
    int* p = nullptr;
    ~Slot() { if (p) ++*p; }
};
int main() {
    auto values = std::make_shared<int[]>(2);
    int n = 40 + values[1];
    {
        auto a = std::make_shared<Slot[2]>();
        a[0].p = &n;
        a[1].p = &n;
        std::shared_ptr<Slot[]> b = a;
        a.reset();
        if (n != 40 || b.use_count() != 1) return 1;
    }
    return n;
}
