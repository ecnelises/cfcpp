/* cf-test
purpose = "An earlier static member function prevents lookup of an outer alias."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct X {
  static int M() { return 42; }
  using A = M; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }
