/* cf-test
purpose = "A direct operand of decltype requires no complete class return type."
clauses = ["temp.inst","dcl.type.decltype"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static_assert(sizeof(T) > 8);
};
X<int> f();
using Y = decltype(f());
int main() { return 42; }
