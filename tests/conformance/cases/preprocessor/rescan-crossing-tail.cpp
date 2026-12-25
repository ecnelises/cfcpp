/* cf-test
purpose = "A function macro can consume the rest of a call outside a replacement while its parent stays disabled."
clauses = ["cpp.rescan"]
mode = "constexpr"
*/
constexpr int finish(int n) { return n; }
#define OPEN(x) STEP(x
#define STEP(x) finish(x)
#define finish(x) OPEN(x))
static_assert(finish(42) == 42);
