/* cf-test
purpose = "Select the directly declared template before imports."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class> struct P {
  static constexpr int i = 0;
};
} // namespace N
namespace B {
using namespace N;
template<class> struct P {
  static constexpr int i = 1;
};
template<class U> struct P<U *> {
  static constexpr int i = 42;
};
} // namespace B
int main() { return B::P<int *>::i + N::P<int *>::i; }
