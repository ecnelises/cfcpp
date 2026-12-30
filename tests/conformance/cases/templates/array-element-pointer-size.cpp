/* cf-test
purpose = "Measure the array pointer without forcing element instantiation."
clauses = ["temp.inst", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
using A = Box<int>[2];
static_assert(sizeof(A *) == 8);
int main() { return 42; }
