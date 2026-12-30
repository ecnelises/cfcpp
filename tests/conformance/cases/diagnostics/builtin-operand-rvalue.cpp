/* cf-test
purpose = "An rvalue reference result is not a modifiable lvalue."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  int n = 41;
  operator int &&() { return static_cast<int &&>(n); }
};
int main() {
  C c;
  return ++c; // cf-fail
}
