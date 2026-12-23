/* cf-test
purpose = "A value as a later argument disambiguates a functional conversion"
clauses = ["dcl.ambig.res","dcl.fct","dcl.init"]
mode = "run"
result = 42
hosted = false
*/
struct Box {
  int value;
  Box(int a, int b) : value(a + b) {}
};
int main() {
  int n = 40, m = 2;
  Box x(int(n), m);
  return x.value;
}
