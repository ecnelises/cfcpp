/* cf-test
purpose = "N5050 deletes a defaulted union destructor when the selected default constructor is non-trivial."
clauses = ["class.dtor","class.default.ctor"]
mode = "accept"
[cxx26]
mode = "diagnose"
code = "E.dtor.deleted"
*/
union U {
  int n;
  U() : n(0) {}
};
int main() {
  U u; // cf-fail
  return u.n;
}
