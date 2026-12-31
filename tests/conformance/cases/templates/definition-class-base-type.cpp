/* cf-test
purpose = "Form a functional cast with an inherited type alias."
clauses = ["class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  using get = int;
};
template<class T> struct A : B {
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }
