/* cf-test
purpose = "A pack following a default is empty on omission and receives only the arguments after an override."
clauses = ["temp.param", "temp.arg", "temp.variadic", "temp.alias"]
mode = "run"
result = 42
*/
template<class X, class Y = X, class... Z> struct Pack {
  Y value;
  static constexpr int size = sizeof...(Z);
};
template<class T> using Default = Pack<T>;
template<class T> using Override = Pack<T, int, T, T *>;
int main() { return Default<int>{20}.value + Override<short>{20}.value + Override<short>::size; }
