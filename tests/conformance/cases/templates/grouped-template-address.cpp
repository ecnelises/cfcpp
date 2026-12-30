/* cf-test
purpose = "Resolve the address of a grouped function template specialization."
clauses = ["temp.fct", "over.over"]
mode = "run"
result = 42
*/
template<class T> int(f)(T x) { return x + 2; }
int main() {
  int (*p)(int) = f<int>;
  return p(40);
}
