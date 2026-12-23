/* cf-test
purpose = "Retain volatile on the pointed-to class in decltype of this"
clauses = ["class.mfct","dcl.type.cv","expr.prim.this"]
mode = "run"
result = 42
*/
struct S {
  int x;
  int f() volatile {
    decltype(this) p = this;
    return p->x;
  }
};
int main() {
  volatile S s{42};
  return s.f();
}
