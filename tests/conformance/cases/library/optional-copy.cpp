/* cf-test
purpose = "Copy construction creates a contained object while assignment between engaged optionals assigns in place."
clauses = ["optional.ctor","optional.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
struct Item {
    int n;
    explicit Item(int v) : n(v) {}
    Item(const Item& other) : n(other.n + 1) {}
    Item& operator=(const Item& other) {
        n = other.n + 1;
        return *this;
    }
};
int main() {
    std::optional<Item> a(std::in_place, 40);
    auto b = a;
    a = b;
    if (b->n != 41) return 1;
    return a->n;
}
