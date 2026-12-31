/* cf-test
purpose = "Check an externally defined class template constructor."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  A();
};
template<class T> A<T>::A() { missing(42); } // cf-fail
int main() { return 42; }
