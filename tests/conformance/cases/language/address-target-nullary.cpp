/* cf-test
purpose = "Deduce a template parameter occurring only in the return type."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T get() { return T(42); }
int main() {
  int (*p)() = get;
  return p();
}
