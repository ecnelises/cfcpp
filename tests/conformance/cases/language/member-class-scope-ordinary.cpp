/* cf-test
purpose = "Complete a nested non-template class with a single head."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  struct B;
};
template<class U> struct A<U>::B : C {};
int main() { return A<char>::B{}.f(); }
