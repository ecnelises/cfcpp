/* cf-test
purpose = "Construct a scalar without demanding its destruction."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static void *operator new(decltype(sizeof(0)), void *p) { return p; }
  ~X() { T::missing(); }
};
int main() {
  alignas(X<int>) unsigned char bytes[sizeof(X<int>)];
  auto p = new (bytes) X<int>;
  return p ? 42 : 1;
}
