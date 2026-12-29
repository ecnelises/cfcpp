/* cf-test
purpose = "An earlier cv-qualified partial specialization can supply a complete type."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X;
template<class T> struct X<const T> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using A = X<const float>;
  using R = typename A::P;
};
} // namespace N
int main() { return sizeof(N::X<char>::R) + 38; }
