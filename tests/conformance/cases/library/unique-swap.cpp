/* cf-test
purpose = "After swap, release returns the exchanged pointer without deletion and assigning nullptr invokes destruction."
clauses = ["unique.ptr.single.modifiers","unique.ptr.single.asgn","unique.ptr.special"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Item {
    int* sum;
    int n;
    ~Item() { *sum += n; }
};
int main() {
    int sum = 0;
    std::unique_ptr<Item> a(new Item{&sum, 17});
    std::unique_ptr<Item> b(new Item{&sum, 25});
    std::swap(a, b);
    Item* raw = a.release();
    if (sum || a || raw->n != 25) return 1;
    b = nullptr;
    if (sum != 17 || b) return 2;
    delete raw;
    return sum;
}
