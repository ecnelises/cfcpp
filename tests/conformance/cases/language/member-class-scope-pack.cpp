/* cf-test
purpose = "Retain an inner parameter pack."
clauses = ["temp.mem", "temp.variadic"]
mode = "run"
result = 42
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  template<class... T> struct B;
};
template<class U> template<class... T> struct A<U>::B {
  int f() { return 40 + sizeof...(T); }
};
int main() { return A<char>::B<int, char>{}.f(); }
