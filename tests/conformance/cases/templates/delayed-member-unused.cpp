/* cf-test
purpose = "A class specialization does not need every nonvirtual member definition."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct T;
template<class U> struct M {
  int f() { return U{}.n; }
};
int main() {
  M<T> m;
  return 42;
}
