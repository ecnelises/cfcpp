/* cf-test
purpose = "Use the same class specialization after a discarded declaration."
clauses = ["class.default.ctor", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct D {
  int n = 42;
  D() = default;
};
int main() {
  if constexpr (false) {
    D<int> tmp;
  }
  return D<int>{}.n;
}
