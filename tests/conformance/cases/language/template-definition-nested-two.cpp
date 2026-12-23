/* cf-test
purpose = "Find the definition across two nested class scopes."
clauses = ["temp.mem.class","temp.mem.func"]
mode = "run"
result = 42
*/
template <class T> struct X {
  struct A {
    struct B {
      T f();
    };
  };
};
template <class U> U X<U>::A::B::f() { return 42; }
int main() { return X<int>::A::B().f(); }
