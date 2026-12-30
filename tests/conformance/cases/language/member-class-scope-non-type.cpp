/* cf-test
purpose = "Bind a non-type parameter of the inner class."
clauses = ["temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  template<int I> struct B;
};
template<class U> template<int I> struct A<U>::B {
  int f() { return I; }
};
int main() { return A<char>::B<42>{}.f(); }
