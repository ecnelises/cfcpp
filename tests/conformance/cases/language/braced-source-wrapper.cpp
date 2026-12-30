/* cf-test
purpose = "Compare a viable wrapper against a nonviable nested conversion to a copy parameter."
clauses = ["over.best.ics", "over.match.list", "over.ics.list"]
mode = "run"
result = 42
*/
struct Entry {
  Entry(int, int) {}
  Entry(const Entry &) {}
};
struct Pair {
  int a, b;
};
struct Wrapped {
  int n;
  Wrapped(Pair p) : n(p.a * p.b) {}
};
int call(Entry) { return 1; }
int call(Wrapped w) { return w.n; }
int main() { return call({{6, 7}}); }
