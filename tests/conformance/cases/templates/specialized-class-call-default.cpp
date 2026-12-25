/* cf-test
purpose = "A member of the full specialization has its own default arguments."
clauses = ["temp.expl.spec", "class.mfct"]
mode = "run"
result = 42
*/
template<class T> struct Value { int f(int x = 0); };
template<> struct Value<int> { int f(int n = 42); };
int Value<int>::f(int n) { return n; }
int main() { return Value<int>{}.f(); }
