/* cf-test
purpose = "Aggregate list initialization with all members supplied avoids implicit constructor overload resolution."
clauses = ["temp.inst", "dcl.init.list"]
mode = "run"
result = 42
*/
template<class T> struct Delay {
  static_assert(sizeof(T) == 0);
  using type = T;
};
struct B {
  template<class T = int, class = typename Delay<T>::type> B();
  B(int) {};
};
struct C {
  B b;
};
int main() {
  C c{42};
  return 42;
}
