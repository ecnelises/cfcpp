/* cf-test
purpose = "Prefer the type from an ordinary parameter to the implied array bound type in either order."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<class T, T N> int run(T, int (&)[N]) {
  return sizeof(T) == sizeof(short) && N == 21 ? 21 : 1;
}
template<class T, T N> int rev(int (&)[N], T) {
  return sizeof(T) == sizeof(short) && N == 21 ? 21 : 1;
}
int main() {
  int a[21]{};
  return run(short{}, a) + rev(a, short{});
}
