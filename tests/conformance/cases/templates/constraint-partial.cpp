/* cf-test
purpose = "Equivalent pattern shapes order class partial specializations by subsumption"
clauses = ["temp.constr.order","temp.spec.partial.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.constr.order","temp.class.order"]
*/
template <class T>
concept A = true;
template <class T>
concept B = A<T> && (sizeof(T) == 4);
template <class T> struct X {};
template <A T> struct X<T> {
  static constexpr int value = 1;
};
template <B T> struct X<T> {
  static constexpr int value = 42;
};
int main() { return X<int>::value; }
