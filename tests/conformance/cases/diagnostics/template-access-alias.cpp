/* cf-test
purpose = "Reject a private member type substituted through an alias template."
clauses = ["class.access", "temp.alias"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.member.access"
*/
class Secret {
  using Word = int;
};
template <class T> using WordOf = typename T::Word; // cf-fail
int main() {
  WordOf<Secret> value = 1;
  return value;
}
