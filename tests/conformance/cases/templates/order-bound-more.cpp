/* cf-test
purpose = "An explicitly extended element pack still requires all call arguments."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template"]
mode = "diagnose"
code = "E.overload.none"
*/
template <class T> struct Box {
  T x;
};
template <template <class> class C, class... Ts> int sum(C<Ts>... xs) {
  return (0 + ... + xs.x);
}
int main() {
  return sum<Box, int, short>(Box<int>{42}); // cf-fail
}
