/* cf-test
purpose = "Parameters and block variables still hide fields of a local class"
clauses = ["basic.lookup.unqual", "class.member.lookup"]
mode = "run"
result = 42
*/
int f(int x) {
  struct Data {
    int x;
    int read(int x) { return x + this->x; }
    int copy() { int x = 1; return x; }
  } d{x};
  return d.read(40) + d.copy();
}
int main() { return f(1); }
