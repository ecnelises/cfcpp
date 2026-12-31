/* cf-test
purpose = "Check an externally defined function call operator."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int operator()(T);
};
template<class T> int A<T>::operator()(T x) { return missing(42); } // cf-fail
int main() { return 42; }
