/* cf-test
purpose = "Locate the parameter list beyond the destructor name."
clauses = ["temp.res", "class.dtor"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  ~A();
};
template<class T> A<T>::~A() { missing(42); } // cf-fail
int main() { return 42; }
