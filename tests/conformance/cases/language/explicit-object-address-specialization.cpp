/* cf-test
purpose = "Select a member specialization with an explicit reference argument"
clauses = ["dcl.fct","over.over"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  template <class T> int get(this T &&s) { return s.x; }
};
int main() {
  auto p = &S::get<S &>;
  S s{42};
  return p(s);
}
