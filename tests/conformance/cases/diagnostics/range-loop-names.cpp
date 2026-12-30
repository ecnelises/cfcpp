/* cf-test
purpose = "Type declarations with both endpoint names also suppress ADL."
clauses = ["stmt.ranged", "class.member.lookup"]
mode = "diagnose"
code = "E.lookup.member"
*/
namespace N {
int a[2] = {20, 22};
template<class T> struct R {
  using begin = T;
  using end = T;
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
