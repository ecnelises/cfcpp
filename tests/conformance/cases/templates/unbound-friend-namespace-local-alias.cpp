/* cf-test
purpose = "Allow a local namespace alias with the spelling of a hidden namespace-scope template."
clauses = ["temp.friend", "namespace.alias"]
mode = "run"
result = 42
*/
namespace store {
int code = 42;
}
struct Grant {
  template<class> friend struct Token;
};
int main() {
  namespace Token = store;
  return Token::code;
}
