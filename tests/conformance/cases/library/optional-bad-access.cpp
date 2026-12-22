/* cf-test
purpose = "The checked observer of a disengaged optional throws bad_optional_access and leaves the original disengaged."
clauses = ["optional.observe","optional.bad.access"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
int main() {
    const std::optional<int> a;
    try {
        return a.value();
    } catch (const std::bad_optional_access& e) {
        return !a && *e.what() ? 42 : 1;
    }
    return 2;
}
