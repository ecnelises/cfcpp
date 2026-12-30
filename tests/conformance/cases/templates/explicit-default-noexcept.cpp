/* cf-test
purpose = "Preserve noexcept on a defaulted definition following an extern declaration."
clauses = ["temp.explicit", "except.spec"]
mode = "run"
result = 42
units = ["units/explicit-default-nothrow.cc"]
*/
template<class T> struct X {
  int n = 42;
  X() noexcept;
};
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
