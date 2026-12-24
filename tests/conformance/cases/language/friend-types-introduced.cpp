/* cf-test
purpose = "Introduce multiple namespace classes with elaborated specifiers."
clauses = ["class.friend", "dcl.type.elab"]
mode = "run"
result = 42
years = [26]
*/
class X {
  friend class A, struct B;
  int n = 21;
};
struct A {
  static int get(X x) { return x.n; }
};
struct B {
  static int get(X x) { return x.n; }
};
int main() { return A::get({}) + B::get({}); }
