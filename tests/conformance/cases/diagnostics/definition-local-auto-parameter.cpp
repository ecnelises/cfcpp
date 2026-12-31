/* cf-test
purpose = "Deduce a fixed type from a parameter."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  auto v = n;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
