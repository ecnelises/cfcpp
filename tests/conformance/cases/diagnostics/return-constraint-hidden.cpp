/* cf-test
purpose = "A local variable hides a type concept of the same name."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<class T>
concept C = sizeof(T) == 4;
int main() {
  int C;
  static_assert(requires(int x) {
    { x } -> C; // cf-fail
  });
  return 42;
}
