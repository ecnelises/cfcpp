/* cf-test
purpose = "Leave a successful assertion message unevaluated."
clauses = ["dcl.pre", "expr.context"]
mode = "run"
result = 42
years = [26]
*/
struct M {
  int size();
  char *data();
};
M make();
static_assert(true, make());
int main() { return 42; }
