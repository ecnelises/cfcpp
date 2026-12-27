/* cf-test
purpose = "An explicit class specialization grants no access to private names used inside its member specification."
clauses = ["temp.spec", "temp.expl.spec", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Key { using Word = int; };
template<class T> struct A {};
template<> struct A<int> {
  Key::Word value; // cf-fail
};
