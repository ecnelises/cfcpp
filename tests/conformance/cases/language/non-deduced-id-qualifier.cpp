/* cf-test
purpose = "Do not deduce through the qualifier of a type naming a member of a dependent alias."
clauses = ["temp.deduct.call", "temp.deduct.type"]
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
template<class T> struct Identity {
  using type = T;
};
template<class T> int f(T, Box<typename Identity<T>::type::Item> *q) {
  return 42;
}
int main() { return f(Host{}, nullptr); }
