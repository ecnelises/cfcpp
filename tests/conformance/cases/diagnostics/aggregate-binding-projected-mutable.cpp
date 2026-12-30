/* cf-test
purpose = "Reject constant reads of a mutable complete object's member through an aggregate reference."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct A {
  int v;
};
struct R {
  const int &v;
};
constexpr R r{A{42}.v};
static_assert(r.v == 42); // cf-fail
int main() { return r.v; }
