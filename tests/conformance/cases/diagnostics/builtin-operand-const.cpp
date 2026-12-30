/* cf-test
purpose = "A const reference cannot make an update viable."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  int n = 41;
  operator const int &() const { return n; }
};
int main() {
  C c;
  return ++c; // cf-fail
}
