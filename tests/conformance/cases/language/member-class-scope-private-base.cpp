/* cf-test
purpose = "Invoke a member inherited through a private base from inside the specialization."
clauses = ["temp.mem", "class.access.base"]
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
template<class T> class A::B : private C {
public:
  int g() { return f(); }
};
int main() { return A::B<int>{}.g(); }
