/* cf-test
purpose = "A member function hides a type used as the return type of a later method."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct X {
  int M() { return 42; }
  M f() // cf-fail
  {
    return 42;
  }
};
int main() { return sizeof(X<int>) ? 42 : 0; }
