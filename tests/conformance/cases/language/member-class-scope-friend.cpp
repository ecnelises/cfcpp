/* cf-test
purpose = "Retain friendship granted to the enclosing class."
clauses = ["temp.mem", "class.friend"]
mode = "run"
result = 42
*/
class F {
  friend class A;
  struct C {
    int f() { return 42; }
  };
};
class A {
public:
  template<class> struct B;
};
template<class T> struct A::B : F::C {};
int main() { return A::B<int>{}.f(); }
