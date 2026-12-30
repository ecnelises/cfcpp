/* cf-test
purpose = "Create permanent storage for a constinit reference member."
clauses = ["dcl.constinit"]
mode = "run"
result = 42
*/
struct R {
  const int &n;
};
constinit R a{42};
int main() { return a.n; }
