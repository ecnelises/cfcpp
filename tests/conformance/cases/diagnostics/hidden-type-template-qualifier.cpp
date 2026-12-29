/* cf-test
purpose = "The name preceding the template argument list is not immediately followed by a scope operator."
clauses = ["temp.names", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template"
*/
template<class> struct M {
  using type = int;
};
struct X {
  int M;
  M<int>::type x; // cf-fail
};
int main() { return X{2, 42}.x; }
