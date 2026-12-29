/* cf-test
purpose = "A class template befriended by the owner can nominate its private member."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
struct X;
class A {
  template<class> friend class B;
  template<class T> int f(T v) { return v.n; }

public:
  int test();
};
template<class V> class B {
  template<class T> friend int A::f(T);
  int n = 42;
};
int A::test() { return f(B<int>{}); }
int main() { return A{}.test(); }
