/* cf-test
purpose = "A different primary template is ineligible even with identical arguments."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "diagnose"
code = "E.overload.none"
*/
template <class T> struct Box {
  T x;
};
template <class T> struct Alt {
  T x;
};
template <template <class> class C, class T> int sum(C<T> v) { return v.x; }
int main() {
  return sum<Box>(Alt<int>{42}); // cf-fail
}
