/* cf-test
purpose = "Check the destructor of a local object."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
int n;
struct T;
template<class X> struct M {
  ~M() { n = X{}.n; } // cf-fail
};
struct O {
  int get() {
    {
      M<T> m;
    }
    return n;
  }
};
int main() { return 42; }
