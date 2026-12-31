/* cf-test
purpose = "Match the destructor of a substituted type."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
int r;
struct A {
  ~A();
};
template<class T> class B {
  friend T::~T();
  static constexpr int n = 42;
};
A::~A() { r = B<A>::n; }
int main() {
  {
    A a;
  }
  return r;
}
