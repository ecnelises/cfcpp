/* cf-test
purpose = "Find the preceding declarator from the same inline declaration."
clauses = ["class.member.lookup","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct X {
  inline static T x = 20, y = x + 22;
};
int main() { return X<int>::y; }
