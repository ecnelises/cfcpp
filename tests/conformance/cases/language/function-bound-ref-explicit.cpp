/* cf-test
purpose = "Bind an explicitly specialized function name."
clauses = ["over.over"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
int main() {
  int (&r)() = f<int>;
  return r();
}
