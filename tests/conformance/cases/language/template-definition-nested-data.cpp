/* cf-test
purpose = "Resolve the static data member of a nested ordinary class."
clauses = ["temp.mem.class","temp.static"]
mode = "run"
result = 42
*/
template <class T> struct X {
  struct A {
    static T n;
  };
};
template <class U> U X<U>::A::n = 42;
int main() { return X<int>::A::n; }
