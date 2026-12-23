/* cf-test
purpose = "Explicitly defaulted operations retain the correct destination links."
clauses = ["class.mi","class.copy.assign","class.copy.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {
  D() = default;
  D(const D &) = default;
  D &operator=(const D &) = default;
};
int main() {
  D d;
  D e = d;
  d.n = 3;
  d = e;
  return d.n;
}
