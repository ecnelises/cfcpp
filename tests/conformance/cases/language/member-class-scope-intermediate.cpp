/* cf-test
purpose = "Define a member template inside an intermediate non-template class."
clauses = ["temp.mem", "class.nest"]
mode = "run"
result = 42
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  struct M {
    template<class T> struct B;
  };
};
template<class U> template<class T> struct A<U>::M::B : C {};
int main() { return A<char>::M::B<int>{}.f(); }
