/* cf-test
purpose = "An empty call still checks the minimum argument count."
clauses = ["over.match.viable", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> struct Reject {
  static_assert(sizeof(T) == 0);
  static constexpr bool value = false;
};
int pick() { return 42; }
template<class T = int> requires Reject<T>::value int pick(T);
int main() { return pick(); }
