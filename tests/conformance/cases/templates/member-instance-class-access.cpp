/* cf-test
purpose = "A private type can occur as a template argument of an explicit class instantiation."
clauses = ["temp.spec", "temp.explicit"]
mode = "run"
result = 42
*/
class Key { using Word = int; };
template<class T> struct A {
  T f(T n) { return n; }
};
template struct A<Key::Word>;
int main() { return A<int>{}.f(42); }
