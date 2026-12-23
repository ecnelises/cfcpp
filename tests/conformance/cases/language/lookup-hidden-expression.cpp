/* cf-test
purpose = "Call a member function hiding an enclosing class template."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct call {};
struct Obj {
  int call(int x) { return x; }
  int f() { return call(42); }
};
int main() { return Obj{}.f(); }
