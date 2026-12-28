/* cf-test
purpose = "Deduce the type and value of an array extent from a function argument."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<class T, T N> int run(int (&)[N]) { return (int)N; }
int run(...) { return 1; }
int main() {
  int a[42]{};
  return run(a);
}
