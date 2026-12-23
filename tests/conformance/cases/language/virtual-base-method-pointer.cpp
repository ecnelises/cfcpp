/* cf-test
purpose = "Apply a base member function pointer through a shared base."
clauses = ["class.mi","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct V {
  int n = 41;
  int f(int i) { return n + i; }
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {};
int main() {
  D d;
  auto f = &V::f;
  return (d.*f)(1);
}
