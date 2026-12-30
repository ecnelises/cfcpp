/* cf-test
purpose = "Refer to a type within a nested owner."
clauses = ["temp.mem", "class.nest"]
mode = "run"
result = 42
*/
struct O {
  class A {
    class C {
    public:
      int f() const { return 42; }
    };

  public:
    template<class T> class B;
  };
};
template<class T> class O::A::B : public C {};
int main() { return O::A::B<int>{}.f(); }
