/* cf-test
purpose = "Use a local class alias in the template argument of a lambda's return expression."
clauses = ["basic.lookup.qual", "expr.prim.lambda.closure"]
mode = "run"
result = 42
*/
template<class T> struct Label { using type = T; };
int main() {
  auto f = [] {
    struct FormatString {
      using char_type = char;
      constexpr operator char_type() const { return '*'; }
    };
    using View = Label<typename FormatString::char_type>;
    return typename View::type(FormatString{});
  };
  return f();
}
