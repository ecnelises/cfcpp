/* cf-test
purpose = "Distinguish lvalue and rvalue overloads on the object"
clauses = ["dcl.fct","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this S &s) { return s.x; }
  int get(this S &&s) { return s.x + 1; }
};
int main() {
  S a{20};
  return a.get() + S{21}.get();
}
