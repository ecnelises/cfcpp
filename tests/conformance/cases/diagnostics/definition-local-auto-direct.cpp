/* cf-test
purpose = "Recognize a placeholder initialized in parentheses."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  auto v(42);
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
