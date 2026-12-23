/* cf-test
purpose = "Deduce an abbreviated conversion operator from an rvalue"
clauses = ["dcl.fct","class.conv.fct"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  operator int(this auto &&self) { return self.x; }
};
int main() { return S{42}; }
