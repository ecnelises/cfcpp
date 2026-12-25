/* cf-test
purpose = "Distinct expanded alias template parameter types keep comparison rewriting enabled."
clauses = ["over.match.oper", "temp.over.link"]
mode = "run"
result = 42
*/
template <class T> using CRef = const T &;
template <class T> using Ptr = const T *;
struct S {
  template <class T> bool operator==(CRef<T>) const { return true; }
  template <class T> bool operator!=(Ptr<T>) const { return true; }
};
int main() {
  const S s{};
  return (!(0 != s) && (0 == s)) ? 42 : 1;
}
