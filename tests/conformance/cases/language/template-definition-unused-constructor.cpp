/* cf-test
purpose = "Do not default-construct an unused inline static object."
clauses = ["temp.inst","class.static.data"]
mode = "run"
result = 42
*/
int calls;
struct V {
  int n;
  V() : n(++calls) {}
};
template <class T> struct X {
  inline static V v;
};
int main() {
  X<char> c;
  int n = X<int>::v.n;
  return 40 + n + calls;
}
