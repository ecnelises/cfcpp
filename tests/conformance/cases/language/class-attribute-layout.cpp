/* cf-test
purpose = "A GNU packed type still has no padding between its fields."
clauses = ["class.pre", "dcl.attr.grammar"]
mode = "run"
result = 42
*/
struct [[gnu::packed]] X {
  char a;
  int b;
};
static_assert(sizeof(X) == 5);
int main() { return 42; }
