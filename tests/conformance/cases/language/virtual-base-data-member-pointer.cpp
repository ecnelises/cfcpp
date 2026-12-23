/* cf-test
purpose = "Apply a base data member pointer directly to a derived object."
clauses = ["class.mi","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {};
int main() {
  D d;
  int V::*m = &V::n;
  return d.*m;
}
