/* cf-test
purpose = "An explicit instantiation definition still checks access in the instantiated function body."
clauses = ["temp.spec", "temp.explicit", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Key { using Word = int; };
template<class T> int f() {
  typename T::Word value = 42; // cf-fail
  return value;
}
template int f<Key>();
