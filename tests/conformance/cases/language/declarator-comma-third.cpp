/* cf-test
purpose = "Two ambiguous arguments are followed by a value argument"
clauses = ["dcl.ambig.res","dcl.fct","dcl.init"]
mode = "run"
result = 42
hosted = false
*/
struct Triple {
  int value;
  Triple(int a, int b, int c) : value(a + b + c) {}
};
int main() {
  int x = 20, y = 21, z = 1;
  Triple r(int(x), int(y), z);
  return r.value;
}
