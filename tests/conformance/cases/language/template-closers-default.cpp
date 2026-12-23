/* cf-test
purpose = "Retain a default type argument that ends with adjacent closing angles."
clauses = ["temp.names","temp.param"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T v;
};
template <class T = Box<Box<int>>> int read(T x) { return x.v.v; }
int main() { return read<>({{42}}); }
