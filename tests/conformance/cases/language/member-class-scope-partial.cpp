/* cf-test
purpose = "Retain the distinct path for a partial member specialization."
clauses = ["temp.mem", "temp.inst"]
mode = "run"
result = 42
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
template<class T> class A::B<T *> : public C {};
int main() { return A::B<int *>{}.f(); }
