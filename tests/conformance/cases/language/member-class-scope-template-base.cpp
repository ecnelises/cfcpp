/* cf-test
purpose = "Use a private member template in the base clause."
clauses = ["temp.mem", "class.derived"]
mode = "run"
result = 42
*/
class A {
  template<class T> class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
template<class T> class A::B : public C<T> {};
int main() { return A::B<int>{}.f(); }
