/* cf-test
purpose = "Check explicit destruction in a requires expression without instantiating the body."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  ~X() { T::missing(); }
};
template <class T>
concept HasDtor = requires(T &x) { x.~T(); };
static_assert(HasDtor<X<int>>);
int main() { return 42; }
