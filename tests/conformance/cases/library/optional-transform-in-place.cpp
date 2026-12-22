/* cf-test
purpose = "Transform directly initializes the contained result and requires neither copy nor move construction of the result type."
clauses = ["optional.monadic","class.copy.elision"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <optional>
struct Immobile {
    int n;
    Immobile(int value) : n(value) {}
    Immobile(const Immobile&) = delete;
    Immobile(Immobile&&) = delete;
};
int main() {
    auto x = std::optional<int>(42).transform([](int i) { return Immobile(i); });
    return x->n;
}
