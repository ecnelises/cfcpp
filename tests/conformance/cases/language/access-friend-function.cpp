/* cf-test
purpose = "An inline hidden friend has access to private members of its associated class."
clauses = ["class.friend","basic.lookup.argdep"]
mode = "run"
result = 42
*/
class X {
  int n = 42;
  friend int read(const X &x) { return x.n; }
};
int main() {
  X x;
  return read(x);
}
