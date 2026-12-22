/* cf-test
purpose = "C++20 optional has no transform member."
clauses = ["optional.optional"]
mode = "diagnose"
years = [20]
code = "E.lookup.member"
*/
#include <optional>
int main() {
    std::optional<int> p(42);
    return p.transform([](int i) { return i; }).value(); // cf-fail
}
