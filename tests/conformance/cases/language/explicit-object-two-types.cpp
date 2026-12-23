/* cf-test
purpose = "Deduce the object and a distinct non-object parameter"
clauses = ["dcl.fct","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  template <class T, class U> int sum(this T &&s, U x) { return s.x + x; }
};
int main() {
  S s{2};
  return s.sum(40);
}
