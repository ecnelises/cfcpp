/* cf-test
purpose = "Match exception specifications on corresponding declarations."
clauses = ["temp.friend", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
struct X {
  template<class T> friend int f(T) noexcept;
};
template<class T> int f(T) { // cf-fail
  return 42;
}
int main() { return 42; }
