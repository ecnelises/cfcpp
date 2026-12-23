/* cf-test
purpose = "Resolve the left operand as an explicit object parameter"
clauses = ["dcl.fct","over.binary"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int operator+(this S const &s, int y) { return s.x + y; }
};
int main() {
  S s{40};
  return s + 2;
}
