/* cf-test
purpose = "Assignment of an intermediate object updates the parent without rebinding links."
clauses = ["class.mi","class.copy.assign"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V() : n(5) {}
};
struct Mid : virtual V {
  int m = 9;
};
struct D : Mid {
  int x = 1;
};
int main() {
  D a{};
  D b{};
  a.n = 42;
  static_cast<Mid &>(b) = a;
  return b.n;
}
