/* cf-test
purpose = "Check both branches for a non-template class definition."
clauses = ["stmt.if", "expr.prim.lambda"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Big {
  int data;
};
using T = Big;
struct S {
  static_assert([] {
    if constexpr (sizeof(T) == 1)
      return T::absent; // cf-fail
    else
      return 42;
  }() == 42);
};
int main() { return 42; }
