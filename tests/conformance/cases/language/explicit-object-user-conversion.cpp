/* cf-test
purpose = "A user-defined conversion can initialize an explicit object argument."
clauses = ["dcl.fct", "over.match.funcs", "class.conv.fct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct S {
  int n;
  operator int() const { return n; }
  int add(this int value, int delta) { return value + delta; }
};
int main() { return S{40}.add(2); }
