/* cf-test
purpose = "Deduce a fixed type from an earlier local."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  int x = 42;
  auto v = x;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
