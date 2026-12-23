/* cf-test
purpose = "Substitution failure in the trailing type of a guide leaves a viable constructor candidate."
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
template <class I> Box(I) -> Box<typename Trait<I>::type>;
int main() {
  Box b(42);
  return b.value;
}
