/* cf-test
purpose = "A virtual base of a virtual base is shared by every path."
clauses = ["class.mi"]
mode = "run"
result = 42
*/
struct A {
  int n = 1;
};
struct V : virtual A {
  int k = 2;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  int pad[4];
};
int main() {
  D d;
  L &l = d;
  R &r = d;
  r.n = 40;
  return l.n + r.k;
}
