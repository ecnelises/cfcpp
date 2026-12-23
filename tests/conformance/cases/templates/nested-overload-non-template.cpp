/* cf-test
purpose = "Prefer a nested ordinary member when conversion sequences tie."
clauses = ["temp.mem.class","class.nest","over.match.best"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct A {
  struct Inner {
    int f(T) { return 42; }
    template <class U> int f(U) { return 1; }
  };
};
int main() { return A<int>::Inner{}.f(3); }
