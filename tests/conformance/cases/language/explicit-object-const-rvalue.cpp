/* cf-test
purpose = "Prefer the rvalue binding between const references"
clauses = ["dcl.fct","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this const S &) { return 0; }
  int f(this const S &&) { return 42; }
};
int main() { return S{}.f(); }
