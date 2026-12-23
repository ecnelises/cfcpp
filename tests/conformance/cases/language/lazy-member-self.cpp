/* cf-test
purpose = "Preserve the implicit object in an associated constraint"
clauses = ["expr.prim.this","temp.constr"]
mode = "run"
result = 42
*/
template <class D> struct B {
  int n() const { return 42; }
  int f() const
    requires requires { this->n(); }
  {
    return n();
  }
};
int main() {
  B<int> b;
  return b.f();
}
