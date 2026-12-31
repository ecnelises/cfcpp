/* cf-test
purpose = "Use the supplied primary to discriminate between two viable base template names."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template", "temp.deduct.call"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <class T> struct Alt {
  T x;
};
struct Derived : Box<int>, Alt<int> {};
template <template <class> class C, class T> int sum(const C<T> &v) {
  return v.x;
}
int main() { return sum<Box>(Derived{{42}, {3}}); }
