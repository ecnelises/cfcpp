/* cf-test
purpose = "Exclude local names in a sibling member."
clauses = ["class.mem"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int g(T a) {
    int missing = a;
    return missing;
  }
  int f(T x) {
    int n = x;
    return missing(n); // cf-fail
  }
};
int main() { return 42; }
