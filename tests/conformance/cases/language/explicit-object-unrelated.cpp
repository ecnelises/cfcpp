/* cf-test
purpose = "Perform a user-defined conversion to the explicit object parameter"
clauses = ["dcl.fct","class.conv.fct"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  operator int() const { return 42; }
  int get(this int n) { return n; }
};
int main() { return S{}.get(); }
