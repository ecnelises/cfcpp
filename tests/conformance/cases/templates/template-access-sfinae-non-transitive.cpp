/* cf-test
purpose = "A friend calling a non-friend overload set still discards candidates whose inaccessible member type fails substitution."
clauses = ["temp.deduct", "class.friend", "class.access"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T, class = typename T::Word> int pick(int) { return 1; }
template <class T> int pick(...) { return 42; }
struct Friend;
class Secret {
  using Word = int;
  friend struct Friend;
};
struct Friend {
  static int run() { return pick<Secret>(0); }
};
int main() { return Friend::run(); }
