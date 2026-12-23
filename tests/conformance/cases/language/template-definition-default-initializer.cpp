/* cf-test
purpose = "Use a later static function from a non-static default member initializer."
clauses = ["class.member.lookup","class.mem"]
mode = "run"
result = 42
*/
template <class T> struct X {
  int value = get();
  static T get() { return 42; }
};
int main() { return X<int>{}.value; }
