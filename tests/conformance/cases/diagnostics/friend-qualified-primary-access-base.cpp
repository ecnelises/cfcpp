/* cf-test
purpose = "A derived class cannot name this protected function through the base qualifier."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
protected:
  template<class T> int f(T v) { return v.n; }
};
class X : public A {
  template<class T> friend int A::f(T); // cf-fail
  int n = 42;

public:
  int test() { return f(*this); }
};
int main() { return X{}.test(); }
