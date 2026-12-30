/* cf-test
purpose = "Force a class assertion when measuring the array."
clauses = ["temp.inst", "expr.sizeof"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4); // cf-fail
  T data;
};
using A = Box<int>[2];
static_assert(sizeof(A) > 0);
int main() { return 42; }
