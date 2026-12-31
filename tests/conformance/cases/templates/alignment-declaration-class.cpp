/* cf-test
purpose = "Resolve an aligned local in an inline class template member."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T> struct X {
  int run() {
    alignas(T) T q = 42;
    return q;
  }
};
int main() { return X<int>{}.run(); }
