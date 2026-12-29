/* cf-test
purpose = "An explicit specialization can be selected ahead of an earlier partial specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X;
template<class T> struct X<T *> {
  using P = char;
};
template<> struct X<int *> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using A = X<int *>;
  using R = typename A::P;
};
} // namespace N
int main() { return sizeof(N::X<char>::R) + 38; }
