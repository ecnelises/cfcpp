/* cf-test
purpose = "A conversion back from void pointer cannot be evaluated in a constant expression before C++26."
clauses = ["expr.const", "expr.static.cast"]
mode = "diagnose"
code = "E.constexpr"
years = [20, 23]
*/
constexpr int value = 42;
constexpr const void *p = &value;
constexpr auto result = static_cast<const int *>(p); // cf-fail
