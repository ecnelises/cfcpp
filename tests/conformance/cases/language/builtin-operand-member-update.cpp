/* cf-test
purpose = "A better member operator takes precedence."
clauses = ["over.built"]
mode = "run"
result = 42
*/
struct C {
  int n = 41;
  operator int &() { return n; }
  int operator++() { return 42; }
};
int main() {
  C c;
  return ++c;
}
