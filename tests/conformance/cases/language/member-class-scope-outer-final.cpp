/* cf-test
purpose = "Recognize a final class before a base clause."
clauses = ["temp.mem", "class.derived"]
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
template<class U> template<class T> struct A<U>::B final : C {};
int main() { return A<char>::B<int>{}.f(); }
