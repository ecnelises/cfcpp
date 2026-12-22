/* cf-test
purpose = "A null pointer with a deleter has a control block and invokes the deleter once with a null argument."
clauses = ["util.smartptr.shared.const","util.smartptr.shared.dest","util.smartptr.getdeleter"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Record {
    int* result;
    void operator()(int* p) const { if (!p) *result = 42; }
};
int main() {
    int n = 0;
    {
        std::shared_ptr<int> a(nullptr, Record{&n});
        auto b = a;
        if (a || b != nullptr || a.use_count() != 2) return 1;
        if (std::get_deleter<int>(a)) return 2;
        auto d = std::get_deleter<Record>(a);
        if (!d || d->result != &n || std::get_deleter<Record>(b) != d) return 3;
    }
    return n;
}
