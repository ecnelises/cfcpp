/* cf-test
purpose = "Check the body after a trailing return type."
clauses = ["class.mem"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  auto f(T x) -> int {
    int n = 0;
    return missing(n); // cf-fail
  }
};
int main() { return 42; }
