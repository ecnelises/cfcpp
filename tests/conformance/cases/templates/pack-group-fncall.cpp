/* cf-test
purpose = "Ignore a grouped right shift in a function argument pack."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<class... T> int visit(int v, T... values) {
  return (values + ... + v);
}
template<int... Ns> int test() {
  int result[] = {visit(40, (Ns >> 3)...)};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
