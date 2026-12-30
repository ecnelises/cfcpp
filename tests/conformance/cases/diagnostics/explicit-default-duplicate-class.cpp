/* cf-test
purpose = "Two explicit class instantiation definitions in the same unit conflict."
clauses = ["temp.explicit", "temp.spec"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> struct X {
  int value;
  X();
};
template<class T> X<T>::X() = default;
template struct X<int>;
template struct X<int>; // cf-fail
int main() { return 42; }
