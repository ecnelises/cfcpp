/* cf-test
purpose = "Use a parameter pack in a folded predicate."
clauses = ["dcl.contract.func", "expr.prim.fold", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <typename... T>
int f(T... args) pre(((args > 0) && ...)) post(r : r == 42) {
  return (args + ...);
}
int main() { return f(12, 16, 14); }
