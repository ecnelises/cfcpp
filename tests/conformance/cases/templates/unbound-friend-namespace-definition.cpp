/* cf-test
purpose = "Complete a friend-introduced class template at namespace scope."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
struct Grant {
  template<class> friend struct Token;
};
template<class T> struct Token {
  static int get() { return 42; }
};
int main() { return Token<int>::get(); }
