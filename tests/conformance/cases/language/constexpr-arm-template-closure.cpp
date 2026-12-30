/* cf-test
purpose = "Preserve instantiation context in a non-generic closure nested inside a template."
clauses = ["stmt.if", "expr.prim.lambda.closure", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int f(T x) {
  return [x] {
    if constexpr (false)
      return x.missing();
    return 42;
  }();
}
int main() { return f(1); }
