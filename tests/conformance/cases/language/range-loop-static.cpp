/* cf-test
purpose = "Prefer a pair of static members over deleted free functions."
clauses = ["stmt.ranged", "class.static.mfct"]
mode = "run"
result = 42
*/
namespace N {
int a[2] = {20, 22};
template<class T> struct R {
  static T *begin() { return a; }
  static T *end() { return a + 2; }
};
int *begin(R<int> &) = delete;
int *end(R<int> &) = delete;
} // namespace N
int read(N::R<int> &r) {
  int s = 0;
  for (int x : r)
    s += x;
  return s;
}
int main() {
  N::R<int> r{};
  return read(r);
}
