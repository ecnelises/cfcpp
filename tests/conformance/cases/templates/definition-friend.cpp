/* cf-test
purpose = "A friend defined inside the class can name members of a fixed specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  friend int read(X &) { return X<int>::value; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  Y obj{};
  return read(obj);
}
