/* cf-test
purpose = "Ignore an inaccessible ordinary overload with a different signature."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class A {
  int f(int);

public:
  int f();
};
class X {
  friend int A::f();
  int n = 42;
};
int A::f() { return X{}.n; }
int main() { return A{}.f(); }
