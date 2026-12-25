/* cf-test
purpose = "A call with too many arguments avoids evaluating the fully specified template constraint."
clauses = ["over.match.viable", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> struct Reject {
  static_assert(sizeof(T) == 0);
  static constexpr bool value = false;
};
template<class T> int pick(T, int) { return 42; }
template<class T> requires Reject<T>::value int pick(T);
int main() { return pick<int>(1, 2); }
