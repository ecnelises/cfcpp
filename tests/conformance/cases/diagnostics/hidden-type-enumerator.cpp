/* cf-test
purpose = "The injected enumerator hides an outer alias in a pointer declaration."
clauses = ["basic.lookup.unqual", "dcl.enum"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct X {
  enum E { M = 42 };
  M *x; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }
