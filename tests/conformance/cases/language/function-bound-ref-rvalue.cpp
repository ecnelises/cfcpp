/* cf-test
purpose = "Bind an rvalue reference to a function specialization."
clauses = ["over.over", "dcl.init.ref"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
int main() {
  int (&&r)() = f;
  return r();
}
