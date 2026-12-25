/* cf-test
purpose = "Exclude an overload missing a required argument before instantiating a class in its constraint."
clauses = ["over.match.viable", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> struct Reject {
  static_assert(sizeof(T) == 0);
  static constexpr bool value = false;
};
int pick(int) { return 42; }
template<class T> requires Reject<T>::value int pick(T, int);
int main() { return pick(1); }
