/* cf-test
purpose = "Check both branches for a non-template variable initializer."
clauses = ["stmt.if", "expr.prim.lambda"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Big {
  int data;
};
using T = Big;
int n = [] {
  if constexpr (sizeof(T) == 1)
    return T::absent; // cf-fail
  else
    return 42;
}();
int main() { return n; }
