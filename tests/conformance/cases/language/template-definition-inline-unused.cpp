/* cf-test
purpose = "Do not instantiate an unused inline static data member initializer."
clauses = ["temp.static","temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static inline int n = T::value;
};
struct Good {
  static constexpr int value = 42;
};
int main() {
  X<int> x;
  return X<Good>::n;
}
