/* cf-test
purpose = "Register a member definition for an existing outer specialization."
clauses = ["temp.mem", "temp.inst"]
mode = "run"
result = 42
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  template<class T> struct B;
};
A<char> object;
template<class U> template<class T> struct A<U>::B : C {};
int main() { return A<char>::B<int>{}.f(); }
