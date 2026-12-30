/* cf-test
purpose = "Resolve the enclosing specialization's private base."
clauses = ["temp.mem", "class.access.nest"]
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
template<class U> template<class T> struct A<U>::B : C {};
int main() { return A<char>::B<int>{}.f(); }
