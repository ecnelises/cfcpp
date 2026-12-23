/* cf-test
purpose = "Directly bind the sole reference-related element of a list"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "run"
result = 42
*/
struct X {
  int i;
};
int main() {
  X x{40};
  X &y{x};
  y.i += 2;
  return x.i;
}
