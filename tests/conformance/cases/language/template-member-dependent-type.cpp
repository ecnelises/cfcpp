/* cf-test
purpose = "Use a class type alias in the return type and the parameter list."
clauses = ["temp.mem.func","basic.scope.class"]
mode = "run"
result = 42
*/
template <class T> struct X {
  using Result = T;
  Result f(Result);
};
template <class U> typename X<U>::Result X<U>::f(Result t) { return t; }
int main() { return X<int>().f(42); }
