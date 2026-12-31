/* cf-test
purpose = "Locate the parameter list after the conversion type."
clauses = ["temp.res", "class.conv.fct"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  operator int() const;
};
template<class T> A<T>::operator int() const { return missing(42); } // cf-fail
int main() { return 42; }
