/* cf-test
purpose = "Inaccessible member types fail substitution in default template arguments, alias templates, semantic return types, and partial specializations."
clauses = ["temp.deduct", "class.access", "temp.alias"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
class Secret {
  using Word = int;
};
template <class...> using void_t = void;
template <class T, class = typename T::Word> int pick_default(int) { return 1; }
template <class T> int pick_default(...) { return 10; }
template <class T, class = void_t<typename T::Word>> int pick_void(int) {
  return 1;
}
template <class T> int pick_void(...) { return 11; }
template <class T> constexpr typename T::Word pick_ret(int x) { return x; }
template <class T> constexpr int pick_ret(...) { return 12; }
template <class T, class = void> struct HasWord {
  static constexpr int value = 9;
};
template <class T> struct HasWord<T, typename T::Word> {
  static constexpr int value = 1;
};
int main() {
  return pick_default<Secret>(0) + pick_void<Secret>(0) + pick_ret<Secret>(1) +
         HasWord<Secret>::value;
}
