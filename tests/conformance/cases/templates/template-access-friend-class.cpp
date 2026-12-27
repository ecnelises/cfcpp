/* cf-test
purpose = "A friend class can access a private member type in its member function templates and member alias templates."
clauses = ["class.friend", "class.access", "temp.alias"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
struct Friend;
class Secret {
  using Word = int;
  friend struct Friend;
};
struct Friend {
  template <class T> using Word = typename T::Word;
  template <class T, class = typename T::Word> static int pick(int) {
    return 40;
  }
  template <class T> static int pick(...) { return 1; }
};
int main() {
  Friend::Word<Secret> bonus = 2;
  return Friend::pick<Secret>(0) + bonus;
}
