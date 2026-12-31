/* cf-test
purpose = "Permit an unrelated namespace with the same spelling in a different scope."
clauses = ["temp.friend", "namespace.def"]
mode = "run"
result = 42
*/
struct Grant {
  template<class> friend struct Token;
};
namespace other {
namespace Token {
int get() { return 42; }
} // namespace Token
} // namespace other
int main() { return other::Token::get(); }
