/* cf-test
purpose = "A fully explicit template-id does not bypass call arity checks."
clauses = ["over.match.viable", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> struct Reject {
  static_assert(sizeof(T) == 0);
  static constexpr bool value = false;
};
template<class T> int pick(T) { return 42; }
template<class T> requires Reject<T>::value int pick(T, int);
int main() { return pick<int>(1); }
