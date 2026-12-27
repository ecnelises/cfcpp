/* cf-test
purpose = "An explicit specialization may name another class's private constant in a non-type template argument."
clauses = ["temp.spec", "temp.expl.spec", "temp.arg.nontype"]
mode = "run"
result = 42
*/
class Key { static constexpr int code = 4; };
template<int N> int f() { return 0; }
template<> int f<Key::code>() { return 42; }
int main() { return f<4>(); }
