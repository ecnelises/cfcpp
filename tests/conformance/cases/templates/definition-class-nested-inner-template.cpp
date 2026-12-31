/* cf-test
purpose = "Preserve an enclosing template parameter in a further nested class."
clauses = ["class.nest", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class get> struct B {
    struct C {
      int f() { return get(42); }
    };
  };
};
int main() { return A<int>::B<int>::C{}.f(); }
