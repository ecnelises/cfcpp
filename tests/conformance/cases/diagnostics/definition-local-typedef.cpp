/* cf-test
purpose = "Track a local typedef of int."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  typedef int I;
  I x = 1;
  return missing(x); // cf-fail
  return 0;
}
int main() { return 42; }
