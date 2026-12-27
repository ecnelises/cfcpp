/* cf-test
purpose = "Member argument deduction can use the outer specialization in the declared result type."
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> struct Convert {
  template<class U> T as(U v) { return T(v); }
};
template int Convert<int>::as(long);
int main() { return Convert<int>{}.as(42L); }
