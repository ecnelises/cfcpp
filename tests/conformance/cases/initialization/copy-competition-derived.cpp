/* cf-test
purpose = "Prefer the exact result when both class overloads use the same conversion despite a worse constructor."
clauses = ["over.match.copy", "over.ics.rank", "over.best.ics"]
mode = "run"
result = 42
*/
struct Source;
struct Base {
  int n;
  Base(int v) : n(v) {}
  Base(const Source &) : n(1) {}
};
struct Derived : Base { Derived() : Base(42) {} };
struct Source { operator Derived() { return {}; } };
int pick(Base) { return 2; }
int pick(Derived value) { return value.n; }
int main() {
  Source s;
  return pick(s);
}
