/* cf-test
purpose = "A qualified value is still dependent when the declaring type is a function template parameter."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct V {
  static constexpr int k = 4;
};
template<int N>
concept Positive = N > 0;
template<class T>
concept Via = Positive<T::k>;
template<class T>
  requires Positive<4>
int choose(T) {
  return 1;
}
template<class T>
  requires(Via<T> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(V{}); // cf-fail
}
