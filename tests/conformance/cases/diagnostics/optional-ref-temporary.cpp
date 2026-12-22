/* cf-test
purpose = "Construction of a reference optional cannot bind its reference to a temporary integer."
clauses = ["optional.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.overload.none"
*/
#include <optional>
int main() {
    std::optional<const int&> x(42); // cf-fail
}
