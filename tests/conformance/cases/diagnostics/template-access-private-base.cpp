/* cf-test
purpose = "Reject a public member type reached through a private base class."
clauses = ["class.access", "class.access.base", "temp.alias"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
  using Word = int;
};
class Derived : Base {};
template <class T> using WordOf = typename T::Word; // cf-fail
int main() {
  WordOf<Derived> value = 1;
  return value;
}
