/* cf-test
purpose = "A member function template hides a type used for a data member."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct X {
  template<class> static int M() { return 42; }
  M a; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }
