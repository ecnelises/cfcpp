/* cf-test
purpose = "Recognize a local deduced from nullptr."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  auto v = nullptr;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
