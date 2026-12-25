/* cf-test
purpose = "Reject narrowing conversions to an integral non-type parameter in the immediate substitution context."
clauses = ["temp.arg.nontype", "temp.deduct"]
mode = "run"
result = 42
*/
template <unsigned N> using UnsignedBuf = int[N];
template <class T, unsigned N> using ForwardUnsigned = UnsignedBuf<N>;

template <int N, class = void> struct Allowed {
  static constexpr bool value = false;
};
template <int N>
struct Allowed<N, decltype(static_cast<void>(
                      static_cast<ForwardUnsigned<int, N> *>(nullptr)))> {
  static constexpr bool value = true;
};

static_assert(Allowed<4>::value);
static_assert(!Allowed<-1>::value);

int main() { return (Allowed<4>::value && !Allowed<-1>::value) ? 42 : 1; }
