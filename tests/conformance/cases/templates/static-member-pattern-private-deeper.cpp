/* cf-test
purpose = "Instantiate through a nested class's accessor."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A {
  struct B {
  private:
    template<class U> static constexpr int v = 0;

  public:
    template<class T> static int f() { return v<T>; }
  };
};
template<class X> template<class U> constexpr int A<X>::B::v<U *> = 42;
int main() { return A<int>::B::f<char *>(); }
