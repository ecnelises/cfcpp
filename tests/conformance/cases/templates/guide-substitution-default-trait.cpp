/* cf-test
purpose = "Substitution of a missing trait member in a default guide argument does not poison implicit deduction."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class> struct Trait {};
template <class T> struct Box {
  T value;
  Box(T t) : value(t) {}
};
template <class I, class A = typename Trait<I>::type> Box(I, I) -> Box<A>;
int main() {
  Box b(42);
  return b.value;
}
