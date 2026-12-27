/* cf-test
purpose = "Friendship is not transferred to a non-friend template instantiated by a friend."
clauses = ["class.friend", "class.access"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.member.access"
*/
template <class T> struct WordOf {
  using type = typename T::Word; // cf-fail
};
struct Friend;
class Secret {
  using Word = int;
  friend struct Friend;
};
struct Friend {
  static int read() {
    typename WordOf<Secret>::type value = 1;
    return value;
  }
};
int main() { return Friend::read(); }
