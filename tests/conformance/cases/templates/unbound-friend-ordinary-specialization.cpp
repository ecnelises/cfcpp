/* cf-test
purpose = "An ordinary declaration can grant friendship to one concrete class specialization."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
template<class> struct R {};
template<class T> struct X {
  friend class R<int>;
};
int main() { return sizeof(X<int>) ? 42 : 0; }
