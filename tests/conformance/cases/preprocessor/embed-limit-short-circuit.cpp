/* cf-test
purpose = "Evaluate a conditional parameter without evaluating the unused arm."
clauses = ["cpp.embed.param.limit", "cpp.cond"]
mode = "constexpr"
years = [26]
*/
constexpr int n =
#embed "embed.txt" limit(true ? 1 : (42 / 0))
;
static_assert(n == 'A');
