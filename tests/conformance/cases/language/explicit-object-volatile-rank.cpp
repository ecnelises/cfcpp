/* cf-test
purpose = "Prefer a volatile reference over a const volatile reference"
clauses = ["dcl.fct","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f(this volatile S &) { return 42; }
  int f(this const volatile S &) { return 0; }
};
int main() {
  S a;
  return a.f();
}
