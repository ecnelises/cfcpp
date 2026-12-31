/* cf-test
purpose = "An explicit template cannot change identity halfway through a pack."
clauses = ["temp.arg.explicit", "temp.deduct.type", "temp.arg.template", "temp.variadic"]
mode = "diagnose"
code = "E.overload.none"
*/
template <class T> struct Box {
  T x;
};
template <class T> struct Alt {
  T x;
};
template <template <class> class C, class... Ts> int sum(C<Ts>... xs) {
  return (0 + ... + xs.x);
}
int main() {
  return sum<Box>(Box<char>{13}, Alt<short>{29}); // cf-fail
}
