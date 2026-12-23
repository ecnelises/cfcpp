/* cf-test
purpose = "Check the constraint of the ordinary nested overload independently."
clauses = ["temp.mem.class","class.nest","over.match.best"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct A {
  struct Inner {
    int f(T &&) { return 42; }
    int f(const T &)
      requires(sizeof(T) > 1)
    {
      return 1;
    }
    template <class U> int f(U *) { return 2; }
  };
};
int main() { return A<int>::Inner{}.f(3); }
