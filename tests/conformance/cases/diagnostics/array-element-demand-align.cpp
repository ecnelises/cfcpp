/* cf-test
purpose = "Force a class assertion when inspecting the array alignment."
clauses = ["temp.inst", "expr.alignof"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4); // cf-fail
  T data;
};
using A = Box<int>[3];
static_assert(alignof(A) > 0);
int main() { return 42; }
