/* cf-test
purpose = "Accept implicitly convertible accessor results in an unevaluated message."
clauses = ["dcl.pre", "expr.context"]
mode = "run"
result = 42
years = [26]
*/
struct M {
  double size();
  const char *data();
};
static_assert(true, M{});
int main() { return 42; }
