/* cf-test
purpose = "Ignore a default guide argument with a missing nested type when the constructor can deduce the class."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct R {
  constexpr R(T x) {}
};
template <class I, class T = typename I::type> R(I, int = 0) -> R<T>;
int main() {
  R x(42);
  R<int> &ref = x;
  return 42;
}
