/* cf-test
purpose = "Parse a hidden type name as a member call in statement position."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct name {};
struct C {
  int n = 0;
  void name(int x) { n = x; }
  int f(int v) {
    name(v);
    return n;
  }
};
int main() { return C{}.f(42); }
