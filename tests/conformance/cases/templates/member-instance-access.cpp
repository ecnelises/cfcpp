/* cf-test
purpose = "An explicit instantiation can name another class's private type in the return type, parameter list and template arguments."
clauses = ["temp.spec", "temp.explicit", "class.access"]
mode = "run"
result = 42
*/
class Key { using Word = int; };
struct S {
  template<class T> T f(T n) { return n; }
};
template Key::Word S::f<Key::Word>(Key::Word);
int main() { return S{}.f(42); }
