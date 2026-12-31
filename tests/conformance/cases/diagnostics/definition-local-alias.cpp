/* cf-test
purpose = "Track a local alias of int."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  using I = int;
  I v = 42;
  return unknown(v); // cf-fail
}
int main() { return 42; }
