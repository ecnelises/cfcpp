/* cf-test
purpose = "Allow the global qualifier to name the otherwise hidden template."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class T> struct tag {
  int n;
};
struct Scope {
  int tag(int x) { return x; }
  int f() {
    ::tag<int> t{42};
    return tag(t.n);
  }
};
int main() { return Scope{}.f(); }
