/* cf-test
purpose = "The declaration of a specialization grants no access to its private argument at an ordinary call."
clauses = ["temp.spec", "temp.expl.spec", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Key { using Word = int; };
template<class T> int f(T n) { return n; }
template<> int f<Key::Word>(int n) { return n; }
int main() {
  Key::Word n = 42; // cf-fail
  return f(n);
}
