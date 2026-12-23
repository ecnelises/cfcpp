/* cf-test
purpose = "Default-initialize a second occurrence without a nominated path."
clauses = ["class.inhctor.init", "class.mi"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  Base() : n(2) {}
  Base(int i) : n(i) {}
};
struct A : Base {
  using Base::Base;
};
struct B : Base {};
struct Derived : A, B {
  using A::A;
};
int main() {
  Derived d(40);
  A &a = d;
  B &b = d;
  return a.n + b.n;
}
