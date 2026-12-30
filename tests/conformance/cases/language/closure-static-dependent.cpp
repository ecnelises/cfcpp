/* cf-test
purpose = "Lookup in a closure nested in a member template uses the enclosing class specialization."
clauses = ["class.static.mfct", "temp.inst", "stmt.if"]
mode = "run"
result = 42
*/
template<int N> struct S {
  static constexpr bool small() { return N != 0; }
  template<class T> int f(T p) {
    return [this, p] {
      if constexpr (small())
        return 0;
      return p;
    }();
  }
};
int main() { return S<0>{}.f(42); }
