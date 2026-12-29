/* cf-test
purpose = "A non-dependent base is searched during the class template definition."
clauses = ["basic.lookup.unqual", "temp.res"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
struct B {
  int M;
};
template<class T> struct X : B {
  M a; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 1; }
