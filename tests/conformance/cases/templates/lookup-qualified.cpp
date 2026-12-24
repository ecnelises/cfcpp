/* cf-test
purpose = "Qualified namespace lookup keeps earlier overloads while dependent member lookup uses the substituted class"
clauses = ["temp.res", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
int pick(long);
}
template <class T> int run(T x) {
  return N::pick(x.value) + T::pick(x.value);
}
namespace N {
int pick(long) { return 20; }
int pick(int) { return 0; }
template <class T> int pick(T) { return 0; }
}
struct X {
  int value;
  static int pick(int) { return 22; }
};
int main() { return run(X{1}); }
