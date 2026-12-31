/* cf-test
purpose = "Deduce a second template independently of an explicitly bound one."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <class T> struct Alt {
  T x;
};
template <template <class> class C, template <class> class B, class T>
int sum(C<T> a, B<T> b) {
  return a.x + b.x;
}
int main() { return sum<Box>(Box<int>{12}, Alt<int>{30}); }
