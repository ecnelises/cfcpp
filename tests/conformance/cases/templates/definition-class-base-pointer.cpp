/* cf-test
purpose = "Call an inherited pointer to function."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  int (*get)(int) = +[](int i) { return i; };
};
template<class T> struct A : B {
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }
