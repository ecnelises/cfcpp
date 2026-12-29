/* cf-test
purpose = "Explicit qualification avoids the member function template."
clauses = ["basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
using M = int;
template<class T> struct X {
  template<class> static int M() { return 42; }
  ::M a;
};
int main() { return sizeof(X<int>) ? 42 : 0; }
