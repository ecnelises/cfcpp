/* cf-test
purpose = "A static member hides a namespace alias in a second alias declaration."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct X {
  static constexpr int M = 1;
  using A = M; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }
