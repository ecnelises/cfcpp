/* cf-test
purpose = "Retain the inner default in a definition with a base."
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
  template<class T = short> struct B;
};
template<class U> template<class T> struct A<U>::B : C {};
int main() { return A<char>::B<>{}.f(); }
