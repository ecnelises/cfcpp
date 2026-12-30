/* cf-test
purpose = "Propagate discarded use through an implicit constructor of a local class."
clauses = ["basic.def.odr", "class.base.init"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X() { static_assert(sizeof(T) == 0); }
};
int main() {
  if constexpr (false) {
    struct D {
      X<int> x;
    };
    D d;
  }
  return 42;
}
