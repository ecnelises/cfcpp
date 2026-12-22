/* cf-test
purpose = "A user-provided default constructor permits a const object even when a member is untouched"
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n;
  int v;
  X() : v(42) {}
};
int main() {
  const X x;
  return x.v;
}
