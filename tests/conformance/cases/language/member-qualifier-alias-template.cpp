/* cf-test
purpose = "Qualify an inherited function through a member alias template."
clauses = ["expr.ref", "basic.lookup.qual", "temp.alias"]
mode = "run"
result = 42
*/
namespace ext {
template <int N> struct B {
  constexpr int get() const { return N; }
};
} // namespace ext
struct D : ext::B<42> {
  template <int N> using Base = ext::B<N>;
};
int main() {
  D d;
  return d.Base<42>::get();
}
