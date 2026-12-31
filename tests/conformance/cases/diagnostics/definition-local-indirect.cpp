/* cf-test
purpose = "Retain fixed type through pointer indirection."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T arg, int n) {
  int **v = nullptr;
  return unknown(*v); // cf-fail
}
int main() { return 42; }
