/* cf-test
purpose = "Expand dependent and non-dependent type aliases when checking rewritten comparison correspondence."
clauses = ["over.match.oper", "temp.over.link"]
mode = "run"
result = 42
*/
template <class T> using CRef = const T &;
template <class T> using CRef2 = CRef<T>;
struct S {
  template <class T> bool operator==(T const &) const { return true; }
  template <class T> bool operator!=(CRef2<T>) const { return false; }
};
struct M {
  using Self = M;
  template <class T> using Ref = const T &;
  template <class T> bool operator==(const T &) const { return true; }
#if __cplusplus >= 202302L
  template <class T> bool operator!=(this const Self &, Ref<T>) {
    return false;
  }
#else
  template <class T> bool operator!=(Ref<T>) const { return false; }
#endif
};
template <class T> constexpr bool can_neq = requires(const T &x) { 0 != x; };
static_assert(!can_neq<S>);
static_assert(!can_neq<M>);
int main() {
  const S s{};
  const M m{};
  return (!(s != 0) && !(m != 0)) ? 42 : 1;
}
