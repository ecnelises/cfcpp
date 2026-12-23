/* cf-test
purpose = "Propagate the failure of a class assertion reached from a default guide argument."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct Fall {
  static_assert(sizeof(T) == 1, "not a substitution failure"); // cf-fail
  using type = int;
};
template <class T> struct Box {
  T value;
  Box(T t) : value(t) {}
};
template <class I, class A = typename Fall<I>::type> Box(I) -> Box<A>;
int main() {
  Box b(42);
  return b.value;
}
