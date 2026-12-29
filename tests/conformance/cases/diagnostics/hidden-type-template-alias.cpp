/* cf-test
purpose = "An unqualified alias template name is hidden by a field."
clauses = ["temp.names"]
mode = "diagnose"
code = "E.template"
*/
template<class> using M = int;
struct X {
  int M;
  M<int> x; // cf-fail
};
int main() { return X{2, 42}.x; }
