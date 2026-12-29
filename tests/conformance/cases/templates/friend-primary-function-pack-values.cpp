/* cf-test
purpose = "Distinguish two class packs of equal length and different values."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<int... T> class X {
  template<class U> friend int f(X, U) { return (T + ...); }
};
int main() { return f(X<2, 4>{}, 1) + f(X<30, 6>{}, 0); }
