/* cf-test
purpose = "A trailing pack does not make the preceding ordinary parameter optional."
clauses = ["over.match.viable", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> struct Reject {
  static_assert(sizeof(T) == 0);
  static constexpr bool value = false;
};
int pick(int) { return 42; }
template<class T, class... Rest> requires Reject<T>::value int pick(T, int, Rest...);
int main() { return pick(1); }
