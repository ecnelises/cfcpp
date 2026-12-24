/* cf-test
purpose = "Keep forward declarations and exclude later overloads in a nested template"
clauses = ["temp.dep.candidate", "temp.inst"]
mode = "run"
result = 42
*/
int pick(long);
template <class T> int choose(T *);
template <class T> struct Wrapper {
  static int run(T x) { return pick(x) + choose(&x); }
};
int pick(int) { return 0; }
template <class U> int pick(U) { return 0; }
int pick(long) { return 40; }
template <class U> int choose(U *) { return 2; }
int choose(int *) { return 0; }
int main() { return Wrapper<int>::run(0); }
