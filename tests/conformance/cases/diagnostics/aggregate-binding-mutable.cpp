/* cf-test
purpose = "Reject a constant read through an rvalue reference to a mutable temporary."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct R {
  int &&n;
};
constexpr R r{42};
static_assert(r.n == 42); // cf-fail
int main() { return r.n; }
