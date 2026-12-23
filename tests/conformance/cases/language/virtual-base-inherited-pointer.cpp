/* cf-test
purpose = "The address of an inherited data member names its declaring class."
clauses = ["class.mi","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct A {
  int n = 42;
};
struct B : virtual A {};
struct D : B {};
int main() {
  D d;
  auto p = &D::n;
  return d.*p;
}
