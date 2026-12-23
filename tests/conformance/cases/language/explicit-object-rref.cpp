/* cf-test
purpose = "Bind an rvalue object parameter to the class prvalue"
clauses = ["dcl.fct","dcl.init.ref"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this S &&s) { return s.x; }
};
int main() { return S{42}.get(); }
