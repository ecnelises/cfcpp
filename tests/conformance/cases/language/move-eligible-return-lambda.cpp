/* cf-test
purpose = "Move a lambda parameter into a converting return type."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "run"
result = 42
*/
struct From {
  int n = 42;
};
struct To {
  int n;
  To(From &) : n(1) {}
  To(From &&x) : n(x.n) {}
};
int main() {
  return [](From a) -> To { return (a); }(From{}).n;
}
