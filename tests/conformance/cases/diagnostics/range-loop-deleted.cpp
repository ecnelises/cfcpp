/* cf-test
purpose = "Do not fall back to a free function when member lookup selects a deleted function."
clauses = ["stmt.ranged", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
int a[2] = {20, 22};
template<class T> struct R {
  T *begin() = delete;
  T *end();
};
int *begin(R<int> &) { return a; }
int *end(R<int> &) { return a + 2; }
} // namespace N
int read(N::R<int> &r) {
  int s = 0;
  for (int x : r) // cf-fail
    s += x;
  return s;
}
int main() {
  N::R<int> r{};
  return read(r);
}
