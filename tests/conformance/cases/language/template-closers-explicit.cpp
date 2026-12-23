/* cf-test
purpose = "Terminate two nested class arguments and a function template argument."
clauses = ["temp.arg.explicit","temp.names"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T n;
};
template <class T> int get(T x) { return x.n.n; }
int main() { return get<Box<Box<int>>>({{42}}); }
