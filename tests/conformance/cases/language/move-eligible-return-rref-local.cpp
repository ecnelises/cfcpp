/* cf-test
purpose = "Bind an rvalue reference result to a named local rvalue reference."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
years = [23, 26]
*/
int &&f(int &a) {
  int &&r = static_cast<int &&>(a);
  return r;
}
int main() {
  int x = 42;
  return f(x);
}
