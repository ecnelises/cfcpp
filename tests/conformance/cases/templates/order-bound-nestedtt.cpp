/* cf-test
purpose = "Bind one template in both a template argument and a parameter pattern."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <template <class> class B> struct Slot {
  B<int> a;
};
template <template <class> class C, class T> int sum(Slot<C> v, C<T> x) {
  return v.a.x + x.x;
}
int main() { return sum<Box>(Slot<Box>{{21}}, Box<int>{21}); }
