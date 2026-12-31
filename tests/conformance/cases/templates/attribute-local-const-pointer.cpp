/* cf-test
purpose = "Pointer qualifiers after a dependent type do not hide a declarator."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T *const p = &arg;
  return *p;
}
int main() { return f(42); }
