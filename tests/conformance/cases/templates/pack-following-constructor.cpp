/* cf-test
purpose = "Use a pack-constrained converting constructor for elements of an initializer list."
clauses = ["temp.variadic", "over.ics.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
#include <type_traits>
struct Value { template<class U> Value(U&&) {} };
template<class T> struct R {
    int score = 0;
    R(T&&) {}
    R(const T&) {}
    R(std::initializer_list<R> items) {
        for (auto& item : items) score += item.score;
    }
    template<class... U, std::enable_if_t<std::is_constructible_v<T, U...>, int> = 0>
    R(U&&...) : score(21) {}
    R(const R&) = delete;
    R(R&&) = default;
};
int main() {
    R<Value> r = {"answer", 42};
    return r.score;
}
