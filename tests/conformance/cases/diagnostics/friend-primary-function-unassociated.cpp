/* cf-test
purpose = "Reject ordinary lookup before the namespace definition."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct X {
  template<class T> friend int f(T);
};
int main() {
  return f(1); // cf-fail
}
template<class T> int f(T) { return 42; }
