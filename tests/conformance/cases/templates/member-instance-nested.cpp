/* cf-test
purpose = "Retain a nested class qualifier when instantiating a member template of a nested class."
clauses = ["temp.explicit", "temp.deduct.decl", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B {
    template<class U> int f(U n) { return n; }
  };
};
template int A<int>::B::f<int>(int);
int main() { return A<int>::B{}.f(42); }
