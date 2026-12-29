/* cf-test
purpose = "Use the alias from the definition when a call hides that name."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
template<class T> int f(V) { return T(42); }
int main() {
  using V = int;
  return f<int>();
}
