/* cf-test
purpose = "Two member function addresses of identical type instantiate distinct specializations"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct X {
  int n;
  int add(int i) const { return n + i; }
  int sub(int i) const { return n - i; }
};
template <auto f> struct G {
  static int run(X x, int i) { return (x.*f)(i); }
};
int main() { return G<&X::add>::run(X{40}, 4) + G<&X::sub>::run(X{40}, 42); }
