/* cf-test
purpose = "Deduce a constructor parameter beside a private static array bound."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class T, int N> struct Pack {};
template <class E> class Map {
  static constexpr int rank = E::rank();

public:
  template <class V> constexpr Map(E, Pack<V, rank>) {}
};
struct X {
  static constexpr int rank() { return 3; }
};
int main() {
  Map m(X{}, Pack<int, 3>{});
  return 42;
}
