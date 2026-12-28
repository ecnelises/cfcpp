/* cf-test
purpose = "Find the start of the function argument pack after a fixed argument even with a grouped comparison."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<class... T> int visit(int v, T... values) {
  return (values + ... + v);
}
template<int... Ns> int test() {
  int result[] = {visit(40, (Ns < 10)...)};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
