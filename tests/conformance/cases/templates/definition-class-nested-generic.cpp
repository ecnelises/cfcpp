/* cf-test
purpose = "Keep the nested template parameter in its own member body."
clauses = ["class.nest", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class get> struct B {
    int f() { return get(42); }
  };
};
int main() { return A<int>::B<int>{}.f(); }
