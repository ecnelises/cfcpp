/* cf-test
purpose = "Two private members still select the member protocol."
clauses = ["stmt.ranged", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
namespace N {
int a[2] = {20, 22};
template<class T> struct R {
private:
  T *begin();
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
