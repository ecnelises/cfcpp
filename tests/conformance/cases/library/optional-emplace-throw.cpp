/* cf-test
purpose = "Failed replacement destroys the old object exactly once, leaves the optional empty and permits later re-engagement."
clauses = ["optional.assign","optional.mod","optional.dtor"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
struct Item {
    int* counter;
    Item(int* c, bool fail) : counter(c) { if (fail) throw 7; }
    ~Item() { *counter += 21; }
};
int main() {
    int count = 0;
    {
        std::optional<Item> value(std::in_place, &count, false);
        try {
            value.emplace(&count, true);
            return 1;
        } catch (int error) {
            if (value || error != 7 || count != 21) return 2;
        }
        value.emplace(&count, false);
    }
    return count;
}
