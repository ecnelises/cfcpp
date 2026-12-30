/* cf-test
purpose = "Find a better hidden friend operator by argument-dependent lookup."
clauses = ["over.match.oper", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct C {
  operator int() const { return 0; }
  friend int operator~(C) { return 42; }
};
int main() { return ~C{}; }
