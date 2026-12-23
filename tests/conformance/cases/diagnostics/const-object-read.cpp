/* cf-test
purpose = "A mutable subobject of a constexpr variable is not readable in a constant expression."
clauses = ["expr.const","dcl.stc"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  mutable int m;
};
constexpr X x{42, 1};
static_assert(x.m == 1); // cf-fail
int main() { return x.n; }
