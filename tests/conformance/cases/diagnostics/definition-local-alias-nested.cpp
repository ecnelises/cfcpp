/* cf-test
purpose = "Preserve a fixed local type alias in a nested block."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  using I = int;
  {
    I x = 42;
    return missing(x); // cf-fail
  }
  return 0;
}
int main() { return 42; }
