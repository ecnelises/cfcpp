/* cf-test
purpose = "Defer the element of a static member array."
clauses = ["temp.inst", "class.static.data"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
struct C {
  static Box<int> a[2];
};
int main() { return 42; }
