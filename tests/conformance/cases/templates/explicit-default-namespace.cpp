/* cf-test
purpose = "Instantiate a qualified constructor outside its namespace."
clauses = ["temp.explicit", "temp.mem"]
mode = "run"
result = 42
units = ["units/explicit-default-namespace.cc"]
*/
namespace N {
template<class T> struct X {
  int n = 42;
  X();
};
} // namespace N
extern template struct N::X<int>;
int main() {
  N::X<int> x;
  return x.n;
}
