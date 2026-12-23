/* cf-test
purpose = "Prefer a constrained overload exactly when the derived object has the requested member"
clauses = ["dcl.fct","temp.constr.order"]
mode = "run"
result = 42
years = [23,26]
*/
struct B {
  int get(this auto &s)
    requires requires { s.x; }
  {
    return s.x;
  }
  int get(this auto &) { return 22; }
};
struct D : B {
  int x;
};
int main() {
  B b;
  D d{{}, 20};
  return b.get() + d.get();
}
