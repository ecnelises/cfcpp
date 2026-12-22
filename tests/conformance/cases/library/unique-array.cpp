/* cf-test
purpose = "The array factory value-initializes scalars and the array deleter destroys every element when reset."
clauses = ["unique.ptr.create","unique.ptr.runtime.ctor","unique.ptr.runtime.observers","unique.ptr.runtime.modifiers","unique.ptr.dltr.dflt1"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Item {
    int* count = nullptr;
    ~Item() { if (count) ++*count; }
};
int main() {
    auto a = std::make_unique<int[]>(4);
    int sum = a[0] + a[3] + 40;
    auto b = std::make_unique<Item[]>(2);
    b[0].count = &sum;
    b[1].count = &sum;
    b.reset();
    if (b) return 1;
    return sum;
}
