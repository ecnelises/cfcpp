/* cf-test
purpose = "Treat a grouped function parameter with a typed argument as a declaration."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct N {
  int i;
};
struct Box {
  N x;
};
N wrap(int i) { return N{i}; }
int f(N (*p)(int)) { return p(42).i; }
int main() {
  int f(N(wrap(int)));
  return f(wrap);
}
