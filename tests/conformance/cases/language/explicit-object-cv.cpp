/* cf-test
purpose = "Choose the overload preserving object constness"
clauses = ["dcl.fct","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this S &s) { return s.x; }
  int get(this const S &s) { return s.x + 1; }
};
int main() {
  S a{20};
  const S b{21};
  return a.get() + b.get();
}
