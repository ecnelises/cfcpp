/* cf-test
purpose = "Call the member of a container in an array."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  int f() {
    T t;
    return t.n;
  }
};
struct O {
  M<T> m[2];
  int get() { return m[1].f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
