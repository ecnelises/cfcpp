/* cf-test
purpose = "Allow a parenthesized indirect call in a functional conversion."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct N {
  int i;
};
struct X {
  N n;
};
int read(int i) { return i; }
int main() {
  int i = 42;
  int (*p)(int) = read;
  X x(N((*p)(i)));
  return x.n.i;
}
