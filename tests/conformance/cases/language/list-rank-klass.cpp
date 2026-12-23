/* cf-test
purpose = "An exact scalar match beats a class conversion"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  X(int) {}
};
int f(X) { return 0; }
int f(int x) { return x; }
int main() { return f({42}); }
