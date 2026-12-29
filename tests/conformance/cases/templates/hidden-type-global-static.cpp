/* cf-test
purpose = "Global qualification bypasses the static member."
clauses = ["basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
using M = int;
template<class T> struct X {
  static constexpr int M = 1;
  ::M a;
};
int main() { return sizeof(X<int>) ? 42 : 0; }
