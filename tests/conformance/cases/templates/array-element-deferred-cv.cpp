/* cf-test
purpose = "Qualify a bounded array alias without completing a class."
clauses = ["temp.inst", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
using A = Box<int>[2];
using B = const A;
int main() { return 42; }
