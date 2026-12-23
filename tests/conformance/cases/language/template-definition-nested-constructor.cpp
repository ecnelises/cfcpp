/* cf-test
purpose = "Bind constructor initialization to a nested class of a class template."
clauses = ["temp.mem.class","class.ctor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  struct A {
    T n;
    A(T);
    T f();
  };
};
template <class U> X<U>::A::A(U x) : n(x) {}
template <class U> U X<U>::A::f() { return n; }
int main() { return X<int>::A(42).f(); }
