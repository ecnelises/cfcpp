/* cf-test
purpose = "Reject a private member type used in a class template default type argument."
clauses = ["class.access", "temp.param"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.member.access"
*/
class Secret {
  using Word = int;
};
template <class T, class U = typename T::Word> struct Box { // cf-fail
  static constexpr int value = sizeof(U);
};
int main() { return Box<Secret>::value; }
