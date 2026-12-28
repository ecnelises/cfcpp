/* cf-test
purpose = "Constants with the same spelling in different classes can have different values."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace X {
struct A {
  static constexpr int value = 4;
};
} // namespace X
namespace Other {
struct A {
  static constexpr int value = 8;
};
} // namespace Other
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<T::value>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<Other::A> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
