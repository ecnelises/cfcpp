/* cf-test
purpose = "Retain noexcept in the function pointer type"
clauses = ["dcl.fct","except.spec"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this const S &s) noexcept { return s.x; }
};
int main() {
  int (*p)(const S &) noexcept = &S::get;
  return noexcept(p(S{42})) ? p(S{42}) : 0;
}
