/* cf-test
purpose = "Reject a private member type used as a field type in a class template."
clauses = ["class.access", "temp.inst"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.member.access"
*/
class Secret {
  using Word = int;
};
template <class T> struct Box {
  typename T::Word value; // cf-fail
};
int main() {
  Box<Secret> b{1};
  return b.value;
}
