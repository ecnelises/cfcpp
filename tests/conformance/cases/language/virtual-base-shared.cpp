/* cf-test
purpose = "Writing through one branch updates the subobject observed on the other."
clauses = ["class.mi"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {};
int main() {
  D d;
  L &l = d;
  R &r = d;
  l.n = 42;
  return r.n;
}
