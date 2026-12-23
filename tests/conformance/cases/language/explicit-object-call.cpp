/* cf-test
purpose = "Supply the object parameter through a call expression"
clauses = ["dcl.fct","over.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int operator()(this S const &s, int y) { return s.x + y; }
};
int main() { return S{40}(2); }
