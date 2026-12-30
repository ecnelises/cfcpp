/* cf-test
purpose = "Use a member of an explicitly specialized enclosing class."
clauses = ["temp.mem", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> class A;
template<> class A<int> {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
template<class T> class A<int>::B : public C {};
int main() { return A<int>::B<int>{}.f(); }
