/* cf-test
purpose = "Direct-initialize a scalar through an inherited alias."
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
struct B {
  using I = int;
};
template<class T> struct A : B {
  int f() {
    I item(42);
    return item;
  }
};
int main() { return A<int>{}.f(); }
