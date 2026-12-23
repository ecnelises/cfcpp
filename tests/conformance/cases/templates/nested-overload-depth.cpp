/* cf-test
purpose = "Retain overloads declared in a second level nested class."
clauses = ["temp.mem.class","class.nest","over.match.best"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct A {
  struct B {
    struct C {
      int f(T) { return 42; }
      template <class U> int f(U *) { return 1; }
    };
  };
};
int main() { return A<int>::B::C{}.f(3); }
