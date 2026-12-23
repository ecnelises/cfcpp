/* cf-test
purpose = "Keep the object separate from a trailing function parameter pack"
clauses = ["dcl.fct","temp.variadic"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  template <class T, class... U> int sum(this T &&s, U... v) {
    return (s.x + ... + v);
  }
};
int main() {
  S s{20};
  return s.sum(10, 12);
}
