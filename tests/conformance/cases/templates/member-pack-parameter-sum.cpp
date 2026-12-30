/* cf-test
purpose = "A binary sum fold over outer integral arguments can use a defaulted inner argument."
clauses = ["expr.prim.fold", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<bool> struct Test;
template<> struct Test<true> {
  using type = int;
};
template<int... R> struct X {
  template<int U = 21, typename Test<((U + ... + R) == 42)>::type N = 42>
  int f() {
    return N;
  }
};
int main() { return X<10, 11>{}.f(); }
