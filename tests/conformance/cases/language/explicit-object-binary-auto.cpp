/* cf-test
purpose = "Deduce a prvalue object for an abbreviated binary operator"
clauses = ["dcl.fct","over.binary","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int operator+(this auto &&s, int y) { return s.x + y; }
};
int main() { return S{40} + 2; }
