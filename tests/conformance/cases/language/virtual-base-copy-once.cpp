/* cf-test
purpose = "A user-defined copy constructor of a virtual base is called only once."
clauses = ["class.mi","class.copy.ctor"]
mode = "run"
result = 42
*/
int copies = 0;
struct V {
  int n = 42;
  V() = default;
  V(const V &v) : n(v.n) { ++copies; }
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {};
int main() {
  D a;
  D b = a;
  return copies == 1 ? b.n : 1;
}
