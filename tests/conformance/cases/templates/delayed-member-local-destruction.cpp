/* cf-test
purpose = "Observe an effect of the implicitly invoked destructor."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
int n;
struct T;
template<class X> struct M {
  ~M() { n = X{}.n; }
};
struct O {
  int get() {
    {
      M<T> m;
    }
    return n;
  }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
