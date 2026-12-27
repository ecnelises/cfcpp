/* cf-test
purpose = "An explicit instantiation declaration and definition can both name a private type that is inaccessible at a call site."
clauses = ["temp.spec", "temp.explicit", "class.access"]
mode = "run"
result = 42
*/
class Key { using Word = int; };
template<class T> T f(T n) { return n; }
extern template Key::Word f<Key::Word>(Key::Word);
template Key::Word f<Key::Word>(Key::Word);
int main() { return f(42); }
