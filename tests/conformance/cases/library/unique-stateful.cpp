/* cf-test
purpose = "Move assignment deletes the old object with the old deleter before transferring the new deleter state."
clauses = ["unique.ptr.single.asgn","unique.ptr.single.dtor","unique.ptr.single.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Record {
    int* sum;
    int scale;
    void operator()(int* p) { *sum += scale * *p; delete p; }
};
int main() {
    int n = 0;
    {
        std::unique_ptr<int, Record> a(new int(2), Record{&n,3});
        std::unique_ptr<int, Record> b(new int(6), Record{&n,6});
        a = std::move(b);
        if (n != 6 || b || a.get_deleter().scale != 6) return 1;
    }
    return n;
}
