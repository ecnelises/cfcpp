/* cf-test
purpose = "An operator reached by a class conversion can tie with built-in prefix increment."
clauses = ["over.built"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct V {};
int operator++(V) { return 0; }
struct C {
  int n = 41;
  operator V() { return {}; }
  operator int &() { return n; }
};
int main() {
  C c;
  return ++c; // cf-fail
}
