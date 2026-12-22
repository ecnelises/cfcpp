/* cf-test
purpose = "The object is destroyed as soon as the last strong owner leaves, even when weak references survive."
clauses = ["util.smartptr.shared.create","util.smartptr.shared.dest","util.smartptr.weak.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Item {
    int* total;
    explicit Item(int* p) : total(p) {}
    ~Item() { ++*total; }
};
int main() {
    int n = 41;
    std::weak_ptr<Item> w;
    {
        auto p = std::make_shared<Item>(&n);
        w = p;
        auto hold = w.lock();
        if (!hold || hold.get() != p.get() || w.use_count() != 2) return 1;
        p.reset();
        if (w.expired() || n != 41 || hold.use_count() != 1) return 2;
    }
    if (!w.expired() || w.lock() || w.use_count() != 0) return 3;
    w.reset();
    return n;
}
