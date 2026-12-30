/* cf-test
purpose = "An explicit constructor instantiation definition requires a definition."
clauses = ["temp.explicit", "temp.mem"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> struct X {
  X();
};
template X<int>::X(); // cf-fail
int main() { return 42; }
