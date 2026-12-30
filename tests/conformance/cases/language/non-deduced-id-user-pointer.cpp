/* cf-test
purpose = "Apply a conversion function to the pointer with a dependent type and constant."
clauses = ["temp.deduct.call", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Host {
  using Item = int;
  static constexpr int value = 2;
};
template<class T, int N = 2> struct Box {
  int n = 42;
};
struct Ptr {
  operator Box<int, 2> *() { return nullptr; }
};
template<class T> int f(T, Box<typename T::Item, T::value> const *q) {
  return 42;
}
int main() { return f(Host{}, Ptr{}); }
