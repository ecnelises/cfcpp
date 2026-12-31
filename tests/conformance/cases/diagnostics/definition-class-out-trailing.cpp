/* cf-test
purpose = "Check an external definition with a trailing result type."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  auto f(T t) -> int;
};
template<class T> auto A<T>::f(T t) -> int { return missing(42); } // cf-fail
int main() { return 42; }
