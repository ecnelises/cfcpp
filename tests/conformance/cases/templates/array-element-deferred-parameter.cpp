/* cf-test
purpose = "Defer a specialization behind an adjusted array parameter."
clauses = ["temp.inst", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
void f(Box<int> a[2]);
int main() { return 42; }
