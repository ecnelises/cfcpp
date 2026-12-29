/* cf-test
purpose = "A compound requirement can mention an earlier parameter."
clauses = ["dcl.fct.default", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
int f(
    T a, int x = requires {
      { a + 1 };
    }) {
  return x + 41;
}
int main() { return f(1); }
