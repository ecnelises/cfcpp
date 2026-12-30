/* cf-test
purpose = "Do not explicitly instantiate the same constructor definition twice."
clauses = ["temp.explicit", "temp.mem"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> struct X {
  int value;
  X();
};
template<class T> X<T>::X() = default;
template X<int>::X();
template X<int>::X(); // cf-fail
int main() { return 42; }
