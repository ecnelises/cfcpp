/* cf-test
purpose = "Recognize a local deduced from a floating literal."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  auto v = 1.0f;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
