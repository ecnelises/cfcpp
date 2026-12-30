/* cf-test
purpose = "Preserve an object reference through a typed pointer conversion."
clauses = ["expr.cast", "expr.static.cast"]
mode = "run"
result = 42
*/
template<class T> T &read(void *p) { return (T &)*(T *)p; }
int main() {
  int x = 42;
  return read<int>(&x);
}
