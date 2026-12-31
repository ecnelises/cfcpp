/* cf-test
purpose = "Track a local pointer alias."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  using I = int *;
  I x = nullptr;
  return missing(x); // cf-fail
  return 0;
}
int main() { return 42; }
