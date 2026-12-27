/* cf-test
purpose = "An explicit specialization of a class can supply an otherwise inaccessible template argument."
clauses = ["temp.spec", "temp.expl.spec"]
mode = "run"
result = 42
*/
class Key { using Word = int; };
template<class T> struct A {};
template<> struct A<Key::Word> {
  int f() { return 42; }
};
int main() { return A<int>{}.f(); }
