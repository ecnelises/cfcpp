/* cf-test
purpose = "An unusable begin member alone does not suppress ADL."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
int a[2] = {20, 22};
template<class T> struct R {
  T *begin() = delete;
};
int *begin(R<int> &) { return a; }
int *end(R<int> &) { return a + 2; }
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
