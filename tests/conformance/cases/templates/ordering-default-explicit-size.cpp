/* cf-test
purpose = "Compare constraints on equivalent size expressions."
clauses = ["temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class T, int N = sizeof(T)> struct Box {};
template<class T> int pick(Box<T, sizeof(T)>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
