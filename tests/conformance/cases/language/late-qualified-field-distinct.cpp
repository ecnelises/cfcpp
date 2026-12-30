/* cf-test
purpose = "Keep distinct qualified and global classes with the same final name."
clauses = ["temp.dep", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct X {
private:
  int x;
};
template<class T>
concept field = requires { T::x; };
namespace N {
struct X {
  int x;
};
} // namespace N
int main() { return field<N::X> && !field<X> ? 42 : 0; }
