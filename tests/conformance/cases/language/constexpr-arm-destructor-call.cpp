/* cf-test
purpose = "Suppress definition demand from a discarded explicit destructor call."
clauses = ["basic.def.odr", "class.dtor"]
mode = "run"
result = 42
*/
template<class T> struct X {
  ~X() { static_assert(sizeof(T) == 0); }
};
int main() {
  if constexpr (false) {
    auto p = (X<int> *)0;
    p->~X<int>();
  }
  return 42;
}
