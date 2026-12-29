/* cf-test
purpose = "A size query still resolves an ordinary expression naming a static member."
clauses = ["basic.lookup.unqual", "expr.sizeof"]
mode = "run"
result = 42
*/
using M = int;
template<class T> struct X {
  static constexpr int M = 1;
  int f() { return sizeof(M) + 38; }
};
int main() { return X<int>{}.f(); }
