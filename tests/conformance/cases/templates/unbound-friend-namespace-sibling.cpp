/* cf-test
purpose = "Keep sibling namespace scopes distinct when recording an unbound template."
clauses = ["temp.friend", "namespace.def"]
mode = "run"
result = 42
*/
namespace first {
struct Grant {
  template<class> friend struct Token;
};
} // namespace first
namespace second::Token {
int get() { return 42; }
} // namespace second::Token
int main() { return second::Token::get(); }
