/* cf-test
purpose = "Explicit lifetime operations allow an inactive class variant with no default constructor to be used again after destruction."
clauses = ["class.union","basic.life","specialized.construct","specialized.destroy"]
mode = "run"
result = 42
*/
#include <memory>
struct Item {
    int* sum;
    Item(int* p) : sum(p) {}
    ~Item() { *sum += 21; }
};
union Storage {
    char inactive;
    Item item;
    Storage() : inactive() {}
    ~Storage() {}
};
int main() {
    Storage storage;
    int sum = 0;
    for (int i = 0; i < 2; ++i) {
        auto p = std::construct_at(&storage.item, &sum);
        std::destroy_at(p);
    }
    return sum;
}
