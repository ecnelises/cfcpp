/* cf-test
purpose = "Supply a bounded array type as a template argument."
clauses = ["temp.inst", "temp.arg"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
template<class A> struct M {};
M<Box<int>[2]> m;
int main() { return 42; }
