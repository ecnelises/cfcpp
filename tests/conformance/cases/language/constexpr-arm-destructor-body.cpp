/* cf-test
purpose = "Avoid instantiating a non-virtual destructor body solely for an object in a discarded statement."
clauses = ["basic.def.odr", "class.dtor", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  ~X() { static_assert(sizeof(T) == 0); }
};
int main() {
  if constexpr (false) {
    X<int> x;
  }
  return 42;
}
