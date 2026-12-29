/* cf-test
purpose = "Deduce template arguments from the return type of a function reference."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
int main() {
  int (&r)() = f;
  return r();
}
