/* cf-test
purpose = "Supply an object copy to unary minus"
clauses = ["dcl.fct","over.unary"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int operator-(this S s) { return -s.x; }
};
int main() { return -S{-42}; }
