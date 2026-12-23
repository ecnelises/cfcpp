/* cf-test
purpose = "Do not instantiate an unavailable default constructor when a member initializer overrides it"
clauses = ["class.base.init","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
struct Token {
  int v;
  Token() = delete;
  explicit Token(int n) : v(n) {}
};
template <class T> struct S {
  T t = T();
  S(int n) : t(n) {}
};
int main() {
  S<Token> s(42);
  return s.t.v;
}
