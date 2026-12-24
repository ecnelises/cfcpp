/* cf-test
purpose = "A null reflection designates no type"
clauses = ["basic.splice"]
mode = "diagnose"
code = "E.splice.null"
years = [26]
*/
using I = decltype(^^::);
constexpr I x{};
using X = [:x:]; // cf-fail
