/* cf-test
purpose = "A template data member hides an outer type in the next member declaration."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct X {
  int M;
  M a; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }
