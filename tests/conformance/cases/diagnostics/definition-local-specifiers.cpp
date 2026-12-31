/* cf-test
purpose = "Recognize a sequence of integer specifiers."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  unsigned long long v = 1;
  return unknown(v); // cf-fail
}
int main() { return 42; }
