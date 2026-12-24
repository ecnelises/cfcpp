/* cf-test
purpose = "Preserve hidden friends returning a class value."
clauses = ["class.friend", "basic.lookup.argdep"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
struct N {
  int n;
};
class X {
  int n = 42;
  friend N f(X x) { return N{x.n}; }
};
int main() { return f(X{}).n; }
