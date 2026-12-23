/* cf-test
purpose = "Invoke a conversion function with a const object parameter"
clauses = ["dcl.fct","class.conv.fct"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  operator int(this const S & s) { return s.x; }
};
int main() {
  const S s{42};
  int n = s;
  return n;
}
