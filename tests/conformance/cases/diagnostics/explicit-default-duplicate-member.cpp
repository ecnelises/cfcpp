/* cf-test
purpose = "A class instantiation definition already covers its defined constructor."
clauses = ["temp.explicit", "temp.mem"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> struct X {
  int value;
  X();
};
template<class T> X<T>::X() = default;
template struct X<int>;
template X<int>::X(); // cf-fail
int main() { return 42; }
