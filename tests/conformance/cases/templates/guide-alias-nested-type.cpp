/* cf-test
purpose = "Support alias CTAD with dependent nested types and constrained partial ordering."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
template <class T, class U> struct Pair {
  T first;
  U second;
  constexpr Pair(T a, U b) : first(a), second(b) {}
};
template <class T, class U> Pair(T, U) -> Pair<T, U>;

struct Wrap {
  using value_type = int;
  int v;
};

template <class T> using NestedPair = Pair<T, typename T::value_type>;

int main() {
  NestedPair p(Wrap{20}, 22);
  return p.first.v + p.second;
}
