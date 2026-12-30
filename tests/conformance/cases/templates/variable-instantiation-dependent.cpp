/* cf-test
purpose = "Resolve a dependent member type before comparison."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
struct X {
  using type = int;
};
template<class T> typename T::type v = 42;
template int v<X>;
int main() { return v<X>; }
