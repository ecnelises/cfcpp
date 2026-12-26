/* cf-test
purpose = "Retain a conversion from a null void pointer until constant evaluation checks the edition."
clauses = ["expr.const", "expr.static.cast"]
mode = "diagnose"
code = "E.constexpr"
years = [20, 23]
*/
constexpr auto result =
    static_cast<int *>(static_cast<void *>(nullptr)); // cf-fail
