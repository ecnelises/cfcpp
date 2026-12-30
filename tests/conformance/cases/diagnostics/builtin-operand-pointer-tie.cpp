/* cf-test
purpose = "Two unrelated pointer conversions make indirection ambiguous."
clauses = ["over.built"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct C {
  operator int *() const { return nullptr; }
  operator double *() const { return nullptr; }
};
int main() { return *C{}; } // cf-fail
