/* cf-test
purpose = "A matching union template can appear in a qualified friend declaration."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
template<class> union B {};
template<class T> struct X {
  template<class U> friend union ::B;
};
int main() { return sizeof(X<int>) ? 42 : 0; }
