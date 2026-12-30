/* cf-test
purpose = "Preserve a discarded construction inside a class specialization."
clauses = ["basic.def.odr", "class.base.init", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) == 0); }
};
template<class T> struct Y {
  X<T> x;
};
using D = Y<int>;
int main() {
  if constexpr (false) {
    D d;
  }
  return 42;
}
