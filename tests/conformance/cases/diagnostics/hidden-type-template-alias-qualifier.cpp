/* cf-test
purpose = "An alias template used in a qualifier obeys the same hiding rule."
clauses = ["temp.names", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template"
*/
template<class> struct Y {
  using type = int;
};
template<class T> using M = Y<T>;
struct X {
  int M;
  M<int>::type x; // cf-fail
};
int main() { return X{2, 42}.x; }
