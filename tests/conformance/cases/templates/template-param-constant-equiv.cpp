/* cf-test
purpose = "Match equivalent multi-token, top-level cv-stripped, aliased, and dependent constant parameter types in template template parameters."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
using Idx = long long;
template <unsigned long long> struct ULL {
  static constexpr int v = 10;
};
template <signed long int> struct SL {
  static constexpr int v = 10;
};
template <const int> struct CI {
  static constexpr int v = 10;
};
template <Idx> struct AL {
  static constexpr int v = 12;
};
template <class T, const T *P> struct PtrBox {
  static constexpr int v = sizeof(P);
};
template <template <unsigned long long int> class C> int take_ull() {
  return C<1>::v;
}
template <template <long> class C> int take_long() { return C<1>::v; }
template <template <int> class C> int take_int() { return C<1>::v; }
template <template <long long> class C> int take_ll() { return C<1>::v; }
constexpr int sample = 0;
template <template <class U, U const *Q> class C> int take_ptr() {
  return C<int, &sample>::v;
}
int main() {
  int total = take_ull<ULL>() + take_long<SL>() + take_int<CI>() + take_ll<AL>();
  return (total == 42 && take_ptr<PtrBox>() == sizeof(const int *)) ? 42 : 1;
}
