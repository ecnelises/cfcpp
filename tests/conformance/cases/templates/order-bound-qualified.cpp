/* cf-test
purpose = "A qualified class template need not match a same-named explicit template parameter."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
namespace outer {
template <class T> struct C {
  T x;
};
} // namespace outer
template <template <class> class C, class T> int sum(outer::C<T> a, C<T> b) {
  return a.x + b.x;
}
int main() { return sum<Box>(outer::C<int>{10}, Box<int>{32}); }
