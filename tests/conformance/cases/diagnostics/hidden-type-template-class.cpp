/* cf-test
purpose = "An unqualified class template name is hidden by a field."
clauses = ["temp.names"]
mode = "diagnose"
code = "E.template"
*/
template<class> struct M {
  int v;
};
struct X {
  int M;
  M<int> x; // cf-fail
};
int main() { return X{2, {42}}.x.v; }
