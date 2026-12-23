/* cf-test
purpose = "A derived member declaration dominates the shared base declaration."
clauses = ["class.mi","class.member.lookup"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V() : n(1) {}
};
struct L : virtual V {};
struct R : virtual V {
  int n = 42;
};
struct D : L, R {};
int main() {
  D d;
  return d.n;
}
