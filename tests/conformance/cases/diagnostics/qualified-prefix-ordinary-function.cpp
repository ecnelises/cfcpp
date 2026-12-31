/* cf-test
purpose = "Diagnose an invalid class disambiguator when instantiating a function template."
clauses = ["temp.names", "temp.res"]
mode = "diagnose"
code = "E.template"
*/
struct S {
  struct A {
    int x = 42;
  };
};
template<class> int g() {
  S::template A v; // cf-fail
  return v.x;
}
int main() { return g<int>(); }
