/* cf-test
purpose = "The control block remembers the original pointer type even for non-virtual base and void observers."
clauses = ["util.smartptr.shared.const","util.smartptr.shared.dest"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Base { int x; };
struct X : Base {
    int* p;
    explicit X(int* q) : p(q) { x = 21; }
    ~X() { *p += x; }
};
int main() {
    int n = 0;
    {
        std::shared_ptr<Base> p(new X(&n));
        std::shared_ptr<void> q(new X(&n));
    }
    return n;
}
