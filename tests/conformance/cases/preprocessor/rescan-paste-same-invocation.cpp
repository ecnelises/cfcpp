/* cf-test
purpose = "Tokens in a single replacement share the active macro names through nested rescans."
clauses = ["cpp.rescan", "cpp.concat"]
mode = "constexpr"
*/
constexpr int read(int n) { return n; }
#define CAT(x, y) x##y
#define read(x) CAT(re, ad)(x)
static_assert(read(42) == 42);
